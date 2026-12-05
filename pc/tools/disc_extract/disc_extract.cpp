// turismo-setup: copies the game files from the user's own US Gran Turismo
// disc image into the "data" folder beside this executable.
//
// Windows only, no SDL: a native file dialog, a small progress window and an
// extraction worker thread. Supported images:
//   - plain 2048-byte ISO images (.iso, .img)
//   - raw 2352-byte images (.bin, .img), Mode 1 or Mode 2 (XA)
//   - 2336-byte Mode 2 images
//   - .cue sheets (data track 1; one or several FILE entries)
//
// The data folder mirrors the disc root: every file is written with its
// 2048-byte user data per sector, exactly like a normal ISO 9660 copy. The two
// interleaved XA files (MUSIC.DAT, STREAM.DAT) are additionally written as
// MUSIC.XA / STREAM.XA with complete 2336-byte Mode 2 sectors (subheader, data
// and EDC: bytes 16..2351 of each raw sector), which is what xa_music.cpp and
// movie_audio.cpp read. A 2048-byte ISO does not contain that audio, so music
// and movie sound need a raw .bin/.cue dump.
//
// Hidden test mode (no dialogs, exit code only, messages on stderr):
//   turismo-setup.exe --extract IMAGE OUTDIR
// Exit codes: 0 success, 1 usage or I/O error, 2 not the expected disc or an
// unreadable image, 3 extracted but MUSIC.XA/STREAM.XA could not be made
// (2048-byte image), 4 cancelled.
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

namespace {

constexpr wchar_t kTitle[] = L"Turismo Setup";
constexpr char kExpectedVolume[] = "GRAN_TURISMO";
constexpr char kExpectedBoot[] = "SCUS_941.94";  // US release, SCUS-94194
constexpr wchar_t kExpectedSerial[] = L"SCUS-94194";

// Files the port reads from data\ (BOOT loads GTOS.EXE at run time; the
// build tools also read the executables). Everything else on the disc is
// copied too, so data\ matches the disc root.
const char* const kRequiredFiles[] = {
    "ARCADE.DAT", "ARCADE2.DAT", "BG.DAT", "CAR.DAT", "CARCADE.DAT", "CARINF.DAT",
    "COURSE.DAT", "GAMEFONT.DAT", "GAMEMENU.DAT", "GTEND.EXE", "GTMAIN.EXE", "GTMENU.EXE",
    "GTOS.EXE", "MENU_IMG.ARC", "MENU_RAW.ARC", "MESSAGES.DAT", "MUSIC.DAT", "PITMENU.DAT",
    "REPLAY.DAT", "SCUS_941.94", "SOUND.DAT", "STREAM.DAT", "SYSTEM.CNF", "SYSTEM.DAT", "TITLE.DAT",
};
// Interleaved audio files that must also be written as raw XA.
const char* const kXaFiles[] = {"MUSIC.DAT", "STREAM.DAT"};

enum ExitCode { kOk = 0, kIoError = 1, kBadDisc = 2, kNoXa = 3, kCancelled = 4 };

struct SetupError {
    std::wstring message;
    int code;
};
struct Cancelled {};

[[noreturn]] void fail(std::wstring message, int code = kBadDisc) { throw SetupError{std::move(message), code}; }

std::wstring widen(const std::string& text, UINT codepage = CP_UTF8) {
    if (text.empty()) return {};
    int n = MultiByteToWideChar(codepage, codepage == CP_UTF8 ? MB_ERR_INVALID_CHARS : 0, text.data(), int(text.size()), nullptr, 0);
    if (n <= 0) {
        if (codepage == CP_UTF8) return widen(text, CP_ACP);
        return std::wstring(text.begin(), text.end());
    }
    std::wstring out(size_t(n), L'\0');
    MultiByteToWideChar(codepage, codepage == CP_UTF8 ? MB_ERR_INVALID_CHARS : 0, text.data(), int(text.size()), out.data(), n);
    return out;
}

std::string narrow(const std::wstring& text) {
    if (text.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, text.data(), int(text.size()), nullptr, 0, nullptr, nullptr);
    std::string out(size_t(std::max(n, 0)), '\0');
    if (n > 0) WideCharToMultiByte(CP_UTF8, 0, text.data(), int(text.size()), out.data(), n, nullptr, nullptr);
    return out;
}

std::wstring system_message(DWORD error) {
    wchar_t* buffer = nullptr;
    DWORD n = FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                             nullptr, error, 0, reinterpret_cast<wchar_t*>(&buffer), 0, nullptr);
    std::wstring text = n && buffer ? std::wstring(buffer, n) : L"Windows error " + std::to_wstring(error);
    if (buffer) LocalFree(buffer);
    while (!text.empty() && (text.back() == L'\n' || text.back() == L'\r' || text.back() == L' ' || text.back() == L'.')) text.pop_back();
    return text;
}

