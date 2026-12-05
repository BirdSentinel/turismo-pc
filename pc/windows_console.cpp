#include "windows_console.hpp"
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <SDL3/SDL_log.h>
#include <cstdio>
#include <filesystem>
#include <io.h>
#include <iostream>
#include <string>

namespace {
// SDL's own Windows logger only writes to a console or the debugger; send
// SDL_Log lines to stderr (the terminal or turismo.log) instead.
void SDLCALL log_to_stderr(void*, int, SDL_LogPriority, const char* message) {
    std::fprintf(stderr, "%s\n", message);
}
}

void setup_console_output() {
    FILE* stream = nullptr;
    const auto redirected = [](DWORD which) {
        const DWORD type = GetFileType(GetStdHandle(which));
        return type == FILE_TYPE_DISK || type == FILE_TYPE_PIPE;
    };
    if (redirected(STD_OUTPUT_HANDLE) || redirected(STD_ERROR_HANDLE)) {
        // Output already redirected by the caller (pipe or file, e.g. the
        // test scripts): the CRT streams inherit it; keep them as they are.
        if (_fileno(stdout) < 0) freopen_s(&stream, "NUL", "w", stdout);
        if (_fileno(stderr) < 0) freopen_s(&stream, "NUL", "w", stderr);
        setvbuf(stdout, nullptr, _IONBF, 0);
        setvbuf(stderr, nullptr, _IONBF, 0);
        SDL_SetLogOutputFunction(log_to_stderr, nullptr);
        return;
    }
    if (AttachConsole(ATTACH_PARENT_PROCESS)) {
        freopen_s(&stream, "CONOUT$", "w", stdout);
        freopen_s(&stream, "CONOUT$", "w", stderr);
    } else {
        // Launched from Explorer or a shortcut: keep the output in a log file.
        std::wstring module(MAX_PATH, L'\0');
        DWORD length = GetModuleFileNameW(nullptr, module.data(), static_cast<DWORD>(module.size()));
        if (!length || length >= module.size()) return;
        module.resize(length);
        const auto log = std::filesystem::path(module).parent_path() / L"turismo.log";
        // Truncate, then open both streams in append mode so their writes
        // interleave instead of overwriting each other. Unbuffered, so the log
        // is complete even if the game is killed.
        // _wfreopen (unlike _wfreopen_s) shares the file, so it can be read
        // while the game runs and both streams can open it.
        if (!_wfreopen(log.c_str(), L"w", stdout)) return;
        if (!_wfreopen(log.c_str(), L"a", stdout)) return;
        if (!_wfreopen(log.c_str(), L"a", stderr)) return;
        setvbuf(stdout, nullptr, _IONBF, 0);
        setvbuf(stderr, nullptr, _IONBF, 0);
    }
    // Keep the Win32 standard handles in step with the CRT streams.
    SetStdHandle(STD_OUTPUT_HANDLE, reinterpret_cast<HANDLE>(_get_osfhandle(_fileno(stdout))));
    SetStdHandle(STD_ERROR_HANDLE, reinterpret_cast<HANDLE>(_get_osfhandle(_fileno(stderr))));
    SDL_SetLogOutputFunction(log_to_stderr, nullptr);
    std::cout.clear();
    std::cerr.clear();
}
#else
void setup_console_output() {}
#endif
