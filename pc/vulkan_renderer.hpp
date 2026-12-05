#pragma once
// Vulkan graphics backend (PC extension): executes PrimitiveRenderer draws
// on the graphics card (compute rasterizer, pc/shaders) and presents frames
// through its own swapchain. Requires Vulkan 1.2 with shaderInt64,
// 16-bit storage buffers and buffer device addresses (every desktop GPU of
// the last decade); otherwise construction throws and the platform falls
// back to the software renderer.
#include "gpu_backend.hpp"
#include "formats.hpp"
#include <SDL3/SDL.h>
#include <memory>
#include <string>

namespace turismo {
// A frame to present: a CPU image, a 15-bit surface region, or a 24-bit
// VRAM display (surface = VRAM, x in 16-bit words).
struct PresentSource {
    enum class Format { Argb8888, Bgr555, Rgb24 } format{Format::Argb8888};
    const Image* image{};
    GpuBackend::Surface surface{};
    int x{}, y{}, width{}, height{};
};
class VulkanRenderer final : public GpuBackend {
public:
    explicit VulkanRenderer(SDL_Window* window);
    ~VulkanRenderer() override;
    VulkanRenderer(const VulkanRenderer&) = delete;
    VulkanRenderer& operator=(const VulkanRenderer&) = delete;
    Surface create_surface(int width, int height) override;
    void destroy_surface(Surface) override;
    void copy_surface(Surface source, Surface destination) override;
    void copy_rect(Surface source, int sx, int sy, Surface destination, int dx, int dy, int width, int height) override;
    void write(Surface, int x, int y, int width, int height, const std::uint16_t* pixels) override;
    void draw(Surface destination, Surface vram, std::span<const GpuCommand> commands, GpuRect region) override;
    void read(Surface, int x, int y, int width, int height, std::uint16_t* pixels) override;
    bool has_surface(Surface) const;
    std::pair<int,int> surface_size(Surface) const;
    // Draws the source into the window rectangle (pixels, black around it),
    // submits all queued work and presents (vsync).
    void present(const PresentSource&, float x, float y, float width, float height);
    // Submits queued work without presenting (e.g. while minimized).
    void submit();
    const std::string& device_name() const;
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
}