std::wstring file_name_of(const std::wstring& path) {
    size_t slash = path.find_last_of(L"\\/");
    return slash == std::wstring::npos ? path : path.substr(slash + 1);
}
std::wstring directory_of(const std::wstring& path) {
    size_t slash = path.find_last_of(L"\\/");
    return slash == std::wstring::npos ? std::wstring(L".") : path.substr(0, slash);
}
std::wstring lower(std::wstring text) {
    for (auto& ch : text) ch = wchar_t(towlower(ch));
    return text;
}
bool file_exists(const std::wstring& path) {
    DWORD attributes = GetFileAttributesW(path.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
}

std::wstring format_size(uint64_t bytes) {
    wchar_t text[64];
    if (bytes >= (1ull << 30)) swprintf_s(text, L"%.2f GB", double(bytes) / double(1ull << 30));
    else swprintf_s(text, L"%.1f MB", double(bytes) / double(1ull << 20));
    return text;
}

// ---------------------------------------------------------------------------
// Files

class File {
public:
    File() = default;
    File(const File&) = delete;
    File& operator=(const File&) = delete;
    File(File&& other) noexcept : handle_(other.handle_) { other.handle_ = INVALID_HANDLE_VALUE; }
    ~File() { close(); }

    static File open_read(const std::wstring& path) {
        File file;
        file.handle_ = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
        if (file.handle_ == INVALID_HANDLE_VALUE)
            fail(L"Cannot open \"" + path + L"\":\n" + system_message(GetLastError()), kBadDisc);
        return file;
    }
    static File create(const std::wstring& path) {
        File file;
        file.handle_ = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
        if (file.handle_ == INVALID_HANDLE_VALUE) {
            DWORD error = GetLastError();
            std::wstring hint = error == ERROR_ACCESS_DENIED
                ? L"\n\nWindows does not allow writing there. Move the game folder somewhere you can write to (for example Documents) and run setup again."
                : L"";
            fail(L"Cannot create \"" + path + L"\":\n" + system_message(error) + hint, kIoError);
        }
        return file;
    }
    uint64_t size() const {
        LARGE_INTEGER value{};
        if (!GetFileSizeEx(handle_, &value)) fail(L"Cannot read the image size:\n" + system_message(GetLastError()));
        return uint64_t(value.QuadPart);
    }
    // Reads up to `length` bytes at `offset`; returns the number read (short at end of file).
    size_t read_at(uint64_t offset, void* data, size_t length) const {
        size_t done = 0;
        while (done < length) {
            OVERLAPPED position{};
            position.Offset = DWORD(offset + done);
            position.OffsetHigh = DWORD((offset + done) >> 32);
            DWORD chunk = DWORD(std::min<size_t>(length - done, 1u << 24)), got = 0;
            if (!ReadFile(handle_, static_cast<char*>(data) + done, chunk, &got, &position)) {
                DWORD error = GetLastError();
                if (error == ERROR_HANDLE_EOF) break;
                fail(L"Reading the disc image failed:\n" + system_message(error));
            }
            if (!got) break;
            done += got;
        }
        return done;
    }
    void write(const void* data, size_t length, const std::wstring& name) {
        const char* bytes = static_cast<const char*>(data);
        while (length) {
            DWORD chunk = DWORD(std::min<size_t>(length, 1u << 24)), put = 0;
            if (!WriteFile(handle_, bytes, chunk, &put, nullptr) || put != chunk) {
                DWORD error = GetLastError();
                fail(L"Writing " + name + L" failed:\n" + system_message(error) +
                     (error == ERROR_DISK_FULL ? L"\n\nFree some disk space and run setup again." : L""), kIoError);
            }
            bytes += put;
            length -= put;
        }
    }
    void close() {
        if (handle_ != INVALID_HANDLE_VALUE) CloseHandle(handle_);
        handle_ = INVALID_HANDLE_VALUE;
    }

private:
    HANDLE handle_ = INVALID_HANDLE_VALUE;
};

std::string read_text_file(const std::wstring& path) {
    File file = File::open_read(path);
    uint64_t size = file.size();
    if (size > (1u << 20)) fail(L"\"" + file_name_of(path) + L"\" is too large to be a cue sheet.");
    std::string text(size_t(size), '\0');
    text.resize(file.read_at(0, text.data(), text.size()));
    return text;
}

// ---------------------------------------------------------------------------
// Disc image: the data track as a run of fixed-size sectors in one file.

constexpr uint8_t kSync[12] = {0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0};

struct DataTrack {
    std::wstring path;      // file holding the track
    uint64_t offset = 0;    // byte offset of the track's first sector (LBA 0)
    unsigned sector_size = 0;  // 2048, 2336 or 2352
    uint64_t sectors = 0;   // sectors available in the image
};

struct Sector {
    const uint8_t* user = nullptr;   // 2048 bytes of user data
    const uint8_t* mode2 = nullptr;  // 2336-byte Mode 2 sector (subheader..EDC), or null
    bool form2 = false;
};

class Disc {
public:
    explicit Disc(DataTrack track) : track_(std::move(track)), file_(File::open_read(track_.path)) {}

    const DataTrack& track() const { return track_; }
    bool raw() const { return track_.sector_size != 2048; }

    // Reads `count` sectors starting at `lba` into an internal buffer.
    void read(uint32_t lba, uint32_t count) {
        if (uint64_t(lba) + count > track_.sectors)
            fail(L"The disc image is truncated: sector " + std::to_wstring(uint64_t(lba) + count - 1) +
                 L" is needed, but the image ends after " + std::to_wstring(track_.sectors) +
                 L" sectors.\n\nMake a new, complete dump of your disc.");
        size_t bytes = size_t(count) * track_.sector_size;
        if (buffer_.size() < bytes) buffer_.resize(bytes);
        if (file_.read_at(track_.offset + uint64_t(lba) * track_.sector_size, buffer_.data(), bytes) != bytes)
            fail(L"The disc image is truncated near sector " + std::to_wstring(lba) + L".\n\nMake a new, complete dump of your disc.");
        first_ = lba;
    }
    // Decodes one sector of the last read() run.
    Sector sector(uint32_t lba) {
        const uint8_t* data = buffer_.data() + size_t(lba - first_) * track_.sector_size;
        Sector result;
        switch (track_.sector_size) {
        case 2048:
            result.user = data;
            break;
        case 2336:
            result.mode2 = data;
            result.form2 = (data[2] & 0x20) != 0;
            result.user = data + 8;
            break;
        default:
            if (std::memcmp(data, kSync, sizeof kSync) != 0)
                fail(L"Sector " + std::to_wstring(lba) + L" of the image is not a data sector (no sync pattern).\n\n"
                     L"The image is damaged or uses a format this tool does not support.");
            if (data[15] == 1) {
                result.user = data + 16;
            } else if (data[15] == 2) {
                result.mode2 = data + 16;
                result.form2 = (data[18] & 0x20) != 0;
                result.user = data + 24;
            } else {
                fail(L"Sector " + std::to_wstring(lba) + L" of the image has an unknown mode (" + std::to_wstring(data[15]) + L").");
            }
        }
        return result;
    }
    Sector read_one(uint32_t lba) {
        read(lba, 1);
        return sector(lba);
    }

private:
    DataTrack track_;
    File file_;
    std::vector<uint8_t> buffer_;
    uint32_t first_ = 0;
};

// Works out the sector size of a bare image (.bin/.iso/.img) from where the
// ISO 9660 volume descriptor at sector 16 sits.
DataTrack detect_image(const std::wstring& path) {
    File file = File::open_read(path);
    const uint64_t size = file.size();
    uint8_t probe[32] = {};
    DataTrack track;
    track.path = path;
    auto at = [&](uint64_t offset, size_t length) { return offset + length <= size && file.read_at(offset, probe, length) == length; };
    if (at(16 * 2352ull, 32) && std::memcmp(probe, kSync, 12) == 0) {
        const unsigned header = probe[15] == 1 ? 16 : 24;
        if (at(16 * 2352ull + header, 6) && std::memcmp(probe + 1, "CD001", 5) == 0) track.sector_size = 2352;
    }
    if (!track.sector_size && at(16 * 2048ull, 6) && std::memcmp(probe + 1, "CD001", 5) == 0) track.sector_size = 2048;
    if (!track.sector_size && at(16 * 2336ull + 8, 6) && std::memcmp(probe + 1, "CD001", 5) == 0) track.sector_size = 2336;
    if (!track.sector_size)
        fail(L"\"" + file_name_of(path) + L"\" is not a CD image this tool can read (no ISO 9660 file system found).\n\n"
             L"Pick a .cue, .bin or .iso image of your disc.");
    track.sectors = size / track.sector_size;
    return track;
}

// --- .cue sheets ----------------------------------------------------------

std::vector<std::string> cue_tokens(const std::string& line) {
    std::vector<std::string> tokens;
    size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && (line[i] == ' ' || line[i] == '\t')) ++i;
        if (i >= line.size()) break;
        std::string token;
        if (line[i] == '"') {
            size_t end = line.find('"', i + 1);
            if (end == std::string::npos) end = line.size();
            token = line.substr(i + 1, end - i - 1);
            i = end + 1;
        } else {
            size_t end = line.find_first_of(" \t", i);
            if (end == std::string::npos) end = line.size();
            token = line.substr(i, end - i);
            i = end;
        }
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_msf(const std::string& text, uint64_t& frames) {
    unsigned m = 0, s = 0, f = 0;
    char c1 = 0, c2 = 0;
    if (sscanf_s(text.c_str(), "%u%c%u%c%u", &m, &c1, 1, &s, &c2, 1, &f) != 5 || c1 != ':' || c2 != ':' || s >= 60 || f >= 75) return false;
    frames = (uint64_t(m) * 60 + s) * 75 + f;
    return true;
}

std::string upper(std::string text) {
    for (auto& ch : text) ch = char(toupper(static_cast<unsigned char>(ch)));
    return text;
}

DataTrack parse_cue(const std::wstring& cue_path) {
    std::string text = read_text_file(cue_path);
    if (text.size() >= 3 && static_cast<unsigned char>(text[0]) == 0xef && static_cast<unsigned char>(text[1]) == 0xbb &&
        static_cast<unsigned char>(text[2]) == 0xbf)
        text.erase(0, 3);
    struct CueTrack {
        int file = -1, number = 0;
        std::string mode;
        long long index0 = -1, index1 = -1;
    };
    std::vector<std::string> files;
    std::vector<CueTrack> tracks;
    size_t pos = 0;
    while (pos < text.size()) {
        size_t end = text.find_first_of("\r\n", pos);
        if (end == std::string::npos) end = text.size();
        auto tokens = cue_tokens(text.substr(pos, end - pos));
        pos = end + 1;
        if (tokens.empty()) continue;
        std::string command = upper(tokens[0]);
        if (command == "FILE" && tokens.size() >= 2) {
            if (tokens.size() >= 3) {
                std::string type = upper(tokens.back());
                if (type != "BINARY" && type != "MOTOROLA")
                    fail(L"The cue sheet uses a " + widen(tokens.back()) + L" file. Only BINARY track files are supported.");
            }
            files.push_back(tokens[1]);
        } else if (command == "TRACK" && tokens.size() >= 3) {
            if (files.empty()) fail(L"The cue sheet has a TRACK before any FILE line.");
            CueTrack track;
            track.file = int(files.size()) - 1;
            track.number = atoi(tokens[1].c_str());
            track.mode = upper(tokens[2]);
            tracks.push_back(track);
        } else if (command == "INDEX" && tokens.size() >= 3 && !tracks.empty()) {
            uint64_t frames = 0;
            if (!parse_msf(tokens[2], frames)) fail(L"The cue sheet has an invalid INDEX time: " + widen(tokens[2]));
            int number = atoi(tokens[1].c_str());
            if (number == 0) tracks.back().index0 = (long long)frames;
            if (number == 1) tracks.back().index1 = (long long)frames;
        }
    }
    if (tracks.empty()) fail(L"\"" + file_name_of(cue_path) + L"\" contains no tracks.");
    // The PlayStation file system lives in the first data track (track 1).
    size_t data = tracks.size();
    for (size_t i = 0; i < tracks.size(); ++i)
        if (tracks[i].mode != "AUDIO") { data = i; break; }
    if (data == tracks.size()) fail(L"The cue sheet has no data track; it is not a PlayStation game disc.");
    const CueTrack& chosen = tracks[data];
    DataTrack result;
    const std::string& mode = chosen.mode;
    if (mode == "MODE1/2048") result.sector_size = 2048;
    else if (mode == "MODE2/2336") result.sector_size = 2336;
    else if (mode == "MODE1/2352" || mode == "MODE2/2352" || mode == "CDI/2352") result.sector_size = 2352;
    else fail(L"Unsupported data track mode in the cue sheet: " + widen(mode));
    if (chosen.index1 < 0) fail(L"The data track in the cue sheet has no INDEX 01.");

    // Locate the track file: relative to the cue sheet, or by its bare name.
    const std::wstring base = directory_of(cue_path);
    std::wstring name = widen(files[size_t(chosen.file)]);
    std::wstring path = name.size() > 1 && (name[1] == L':' || name[0] == L'\\' || name[0] == L'/') ? name : base + L"\\" + name;
    if (!file_exists(path)) path = base + L"\\" + file_name_of(name);
    if (!file_exists(path) && files.size() == 1) {
        std::wstring stem = cue_path.substr(0, cue_path.find_last_of(L'.'));
        if (file_exists(stem + L".bin")) path = stem + L".bin";
    }
    if (!file_exists(path))
        fail(L"The track file \"" + name + L"\" named in the cue sheet was not found next to it.\n\n"
             L"Keep the .cue and .bin files together in one folder.");
    result.path = path;

    // Sector positions in a cue sheet are counted from the start of the
    // track's FILE. Earlier tracks of the same file may use another sector
    // size, so sum them up track by track.
    uint64_t offset = 0;
    long long previous_start = 0;
    unsigned previous_size = 0;
    for (size_t i = 0; i < data; ++i) {
        if (tracks[i].file != chosen.file) continue;
        long long start = tracks[i].index0 >= 0 ? tracks[i].index0 : tracks[i].index1;
        if (previous_size) offset += uint64_t(start - previous_start) * previous_size;
        previous_start = start;
        previous_size = tracks[i].mode == "MODE1/2048" ? 2048 : tracks[i].mode == "MODE2/2336" ? 2336 : 2352;
    }
    if (previous_size) offset += uint64_t(chosen.index1 - previous_start) * previous_size;
    else offset = uint64_t(chosen.index1) * result.sector_size;
    result.offset = offset;

    File file = File::open_read(path);
    uint64_t size = file.size();
    uint64_t end = size;
    // The data track ends where the next track of the same file begins.
    if (data + 1 < tracks.size() && tracks[data + 1].file == chosen.file) {
        long long next = tracks[data + 1].index0 >= 0 ? tracks[data + 1].index0 : tracks[data + 1].index1;
        if (next > chosen.index1) end = std::min(end, offset + uint64_t(next - chosen.index1) * result.sector_size);
    }
    result.sectors = end > offset ? (end - offset) / result.sector_size : 0;
    return result;
}

DataTrack open_image(const std::wstring& path) {
    std::wstring extension = lower(path.substr(path.find_last_of(L'.') == std::wstring::npos ? path.size() : path.find_last_of(L'.')));
    if (extension == L".cue") return parse_cue(path);
    DataTrack track = detect_image(path);
    // A .bin picked directly next to its cue sheet: the bare detection above
    // already handles single-track dumps, which is what PlayStation discs are.
    return track;
}

// ---------------------------------------------------------------------------
// ISO 9660

struct DiscFile {
    std::string name;   // path relative to the disc root, '\\'-separated, no ";1"
    uint32_t lba = 0;
    uint32_t size = 0;
    bool xa_attribute = false;  // directory record carries XA attributes
    bool interleaved = false;   // XA attributes say Form 2 / interleaved data
    bool write_xa = false;      // also write NAME.XA with full Mode 2 sectors
    uint32_t sectors() const { return (size + 2047) / 2048; }
};

struct Volume {
    std::string system_id, volume_id;
    std::vector<DiscFile> files;
};

uint32_t le32(const uint8_t* p) { return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24; }

std::string trimmed(const uint8_t* p, size_t length) {
    std::string text(reinterpret_cast<const char*>(p), length);
    while (!text.empty() && (text.back() == ' ' || text.back() == '\0')) text.pop_back();
    return text;
}

class IsoReader {
public:
    explicit IsoReader(Disc& disc) : disc_(disc) {}

    Volume read() {
        Volume volume;
        uint8_t root[34] = {};
        bool found = false;
        for (uint32_t lba = 16; lba < 32 && !found; ++lba) {
            Sector s = disc_.read_one(lba);
            if (std::memcmp(s.user + 1, "CD001", 5) != 0) break;
            if (s.user[0] == 1) {
                volume.system_id = trimmed(s.user + 8, 32);
                volume.volume_id = trimmed(s.user + 40, 32);
                std::memcpy(root, s.user + 156, 34);
                found = true;
            }
            if (s.user[0] == 0xff) break;
        }
        if (!found) fail(L"The image has no ISO 9660 file system. It is not a PlayStation game disc image.");
        walk(le32(root + 2), le32(root + 10), "", 0, volume.files);
        return volume;
    }

private:
    void walk(uint32_t lba, uint32_t size, const std::string& prefix, int depth, std::vector<DiscFile>& out) {
        if (depth > 8 || size > (16u << 20)) fail(L"The disc's directory structure is damaged.");
        if (std::find(visited_.begin(), visited_.end(), lba) != visited_.end()) return;
        visited_.push_back(lba);
        const uint32_t count = (size + 2047) / 2048;
        std::vector<uint8_t> data(size_t(count) * 2048);
        disc_.read(lba, count);
        for (uint32_t i = 0; i < count; ++i) std::memcpy(data.data() + size_t(i) * 2048, disc_.sector(lba + i).user, 2048);
        data.resize(size);
        size_t pos = 0;
        while (pos < data.size()) {
            const uint8_t length = data[pos];
            if (!length) {  // records never cross a sector: skip the padding
                pos = (pos / 2048 + 1) * 2048;
                continue;
            }
            if (length < 34 || pos + length > data.size()) fail(L"The disc's directory structure is damaged.");
            const uint8_t* record = data.data() + pos;
            pos += length;
            const uint8_t name_length = record[32];
            if (33u + name_length > length) fail(L"The disc's directory structure is damaged.");
            if (name_length == 1 && (record[33] == 0 || record[33] == 1)) continue;  // "." and ".."
            std::string name(reinterpret_cast<const char*>(record + 33), name_length);
            if (size_t semicolon = name.find(';'); semicolon != std::string::npos) name.erase(semicolon);
            if (!name.empty() && name.back() == '.') name.pop_back();
            for (char ch : name)
                if (ch < 0x20 || ch > 0x7e || strchr("\\/:*?\"<>|", ch)) fail(L"The disc contains an unexpected file name.");
            if (name.empty() || name == "." || name == "..") fail(L"The disc contains an unexpected file name.");
            const uint32_t extent = le32(record + 2), bytes = le32(record + 10);
            const uint8_t flags = record[25];
            if (++entries_ > 20000) fail(L"The disc's directory structure is damaged.");
            if (flags & 2) {
                walk(extent, bytes, prefix + name + "\\", depth + 1, out);
                continue;
            }
            DiscFile file;
            file.name = prefix + name;
            file.lba = extent;
            file.size = bytes;
            // CD-XA system use field after the (padded) name.
            const size_t su = 33u + name_length + ((name_length & 1) ? 0 : 1);
            if (su + 14 <= length && record[su + 6] == 'X' && record[su + 7] == 'A') {
                const unsigned attributes = unsigned(record[su + 4]) << 8 | record[su + 5];
                file.xa_attribute = true;
                file.interleaved = (attributes & 0x3000) != 0;  // 0x1000 Form 2, 0x2000 interleaved
            }
            out.push_back(file);
        }
    }

    Disc& disc_;
    std::vector<uint32_t> visited_;
    unsigned entries_ = 0;
};

// ---------------------------------------------------------------------------
// Extraction plan

struct Plan {
    std::wstring image;
    std::wstring output;
    DataTrack track;
    std::vector<DiscFile> files;
    uint64_t total_bytes = 0;
    bool missing_xa = false;  // the image cannot provide raw XA sectors
    std::vector<std::wstring> outputs;  // every file that will be written (relative)
};

std::wstring xa_name(const std::string& name) {
    size_t dot = name.find_last_of('.');
    return widen((dot == std::string::npos ? name : name.substr(0, dot)) + ".XA");
}

const DiscFile* find_file(const std::vector<DiscFile>& files, const char* name) {
    for (const auto& file : files)
        if (_stricmp(file.name.c_str(), name) == 0) return &file;
    return nullptr;
}

// Checks the image is the US disc and builds the list of files to write.
Plan analyse(const std::wstring& image, const std::wstring& output) {
    Plan plan;
    plan.image = image;
    plan.output = output;
    plan.track = open_image(image);
    Disc disc(plan.track);
    Volume volume = IsoReader(disc).read();
    if (volume.system_id != "PLAYSTATION")
        fail(L"This image is not a PlayStation disc (system \"" + widen(volume.system_id) + L"\").\n\n"
             L"Pick an image of the US Gran Turismo disc (" + std::wstring(kExpectedSerial) + L").");
    const DiscFile* cnf = find_file(volume.files, "SYSTEM.CNF");
    if (!cnf || cnf->size > 4096)
        fail(L"This image has no SYSTEM.CNF, so it is not a PlayStation game disc.\n\nPick an image of the US Gran Turismo disc (" +
             std::wstring(kExpectedSerial) + L").");
    std::string config;
    for (uint32_t i = 0; i < cnf->sectors(); ++i)
        config.append(reinterpret_cast<const char*>(disc.read_one(cnf->lba + i).user), 2048);
    config.resize(cnf->size);
    std::string boot;
    if (size_t at = upper(config).find("BOOT"); at != std::string::npos) {
        size_t end = config.find_first_of("\r\n", at);
        boot = config.substr(at, end == std::string::npos ? std::string::npos : end - at);
    }
    std::string serial = boot;
    if (size_t slash = serial.find_last_of("\\:"); slash != std::string::npos) serial.erase(0, slash + 1);
    if (size_t semicolon = serial.find(';'); semicolon != std::string::npos) serial.erase(semicolon);
    while (!serial.empty() && (serial.back() == ' ' || serial.back() == '\t')) serial.pop_back();
    if (_stricmp(serial.c_str(), kExpectedBoot) != 0 || volume.volume_id != kExpectedVolume)
        fail(L"This is not the US Gran Turismo disc.\n\nFound: volume \"" + widen(volume.volume_id) + L"\", boot file \"" +
             widen(serial.empty() ? std::string("none") : serial) + L"\".\nExpected: volume \"" + widen(kExpectedVolume) +
             L"\", boot file \"" + widen(kExpectedBoot) + L"\" (" + kExpectedSerial + L").\n\n"
             L"This port only runs with the US release of the game.");
    std::wstring missing;
    for (const char* name : kRequiredFiles)
        if (!find_file(volume.files, name)) missing += L"  " + widen(name) + L"\n";
    if (!missing.empty())
        fail(L"The image is the US Gran Turismo disc, but these files are missing from it:\n" + missing +
             L"\nThe image is incomplete or modified. Make a new dump of your disc.");

    for (auto& file : volume.files) {
        bool needs_xa = file.interleaved;
        for (const char* name : kXaFiles) needs_xa = needs_xa || _stricmp(file.name.c_str(), name) == 0;
        if (needs_xa) {
            // A raw image must hold real Mode 2 sectors for these files.
            if (disc.raw() && plan.track.sector_size != 2048) {
                Sector s = disc.read_one(file.lba);
                if (!s.mode2) plan.missing_xa = true;
                else file.write_xa = true;
            } else {
                plan.missing_xa = true;
            }
        }
        if (file.write_xa && find_file(volume.files, narrow(xa_name(file.name)).c_str())) file.write_xa = false;  // name taken on disc
        plan.total_bytes += file.size;
        plan.outputs.push_back(widen(file.name));
        if (file.write_xa) {
            plan.total_bytes += uint64_t(file.sectors()) * 2336;
            plan.outputs.push_back(xa_name(file.name));
        }
        if (uint64_t(file.lba) + file.sectors() > plan.track.sectors)
            fail(L"The disc image is truncated: " + widen(file.name) + L" ends after the end of the image.\n\n"
                 L"Make a new, complete dump of your disc.");
    }
    plan.files = std::move(volume.files);
    return plan;
}

// ---------------------------------------------------------------------------
// Extraction

struct Progress {
    std::atomic<uint64_t> done{0};
    std::atomic<int> file{-1};
    std::atomic<bool> cancel{false};
};

void create_directories(const std::wstring& path) {
    if (path.empty()) return;
    DWORD attributes = GetFileAttributesW(path.c_str());
    if (attributes != INVALID_FILE_ATTRIBUTES) {
        if (!(attributes & FILE_ATTRIBUTE_DIRECTORY)) fail(L"\"" + path + L"\" exists but is not a folder.", kIoError);
        return;
    }
    std::wstring parent = directory_of(path);
    if (parent != path && parent.size() > 2) create_directories(parent);
    if (!CreateDirectoryW(path.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS) {
        DWORD error = GetLastError();
        fail(L"Cannot create the folder \"" + path + L"\":\n" + system_message(error) +
             (error == ERROR_ACCESS_DENIED ? L"\n\nMove the game folder somewhere you can write to (for example Documents) and run setup again." : L""),
             kIoError);
    }
}

class PartialFile {
public:
    PartialFile(std::wstring final_path) : final_(std::move(final_path)), temporary_(final_ + L".partial"), file_(File::create(temporary_)) {}
    ~PartialFile() {
        if (!committed_) {
            file_.close();
            DeleteFileW(temporary_.c_str());
        }
    }
    File& file() { return file_; }
    void commit() {
        file_.close();
        if (!MoveFileExW(temporary_.c_str(), final_.c_str(), MOVEFILE_REPLACE_EXISTING))
            fail(L"Cannot replace \"" + final_ + L"\":\n" + system_message(GetLastError()), kIoError);
        committed_ = true;
    }

private:
    std::wstring final_, temporary_;
    File file_;
    bool committed_ = false;
};

void extract(const Plan& plan, Progress& progress) {
    create_directories(plan.output);
    ULARGE_INTEGER free_bytes{};
    if (GetDiskFreeSpaceExW(plan.output.c_str(), &free_bytes, nullptr, nullptr) && free_bytes.QuadPart < plan.total_bytes + (64ull << 20))
        fail(L"Not enough free disk space in \"" + plan.output + L"\".\n\nNeeded: " + format_size(plan.total_bytes) + L"\nFree: " +
             format_size(free_bytes.QuadPart), kIoError);
    Disc disc(plan.track);
    constexpr uint32_t kRun = 256;  // sectors per read
    std::vector<uint8_t> data(size_t(kRun) * 2048), xa(size_t(kRun) * 2336);
    for (size_t index = 0; index < plan.files.size(); ++index) {
        const DiscFile& entry = plan.files[index];
        progress.file = int(index);
        const std::wstring name = widen(entry.name);
        const std::wstring target = plan.output + L"\\" + name;
        create_directories(directory_of(target));
        PartialFile out(target);
        std::unique_ptr<PartialFile> out_xa;
        if (entry.write_xa) out_xa = std::make_unique<PartialFile>(plan.output + L"\\" + xa_name(entry.name));
        uint32_t remaining = entry.size;
        for (uint32_t first = 0; first < entry.sectors(); first += kRun) {
            if (progress.cancel) throw Cancelled{};
            const uint32_t count = std::min(kRun, entry.sectors() - first);
            disc.read(entry.lba + first, count);
            size_t used = 0;
            for (uint32_t i = 0; i < count; ++i) {
                Sector s = disc.sector(entry.lba + first + i);
                const uint32_t take = std::min<uint32_t>(remaining, 2048);
                std::memcpy(data.data() + used, s.user, take);
                used += take;
                remaining -= take;
                if (out_xa) {
                    if (!s.mode2) fail(L"Sector " + std::to_wstring(entry.lba + first + i) + L" of " + name + L" is not a Mode 2 sector; the XA audio cannot be copied.");
                    std::memcpy(xa.data() + size_t(i) * 2336, s.mode2, 2336);
                }
            }
            out.file().write(data.data(), used, name);
            if (out_xa) out_xa->file().write(xa.data(), size_t(count) * 2336, xa_name(entry.name));
            progress.done += used + (out_xa ? uint64_t(count) * 2336 : 0);
        }
        out.commit();
        if (out_xa) out_xa->commit();
    }
}

// ---------------------------------------------------------------------------
// Output for the headless mode

void print(const std::wstring& text) {
    static HANDLE handle = [] {
        HANDLE h = GetStdHandle(STD_ERROR_HANDLE);
        if (!h || h == INVALID_HANDLE_VALUE || GetFileType(h) == FILE_TYPE_UNKNOWN) {
            if (AttachConsole(ATTACH_PARENT_PROCESS))
                h = CreateFileW(L"CONOUT$", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        }
        return h;
    }();
    if (!handle || handle == INVALID_HANDLE_VALUE) return;
    std::string bytes = narrow(text + L"\n");
    DWORD written = 0, mode = 0;
    if (GetConsoleMode(handle, &mode)) {
        std::wstring line = text + L"\n";
        WriteConsoleW(handle, line.data(), DWORD(line.size()), &written, nullptr);
    } else {
        WriteFile(handle, bytes.data(), DWORD(bytes.size()), &written, nullptr);
    }
}

std::wstring full_path(const std::wstring& path) {
    DWORD n = GetFullPathNameW(path.c_str(), 0, nullptr, nullptr);
    if (!n) return path;
    std::wstring out(n, L'\0');
    n = GetFullPathNameW(path.c_str(), n, out.data(), nullptr);
    out.resize(n);
    while (out.size() > 3 && (out.back() == L'\\' || out.back() == L'/')) out.pop_back();
    return out;
}

const wchar_t kNoXaText[] =
    L"This image only holds 2048-byte sectors, so the music and movie sound (MUSIC.XA, STREAM.XA) could not be extracted. "
    L"The game runs, but without music and movie audio.\n\n"
    L"For sound, make a raw dump of your disc (.bin + .cue, 2352-byte sectors) and run setup again with it.";

int run_headless(const std::wstring& image, const std::wstring& output) {
    try {
        Plan plan = analyse(full_path(image), full_path(output));
        Progress progress;
        extract(plan, progress);
        print(L"Extracted " + std::to_wstring(plan.outputs.size()) + L" files (" + format_size(plan.total_bytes) + L") to " + plan.output);
        if (plan.missing_xa) {
            print(kNoXaText);
            return kNoXa;
        }
        return kOk;
    } catch (const SetupError& error) {
        print(L"Error: " + error.message);
        return error.code;
    } catch (const Cancelled&) {
        return kCancelled;
    } catch (const std::exception& error) {
        print(L"Error: " + widen(error.what()));
        return kIoError;
    }
}

// ---------------------------------------------------------------------------
// GUI

constexpr UINT WM_APP_DONE = WM_APP + 1;
constexpr int kIdCancel = 100;
constexpr UINT_PTR kTimer = 1;

struct Ui {
    HWND window = nullptr, label = nullptr, file_label = nullptr, bar = nullptr, cancel = nullptr;
    HFONT font = nullptr;
    const Plan* plan = nullptr;
    Progress progress;
    int result = kOk;
    std::wstring error;
    bool finished = false;
};
Ui g_ui;

int scale(int value) {
    static int dpi = [] {
        HDC dc = GetDC(nullptr);
        int d = dc ? GetDeviceCaps(dc, LOGPIXELSY) : 96;
        if (dc) ReleaseDC(nullptr, dc);
        return d > 0 ? d : 96;
    }();
    return MulDiv(value, dpi, 96);
}

DWORD WINAPI worker(void*) {
    try {
        extract(*g_ui.plan, g_ui.progress);
        g_ui.result = g_ui.plan->missing_xa ? kNoXa : kOk;
    } catch (const SetupError& error) {
        g_ui.result = error.code;
        g_ui.error = error.message;
    } catch (const Cancelled&) {
        g_ui.result = kCancelled;
    } catch (const std::exception& error) {
        g_ui.result = kIoError;
        g_ui.error = widen(error.what());
    }
    PostMessageW(g_ui.window, WM_APP_DONE, 0, 0);
    return 0;
}

void request_cancel() {
    if (g_ui.finished || g_ui.progress.cancel) return;
    if (MessageBoxW(g_ui.window, L"Stop extracting? The data folder will be incomplete until you run setup again.", kTitle,
                    MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2) == IDYES) {
        g_ui.progress.cancel = true;
        EnableWindow(g_ui.cancel, FALSE);
        SetWindowTextW(g_ui.file_label, L"Stopping...");
    }
}

LRESULT CALLBACK window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_TIMER: {
        const Plan& plan = *g_ui.plan;
        const uint64_t done = g_ui.progress.done;
        SendMessageW(g_ui.bar, PBM_SETPOS, plan.total_bytes ? WPARAM(done * 1000 / plan.total_bytes) : 0, 0);
        const int file = g_ui.progress.file;
        if (file >= 0 && !g_ui.progress.cancel) {
            std::wstring text = widen(plan.files[size_t(file)].name) + L"  (" + std::to_wstring(file + 1) + L" of " +
                                std::to_wstring(plan.files.size()) + L", " + format_size(done) + L" of " + format_size(plan.total_bytes) + L")";
            wchar_t current[512] = {};
            GetWindowTextW(g_ui.file_label, current, 512);
            if (text != current) SetWindowTextW(g_ui.file_label, text.c_str());
        }
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wparam) == kIdCancel || LOWORD(wparam) == IDCANCEL) request_cancel();
        return 0;
    case WM_CLOSE:
        request_cancel();
        return 0;
    case WM_APP_DONE:
        g_ui.finished = true;
        KillTimer(window, kTimer);
        SendMessageW(g_ui.bar, PBM_SETPOS, g_ui.result == kOk || g_ui.result == kNoXa ? 1000 : 0, 0);
        DestroyWindow(window);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wparam, lparam);
}

