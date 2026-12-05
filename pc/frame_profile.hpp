#pragma once
// Optional per-frame CPU section timing for performance work (PC extension).
// Disabled unless frame_profile_enable(true) is called (turismo-fps-bench);
// a disabled scope costs one relaxed load.
#include <atomic>
#include <chrono>
#include <cstdint>

namespace turismo {
enum class ProfileSection : unsigned {
    Frame, Setup, Sky, Road, Cars, QueueDraw, Mirror, Hud, Present,
    FlushConvert, BackendDraw, FenceWait, Acquire, QueueSubmit, QueuePresent,
    GpuTime, GpuBin, GpuRaster, DrawSort, DrawSubmit, RoadVisibility, RoadBlocks, RoadConcat, RoadScene, CountJobs, CountPrimitives,
    Count
};
inline const char* profile_section_name(ProfileSection s) {
    static const char* names[] = {"frame", "setup", "sky", "road", "cars", "queue.draw", "mirror", "hud", "present",
                                  "  flush/convert", "  backend.draw", "  fence wait", "  acquire", "  queue submit", "  queue present", "gpu busy (per submit)", "  gpu bin", "  gpu raster",
                                  "  draw sort", "  draw submit", "  road visibility", "  road blocks", "  road concat", "  road scene", "#jobs", "#primitives"};
    return names[unsigned(s)];
}
struct FrameProfile {
    std::atomic<bool> enabled{false};
    std::atomic<std::uint64_t> ns[unsigned(ProfileSection::Count)]{};
    std::atomic<std::uint64_t> calls[unsigned(ProfileSection::Count)]{};
    void reset() { for (auto& v : ns) v = 0; for (auto& v : calls) v = 0; }
};
inline FrameProfile& frame_profile() { static FrameProfile p; return p; }
inline void frame_profile_enable(bool on) { frame_profile().enabled.store(on, std::memory_order_relaxed); }
inline void frame_profile_count(ProfileSection s, std::uint64_t n) {
    if (frame_profile().enabled.load(std::memory_order_relaxed)) frame_profile().calls[unsigned(s)].fetch_add(n, std::memory_order_relaxed);
}

class ProfileScope {
public:
    explicit ProfileScope(ProfileSection s) : section_(s), on_(frame_profile().enabled.load(std::memory_order_relaxed)) {
        if (on_) start_ = std::chrono::steady_clock::now();
    }
    ~ProfileScope() {
        if (!on_) return;
        const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - start_).count();
        frame_profile().ns[unsigned(section_)].fetch_add(std::uint64_t(elapsed), std::memory_order_relaxed);
        frame_profile().calls[unsigned(section_)].fetch_add(1, std::memory_order_relaxed);
    }
    ProfileScope(const ProfileScope&) = delete;
    ProfileScope& operator=(const ProfileScope&) = delete;
private:
    ProfileSection section_;
    bool on_;
    std::chrono::steady_clock::time_point start_{};
};
}
