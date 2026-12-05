#pragma once
// Minimal sampling profiler for benchmarks (Windows): a helper thread
// suspends the target thread every ~0.25 ms, walks its stack and counts
// self and inclusive samples per function (names from the PDB via DbgHelp).
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <timeapi.h>
#include <dbghelp.h>
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>
#pragma comment(lib, "dbghelp.lib")
#pragma comment(lib, "winmm.lib")

class SamplingProfiler {
public:
    void start() {
        HANDLE process = GetCurrentProcess();
        DuplicateHandle(process, GetCurrentThread(), process, &target_, THREAD_ALL_ACCESS, FALSE, 0);
        running_ = true;
        timeBeginPeriod(1);
        thread_ = std::thread([this] { run(); });
    }
    void stop() {
        if (!running_) return;
        running_ = false;
        thread_.join();
        timeEndPeriod(1);
    }
    void report(unsigned top = 40) {
        HANDLE process = GetCurrentProcess();
        SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
        SymInitialize(process, nullptr, TRUE);
        std::unordered_map<DWORD64, std::string> names;
        auto name = [&](DWORD64 address) -> const std::string& {
            auto it = names.find(address);
            if (it != names.end()) return it->second;
            alignas(SYMBOL_INFO) char buffer[sizeof(SYMBOL_INFO) + 512];
            auto* symbol = reinterpret_cast<SYMBOL_INFO*>(buffer);
            symbol->SizeOfStruct = sizeof(SYMBOL_INFO); symbol->MaxNameLen = 511;
            DWORD64 displacement = 0;
            std::string n = SymFromAddr(process, address, &displacement, symbol) ? std::string(symbol->Name) : "?";
            return names.emplace(address, n).first->second;
        };
        std::map<std::string, unsigned> self, inclusive;
        std::size_t samples = 0;
        for (std::size_t at = 0; at < used_;) {
            const std::size_t depth = std::size_t(buffer_[at]);
            const DWORD64* stack = &buffer_[at + 1];
            at += 1 + depth;
            if (!depth) continue;
            ++samples;
            ++self[name(stack[0])];
            std::set<std::string> seen;
            for (std::size_t i = 0; i < depth; ++i) if (seen.insert(name(stack[i])).second) ++inclusive[name(stack[i])];
        }
        auto print = [&](const char* title, std::map<std::string, unsigned>& counts) {
            std::vector<std::pair<unsigned, std::string>> sorted;
            for (auto& [n, c] : counts) sorted.push_back({c, n});
            std::sort(sorted.rbegin(), sorted.rend());
            std::printf("%s (%zu samples)\n", title, samples);
            for (unsigned i = 0; i < std::min<std::size_t>(top, sorted.size()); ++i)
                std::printf("  %5.1f%%  %s\n", 100.0 * sorted[i].first / std::max<std::size_t>(1, samples), sorted[i].second.substr(0, 150).c_str());
        };
        print("Self", self);
        print("Inclusive", inclusive);
        SymCleanup(process);
    }
private:
    void run() {
        // No allocation while the target is suspended (it may hold the heap lock).
        while (running_) {
            Sleep(1);
            if (used_ + 33 > buffer_.size()) break;
            if (SuspendThread(target_) == DWORD(-1)) continue;
            CONTEXT context{};
            context.ContextFlags = CONTEXT_FULL;
            std::size_t start = used_ + 1, depth = 0;
            if (GetThreadContext(target_, &context)) {
#ifdef _M_X64
                for (; depth < 32 && context.Rip; ++depth) {
                    buffer_[start + depth] = context.Rip;
                    DWORD64 image = 0;
                    auto* entry = RtlLookupFunctionEntry(context.Rip, &image, nullptr);
                    if (!entry) { context.Rip = *reinterpret_cast<DWORD64*>(context.Rsp); context.Rsp += 8; continue; }
                    void* handler_data = nullptr; DWORD64 establisher = 0;
                    RtlVirtualUnwind(UNW_FLAG_NHANDLER, image, context.Rip, entry, &context, &handler_data, &establisher, nullptr);
                }
#else
                buffer_[start] = context.Eip; depth = 1;
#endif
            }
            ResumeThread(target_);
            buffer_[used_] = depth;
            used_ = start + depth;
        }
    }
    HANDLE target_{};
    std::atomic<bool> running_{false};
    std::thread thread_;
    std::vector<DWORD64> buffer_ = std::vector<DWORD64>(std::size_t(1) << 22);
    std::size_t used_ = 0;
};
#endif