int run_progress_window(HINSTANCE instance, const Plan& plan) {
    g_ui.plan = &plan;
    NONCLIENTMETRICSW metrics{sizeof metrics};
    if (SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof metrics, &metrics, 0)) g_ui.font = CreateFontIndirectW(&metrics.lfMessageFont);
    WNDCLASSEXW window_class{sizeof window_class};
    window_class.lpfnWndProc = window_proc;
    window_class.hInstance = instance;
    window_class.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(1));
    window_class.hIconSm = window_class.hIcon;
    window_class.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    window_class.hbrBackground = GetSysColorBrush(COLOR_BTNFACE);
    window_class.lpszClassName = L"TurismoSetupProgress";
    RegisterClassExW(&window_class);

    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT frame{0, 0, scale(460), scale(150)};
    AdjustWindowRect(&frame, style, FALSE);
    const int width = frame.right - frame.left, height = frame.bottom - frame.top;
    RECT work{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &work, 0);
    g_ui.window = CreateWindowExW(0, window_class.lpszClassName, kTitle, style, work.left + (work.right - work.left - width) / 2,
                                  work.top + (work.bottom - work.top - height) / 2, width, height, nullptr, nullptr, instance, nullptr);
    if (!g_ui.window) fail(L"Cannot open the progress window.", kIoError);
    auto child = [&](const wchar_t* cls, const wchar_t* text, DWORD child_style, int x, int y, int w, int h, int id) {
        HWND control = CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | child_style, scale(x), scale(y), scale(w), scale(h),
                                       g_ui.window, reinterpret_cast<HMENU>(INT_PTR(id)), instance, nullptr);
        if (g_ui.font) SendMessageW(control, WM_SETFONT, WPARAM(g_ui.font), TRUE);
        return control;
    };
    std::wstring heading = L"Copying game files from " + file_name_of(plan.image) + L" ...";
    g_ui.label = child(L"STATIC", heading.c_str(), SS_LEFT | SS_ENDELLIPSIS | SS_NOPREFIX, 16, 14, 428, 20, 0);
    g_ui.file_label = child(L"STATIC", L"", SS_LEFT | SS_ENDELLIPSIS | SS_NOPREFIX, 16, 38, 428, 20, 0);
    g_ui.bar = child(PROGRESS_CLASSW, L"", PBS_SMOOTH, 16, 64, 428, 20, 0);
    SendMessageW(g_ui.bar, PBM_SETRANGE32, 0, 1000);
    g_ui.cancel = child(L"BUTTON", L"Cancel", BS_PUSHBUTTON | WS_TABSTOP, 344, 104, 100, 28, kIdCancel);
    ShowWindow(g_ui.window, SW_SHOWNORMAL);
    UpdateWindow(g_ui.window);
    SetTimer(g_ui.window, kTimer, 100, nullptr);

    HANDLE thread = CreateThread(nullptr, 0, worker, nullptr, 0, nullptr);
    if (!thread) {
        DestroyWindow(g_ui.window);
        fail(L"Cannot start the extraction:\n" + system_message(GetLastError()), kIoError);
    }
    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        if (!IsDialogMessageW(g_ui.window, &message)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
    if (g_ui.font) DeleteObject(g_ui.font);
    return g_ui.result;
}

std::wstring exe_directory() {
    std::wstring path(MAX_PATH, L'\0');
    for (;;) {
        DWORD n = GetModuleFileNameW(nullptr, path.data(), DWORD(path.size()));
        if (n == 0) return L".";
        if (n < path.size()) {
            path.resize(n);
            break;
        }
        path.resize(path.size() * 2);
    }
    return directory_of(path);
}

std::wstring pick_image() {
    std::wstring file(32768, L'\0');
    OPENFILENAMEW dialog{sizeof dialog};
    dialog.lpstrFilter = L"Disc images (*.cue, *.bin, *.iso, *.img)\0*.cue;*.bin;*.iso;*.img\0All files (*.*)\0*.*\0";
    dialog.lpstrFile = file.data();
    dialog.nMaxFile = DWORD(file.size());
    dialog.lpstrTitle = L"Select your Gran Turismo (US) disc image";
    dialog.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_HIDEREADONLY | OFN_EXPLORER;
    if (!GetOpenFileNameW(&dialog)) {
        DWORD error = CommDlgExtendedError();
        if (error) MessageBoxW(nullptr, (L"The file dialog failed (error " + std::to_wstring(error) + L").").c_str(), kTitle, MB_OK | MB_ICONERROR);
        return {};
    }
    file.resize(wcslen(file.c_str()));
    return file;
}

int run_gui(HINSTANCE instance, std::wstring image) {
    INITCOMMONCONTROLSEX controls{sizeof controls, ICC_PROGRESS_CLASS | ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&controls);
    const std::wstring output = exe_directory() + L"\\data";
    if (image.empty()) {
        image = pick_image();
        if (image.empty()) return kCancelled;
    }
    Plan plan;
    try {
        HCURSOR previous = SetCursor(LoadCursorW(nullptr, IDC_WAIT));
        plan = analyse(full_path(image), output);
        SetCursor(previous);
    } catch (const SetupError& error) {
        MessageBoxW(nullptr, error.message.c_str(), kTitle, MB_OK | MB_ICONERROR);
        return error.code;
    } catch (const std::exception& error) {
        MessageBoxW(nullptr, widen(error.what()).c_str(), kTitle, MB_OK | MB_ICONERROR);
        return kIoError;
    }

    unsigned existing = 0;
    for (const auto& name : plan.outputs)
        if (file_exists(output + L"\\" + name)) ++existing;
    if (existing) {
        std::wstring question = L"The data folder already contains " + std::to_wstring(existing) +
                                (existing == 1 ? L" game file" : L" game files") + L":\n" + output +
                                L"\n\nReplace them with the files from this disc image?";
        if (MessageBoxW(nullptr, question.c_str(), kTitle, MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2) != IDYES) return kCancelled;
    }
    if (plan.missing_xa) {
        std::wstring question = std::wstring(kNoXaText) + L"\n\nExtract the other files anyway?";
        if (MessageBoxW(nullptr, question.c_str(), kTitle, MB_YESNO | MB_ICONWARNING) != IDYES) return kCancelled;
    }

    int result;
    try {
        result = run_progress_window(instance, plan);
    } catch (const SetupError& error) {
        MessageBoxW(nullptr, error.message.c_str(), kTitle, MB_OK | MB_ICONERROR);
        return error.code;
    }
    switch (result) {
    case kOk:
        MessageBoxW(nullptr, (L"Done. The game files are in:\n" + output + L"\n\nStart the game with turismo.exe.").c_str(), kTitle,
                    MB_OK | MB_ICONINFORMATION);
        break;
    case kNoXa:
        MessageBoxW(nullptr, (L"The game files are in:\n" + output + L"\n\nMusic and movie sound are missing: run setup again with a raw .bin/.cue dump to add them.").c_str(),
                    kTitle, MB_OK | MB_ICONWARNING);
        break;
    case kCancelled:
        MessageBoxW(nullptr, L"Extraction was cancelled. The data folder is incomplete; run setup again before playing.", kTitle,
                    MB_OK | MB_ICONWARNING);
        break;
    default:
        MessageBoxW(nullptr, (L"Extraction failed:\n\n" + g_ui.error).c_str(), kTitle, MB_OK | MB_ICONERROR);
    }
    return result;
}

}  // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
    int argc = 0;
    wchar_t** argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    std::vector<std::wstring> args;
    for (int i = 1; argv && i < argc; ++i) args.emplace_back(argv[i]);
    if (argv) LocalFree(argv);
    if (!args.empty() && args[0] == L"--extract") {
        if (args.size() != 3) {
            print(L"Usage: turismo-setup.exe --extract IMAGE OUTDIR");
            return kIoError;
        }
        return run_headless(args[1], args[2]);
    }
    // An image dropped onto the exe skips the file dialog.
    return run_gui(instance, args.empty() ? std::wstring() : args[0]);
}
