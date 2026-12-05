#include "vulkan_renderer.hpp"
#include "render_settings.hpp"
#include "frame_profile.hpp"
#define VK_NO_PROTOTYPES
#include <vulkan/vulkan.h>
#include <SDL3/SDL_vulkan.h>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <stdexcept>
#include <unordered_map>
#include <vector>

namespace turismo {
namespace {
#include "shaders/raster.comp.spv.h"
#include "shaders/bin.comp.spv.h"
#include "shaders/bin_ballot.comp.spv.h"
#include "shaders/present.vert.spv.h"
#include "shaders/present.frag.spv.h"

#define TURISMO_VK_INSTANCE_FUNCTIONS(X) \
    X(vkDestroyInstance) X(vkEnumeratePhysicalDevices) X(vkGetPhysicalDeviceProperties) X(vkGetPhysicalDeviceProperties2) X(vkGetPhysicalDeviceFeatures2) \
    X(vkGetPhysicalDeviceQueueFamilyProperties) X(vkGetPhysicalDeviceMemoryProperties) X(vkGetPhysicalDeviceSurfaceSupportKHR) \
    X(vkGetPhysicalDeviceSurfaceCapabilitiesKHR) X(vkGetPhysicalDeviceSurfaceFormatsKHR) X(vkGetPhysicalDeviceSurfacePresentModesKHR) X(vkCreateDevice) X(vkGetDeviceProcAddr) \
    X(vkDestroySurfaceKHR) X(vkEnumerateDeviceExtensionProperties)
#define TURISMO_VK_DEVICE_FUNCTIONS(X) \
    X(vkDestroyDevice) X(vkGetDeviceQueue) X(vkDeviceWaitIdle) X(vkCreateBuffer) X(vkDestroyBuffer) X(vkGetBufferMemoryRequirements) \
    X(vkAllocateMemory) X(vkFreeMemory) X(vkBindBufferMemory) X(vkMapMemory) X(vkGetBufferDeviceAddress) X(vkCreateCommandPool) \
    X(vkDestroyCommandPool) X(vkResetCommandPool) X(vkAllocateCommandBuffers) X(vkBeginCommandBuffer) X(vkEndCommandBuffer) \
    X(vkCreateFence) X(vkDestroyFence) X(vkWaitForFences) X(vkResetFences) X(vkCreateSemaphore) X(vkDestroySemaphore) \
    X(vkQueueSubmit) X(vkQueuePresentKHR) X(vkCreateSwapchainKHR) X(vkDestroySwapchainKHR) X(vkGetSwapchainImagesKHR) \
    X(vkAcquireNextImageKHR) X(vkCreateImageView) X(vkDestroyImageView) X(vkCreateRenderPass) X(vkDestroyRenderPass) \
    X(vkCreateFramebuffer) X(vkDestroyFramebuffer) X(vkCreateShaderModule) X(vkDestroyShaderModule) X(vkCreatePipelineLayout) \
    X(vkDestroyPipelineLayout) X(vkCreateComputePipelines) X(vkCreateGraphicsPipelines) X(vkDestroyPipeline) \
    X(vkCmdPipelineBarrier) X(vkCmdCopyBuffer) X(vkCmdFillBuffer) X(vkCmdBindPipeline) X(vkCmdPushConstants) X(vkCmdDispatch) \
    X(vkCmdBeginRenderPass) X(vkCmdEndRenderPass) X(vkCmdSetViewport) X(vkCmdSetScissor) X(vkCmdDraw) \
    X(vkCreateQueryPool) X(vkDestroyQueryPool) X(vkCmdResetQueryPool) X(vkCmdWriteTimestamp) X(vkGetQueryPoolResults)

void check(VkResult result, const char* what) {
    if (result != VK_SUCCESS) throw std::runtime_error(std::string("Vulkan: ") + what + " failed (" + std::to_string(int(result)) + ")");
}
struct Buffer {
    VkBuffer buffer = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkDeviceSize size = 0;
    VkDeviceAddress address = 0;
    std::uint8_t* mapped = nullptr;
};
struct RasterPush {
    std::uint64_t commands, bins, offsets, dst, vram, bounds;
    std::int32_t dst_width, dst_height, origin_x, origin_y, region_w, region_h, bins_x, pad;
};
struct BinPush {
    std::uint64_t commands, bins, offsets;
    std::uint32_t count;
    std::int32_t origin_x, origin_y, region_w, region_h, bins_x, pad0, pad1;
};
struct PresentPush {
    std::uint64_t source;
    std::int32_t format, stride, src_x, src_y, src_w, src_h;
    float dst_x, dst_y, dst_w, dst_h;
};
enum class Memory { Device, Upload, Readback };
}

struct VulkanRenderer::Impl {
    SDL_Window* window{};
    PFN_vkGetInstanceProcAddr get_instance_proc{};
#define TURISMO_DECLARE(name) PFN_##name name{};
    TURISMO_VK_INSTANCE_FUNCTIONS(TURISMO_DECLARE)
    TURISMO_VK_DEVICE_FUNCTIONS(TURISMO_DECLARE)
#undef TURISMO_DECLARE
    VkInstance instance = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkPhysicalDevice physical = VK_NULL_HANDLE;
    VkPhysicalDeviceMemoryProperties memory_properties{};
    VkDevice device = VK_NULL_HANDLE;
    VkQueue queue = VK_NULL_HANDLE;
    std::uint32_t queue_family = 0;
    std::string name;
    // Swapchain.
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    VkFormat swap_format = VK_FORMAT_B8G8R8A8_UNORM;
    VkExtent2D extent{};
    std::vector<VkImage> images;
    std::vector<VkImageView> views;
    std::vector<VkFramebuffer> framebuffers;
    std::vector<VkSemaphore> rendered;
    VkRenderPass render_pass = VK_NULL_HANDLE;
    bool swapchain_dirty = true;
    bool present_vsync = true;
    // Pipelines (push constants only; buffers are addressed directly).
    VkPipelineLayout compute_layout = VK_NULL_HANDLE, present_layout = VK_NULL_HANDLE;
    VkPipeline raster = VK_NULL_HANDLE, binning = VK_NULL_HANDLE, binning_ballot = VK_NULL_HANDLE, presenting = VK_NULL_HANDLE;
    // Frames in flight: command buffer, upload arena and acquire semaphore.
    struct Slot {
        VkCommandPool pool = VK_NULL_HANDLE;
        VkCommandBuffer cmd = VK_NULL_HANDLE;
        VkFence fence = VK_NULL_HANDLE;
        VkSemaphore acquired = VK_NULL_HANDLE;
        std::uint64_t serial = 0;       // of its last submission, 0 = none
        bool recording = false;
        std::vector<Buffer> arena;
        std::size_t chunk = 0;
        VkDeviceSize used = 0;
        VkQueryPool queries = VK_NULL_HANDLE; // GPU timestamps while profiling
        bool timed = false, marked = false;
        unsigned draws = 0; // timed draw() calls (3 timestamps each)
    };
    Slot slots[2];
    unsigned current = 0;
    std::uint64_t submitted = 0, completed = 0;
    struct Retired { Buffer buffer; std::uint64_t serial; };
    std::deque<Retired> garbage;
    struct SurfaceRecord { Buffer buffer; int width{}, height{}; };
    std::unordered_map<Surface, SurfaceRecord> surfaces;
    Surface next_surface = 1;
    Buffer bins, readback;
    std::vector<std::uint32_t> grid, offsets;
    double timestamp_period = 0; // ns per tick, 0 = no timestamps

    template <class F> F load_instance(const char* proc) { return reinterpret_cast<F>(get_instance_proc(instance, proc)); }

    void create_instance() {
        get_instance_proc = reinterpret_cast<PFN_vkGetInstanceProcAddr>(SDL_Vulkan_GetVkGetInstanceProcAddr());
        if (!get_instance_proc) throw std::runtime_error(std::string("Vulkan loader: ") + SDL_GetError());
        auto create = load_instance<PFN_vkCreateInstance>("vkCreateInstance");
        auto version = load_instance<PFN_vkEnumerateInstanceVersion>("vkEnumerateInstanceVersion");
        std::uint32_t api = VK_API_VERSION_1_0;
        if (!create || !version || version(&api) != VK_SUCCESS || api < VK_API_VERSION_1_2)
            throw std::runtime_error("Vulkan 1.2 is not available");
        Uint32 count = 0;
        const char* const* required = SDL_Vulkan_GetInstanceExtensions(&count);
        if (!required) throw std::runtime_error(std::string("Vulkan surface extensions: ") + SDL_GetError());
        std::vector<const char*> extensions(required, required + count);
        std::vector<const char*> layers;
        if (const char* validation = SDL_getenv("TURISMO_VULKAN_VALIDATION"); validation && *validation == '1') {
            // Only when installed (Vulkan SDK); otherwise instance creation would fail.
            auto enumerate = load_instance<PFN_vkEnumerateInstanceLayerProperties>("vkEnumerateInstanceLayerProperties");
            std::uint32_t layer_count = 0;
            std::vector<VkLayerProperties> available;
            if (enumerate && enumerate(&layer_count, nullptr) == VK_SUCCESS) {
                available.resize(layer_count);
                if (enumerate(&layer_count, available.data()) != VK_SUCCESS) available.clear();
            }
            bool found = false;
            for (const auto& layer : available) found = found || std::strcmp(layer.layerName, "VK_LAYER_KHRONOS_validation") == 0;
            if (found) layers.push_back("VK_LAYER_KHRONOS_validation");
            else SDL_Log("Vulkan validation layer is not installed; running without it.");
        }
        VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
        app.pApplicationName = "Turismo"; app.apiVersion = VK_API_VERSION_1_2;
        VkInstanceCreateInfo info{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
        info.pApplicationInfo = &app;
        info.enabledExtensionCount = std::uint32_t(extensions.size()); info.ppEnabledExtensionNames = extensions.data();
        info.enabledLayerCount = std::uint32_t(layers.size()); info.ppEnabledLayerNames = layers.data();
        check(create(&info, nullptr, &instance), "vkCreateInstance");
#define TURISMO_LOAD(name) name = load_instance<PFN_##name>(#name); if (!name) throw std::runtime_error("Vulkan: missing " #name);
        TURISMO_VK_INSTANCE_FUNCTIONS(TURISMO_LOAD)
#undef TURISMO_LOAD
        if (!SDL_Vulkan_CreateSurface(window, instance, nullptr, &surface))
            throw std::runtime_error(std::string("Vulkan surface: ") + SDL_GetError());
    }
    void pick_device() {
        std::uint32_t count = 0;
        vkEnumeratePhysicalDevices(instance, &count, nullptr);
        std::vector<VkPhysicalDevice> devices(count);
        vkEnumeratePhysicalDevices(instance, &count, devices.data());
        int best = -1;
        std::string rejected;
        for (auto candidate : devices) {
            VkPhysicalDeviceProperties properties;
            vkGetPhysicalDeviceProperties(candidate, &properties);
            VkPhysicalDeviceVulkan12Features f12{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES};
            VkPhysicalDeviceVulkan11Features f11{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES};
            f11.pNext = &f12;
            VkPhysicalDeviceFeatures2 features{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
            features.pNext = &f11;
            if (properties.apiVersion < VK_API_VERSION_1_2) { rejected += std::string(properties.deviceName) + " (Vulkan < 1.2); "; continue; }
            vkGetPhysicalDeviceFeatures2(candidate, &features);
            if (!features.features.shaderInt64 || !f11.storageBuffer16BitAccess || !f12.bufferDeviceAddress) {
                rejected += std::string(properties.deviceName) + " (missing features); "; continue;
            }
            std::uint32_t extension_count = 0;
            vkEnumerateDeviceExtensionProperties(candidate, nullptr, &extension_count, nullptr);
            std::vector<VkExtensionProperties> extensions(extension_count);
            vkEnumerateDeviceExtensionProperties(candidate, nullptr, &extension_count, extensions.data());
            if (std::none_of(extensions.begin(), extensions.end(), [](const auto& e) { return std::strcmp(e.extensionName, VK_KHR_SWAPCHAIN_EXTENSION_NAME) == 0; })) continue;
            std::uint32_t family_count = 0;
            vkGetPhysicalDeviceQueueFamilyProperties(candidate, &family_count, nullptr);
            std::vector<VkQueueFamilyProperties> families(family_count);
            vkGetPhysicalDeviceQueueFamilyProperties(candidate, &family_count, families.data());
            for (std::uint32_t i = 0; i < family_count; ++i) {
                VkBool32 present = VK_FALSE;
                vkGetPhysicalDeviceSurfaceSupportKHR(candidate, i, surface, &present);
                const auto flags = families[i].queueFlags;
                if (!present || !(flags & VK_QUEUE_GRAPHICS_BIT) || !(flags & VK_QUEUE_COMPUTE_BIT)) continue;
                const int score = properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ? 3 :
                                  properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU ? 2 : 1;
                if (score > best) { best = score; physical = candidate; queue_family = i; name = properties.deviceName;
                    timestamp_period = families[i].timestampValidBits ? double(properties.limits.timestampPeriod) : 0; }
                break;
            }
        }
        if (!physical) throw std::runtime_error("No suitable Vulkan device. " + rejected);
        vkGetPhysicalDeviceMemoryProperties(physical, &memory_properties);
    }
    void create_device() {
        const float priority = 1.0f;
        VkDeviceQueueCreateInfo queue_info{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};
        queue_info.queueFamilyIndex = queue_family; queue_info.queueCount = 1; queue_info.pQueuePriorities = &priority;
        VkPhysicalDeviceVulkan12Features f12{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES};
        f12.bufferDeviceAddress = VK_TRUE;
        VkPhysicalDeviceVulkan11Features f11{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES};
        f11.storageBuffer16BitAccess = VK_TRUE; f11.pNext = &f12;
        VkPhysicalDeviceFeatures2 features{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
        features.features.shaderInt64 = VK_TRUE; features.pNext = &f11;
        const char* extensions[] = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};
        VkDeviceCreateInfo info{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO};
        info.pNext = &features;
        info.queueCreateInfoCount = 1; info.pQueueCreateInfos = &queue_info;
        info.enabledExtensionCount = 1; info.ppEnabledExtensionNames = extensions;
        check(vkCreateDevice(physical, &info, nullptr, &device), "vkCreateDevice");
#define TURISMO_LOAD(name) name = reinterpret_cast<PFN_##name>(vkGetDeviceProcAddr(device, #name)); if (!name) throw std::runtime_error("Vulkan: missing " #name);
        TURISMO_VK_DEVICE_FUNCTIONS(TURISMO_LOAD)
#undef TURISMO_LOAD
        vkGetDeviceQueue(device, queue_family, 0, &queue);
    }
    std::uint32_t memory_type(std::uint32_t bits, Memory kind) const {
        auto find = [&](VkMemoryPropertyFlags wanted) -> int {
            for (std::uint32_t i = 0; i < memory_properties.memoryTypeCount; ++i)
                if ((bits & (1u << i)) && (memory_properties.memoryTypes[i].propertyFlags & wanted) == wanted) return int(i);
            return -1;
        };
        int type = -1;
        switch (kind) {
        case Memory::Device: type = find(VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT); break;
        case Memory::Upload: type = find(VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT); break;
        case Memory::Readback:
            type = find(VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT | VK_MEMORY_PROPERTY_HOST_CACHED_BIT);
            if (type < 0) type = find(VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
            break;
        }
        if (type < 0) throw std::runtime_error("Vulkan: no suitable memory type");
        return std::uint32_t(type);
    }
    Buffer create_buffer(VkDeviceSize size, Memory kind) {
        Buffer b;
        b.size = std::max<VkDeviceSize>(16, (size + 15) & ~VkDeviceSize(15));
        VkBufferCreateInfo info{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};
        info.size = b.size;
        info.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT |
                     VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
        check(vkCreateBuffer(device, &info, nullptr, &b.buffer), "vkCreateBuffer");
        VkMemoryRequirements requirements;
        vkGetBufferMemoryRequirements(device, b.buffer, &requirements);
        VkMemoryAllocateFlagsInfo flags{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO};
        flags.flags = VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT;
        VkMemoryAllocateInfo allocate{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO};
        allocate.pNext = &flags;
        allocate.allocationSize = requirements.size;
        allocate.memoryTypeIndex = memory_type(requirements.memoryTypeBits, kind);
        if (VkResult r = vkAllocateMemory(device, &allocate, nullptr, &b.memory); r != VK_SUCCESS) {
            vkDestroyBuffer(device, b.buffer, nullptr);
            check(r, "vkAllocateMemory");
        }
        check(vkBindBufferMemory(device, b.buffer, b.memory, 0), "vkBindBufferMemory");
        if (kind != Memory::Device) {
            void* mapped = nullptr;
            check(vkMapMemory(device, b.memory, 0, VK_WHOLE_SIZE, 0, &mapped), "vkMapMemory");
            b.mapped = static_cast<std::uint8_t*>(mapped);
        }
        VkBufferDeviceAddressInfo address{VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO};
        address.buffer = b.buffer;
        b.address = vkGetBufferDeviceAddress(device, &address);
        return b;
    }
    void free_buffer(Buffer& b) {
        if (b.buffer) vkDestroyBuffer(device, b.buffer, nullptr);
        if (b.memory) vkFreeMemory(device, b.memory, nullptr);
        b = {};
    }
    // The buffer may still be used by recorded or in-flight work.
    void retire(Buffer& b) { if (b.buffer) garbage.push_back({b, submitted + 1}); b = {}; }
    void collect() {
        while (!garbage.empty() && garbage.front().serial <= completed) { free_buffer(garbage.front().buffer); garbage.pop_front(); }
    }
    VkShaderModule module(const std::uint32_t* code, std::size_t bytes) {
        VkShaderModuleCreateInfo info{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
        info.codeSize = bytes; info.pCode = code;
        VkShaderModule m;
        check(vkCreateShaderModule(device, &info, nullptr, &m), "vkCreateShaderModule");
        return m;
    }
    void create_pipelines() {
        VkPushConstantRange compute_range{VK_SHADER_STAGE_COMPUTE_BIT, 0, std::uint32_t(std::max(sizeof(RasterPush), sizeof(BinPush)))};
        VkPipelineLayoutCreateInfo layout{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        layout.pushConstantRangeCount = 1; layout.pPushConstantRanges = &compute_range;
        check(vkCreatePipelineLayout(device, &layout, nullptr, &compute_layout), "vkCreatePipelineLayout");
        VkPushConstantRange present_range{VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(PresentPush)};
        layout.pPushConstantRanges = &present_range;
        check(vkCreatePipelineLayout(device, &layout, nullptr, &present_layout), "vkCreatePipelineLayout");
        auto compute = [&](const std::uint32_t* code, std::size_t bytes) {
            VkShaderModule m = module(code, bytes);
            VkComputePipelineCreateInfo info{VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};
            info.stage = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, nullptr, 0, VK_SHADER_STAGE_COMPUTE_BIT, m, "main", nullptr};
            info.layout = compute_layout;
            VkPipeline p;
            VkResult r = vkCreateComputePipelines(device, VK_NULL_HANDLE, 1, &info, nullptr, &p);
            vkDestroyShaderModule(device, m, nullptr);
            check(r, "vkCreateComputePipelines");
            return p;
        };
        raster = compute(spv_raster_comp, sizeof(spv_raster_comp));
        binning = compute(spv_bin_comp, sizeof(spv_bin_comp));
        // Subgroup-ballot binning where compute shaders support it (same output).
        VkPhysicalDeviceSubgroupProperties subgroup{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SUBGROUP_PROPERTIES};
        VkPhysicalDeviceProperties2 properties{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};
        properties.pNext = &subgroup;
        vkGetPhysicalDeviceProperties2(physical, &properties);
        const VkSubgroupFeatureFlags needed = VK_SUBGROUP_FEATURE_BASIC_BIT | VK_SUBGROUP_FEATURE_BALLOT_BIT;
        const char* ballot = SDL_getenv("TURISMO_VULKAN_BALLOT");
        if ((subgroup.supportedStages & VK_SHADER_STAGE_COMPUTE_BIT) && (subgroup.supportedOperations & needed) == needed && !(ballot && *ballot == '0'))
            binning_ballot = compute(spv_bin_ballot_comp, sizeof(spv_bin_ballot_comp));
    }
    void create_present_pipeline() {
        VkAttachmentDescription color{};
        color.format = swap_format; color.samples = VK_SAMPLE_COUNT_1_BIT;
        color.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR; color.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        color.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE; color.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        color.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED; color.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
        VkAttachmentReference reference{0, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
        VkSubpassDescription subpass{};
        subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
        subpass.colorAttachmentCount = 1; subpass.pColorAttachments = &reference;
        VkSubpassDependency dependency{};
        dependency.srcSubpass = VK_SUBPASS_EXTERNAL; dependency.dstSubpass = 0;
        dependency.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT; dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
        VkRenderPassCreateInfo pass{VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
        pass.attachmentCount = 1; pass.pAttachments = &color;
        pass.subpassCount = 1; pass.pSubpasses = &subpass;
        pass.dependencyCount = 1; pass.pDependencies = &dependency;
        check(vkCreateRenderPass(device, &pass, nullptr, &render_pass), "vkCreateRenderPass");

        VkShaderModule vertex = module(spv_present_vert, sizeof(spv_present_vert));
        VkShaderModule fragment = module(spv_present_frag, sizeof(spv_present_frag));
        VkPipelineShaderStageCreateInfo stages[2] = {
            {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, nullptr, 0, VK_SHADER_STAGE_VERTEX_BIT, vertex, "main", nullptr},
            {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, nullptr, 0, VK_SHADER_STAGE_FRAGMENT_BIT, fragment, "main", nullptr}};
        VkPipelineVertexInputStateCreateInfo input{VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
        VkPipelineInputAssemblyStateCreateInfo assembly{VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
        assembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
        VkPipelineViewportStateCreateInfo viewport{VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
        viewport.viewportCount = 1; viewport.scissorCount = 1;
        VkPipelineRasterizationStateCreateInfo rasterization{VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
        rasterization.polygonMode = VK_POLYGON_MODE_FILL; rasterization.cullMode = VK_CULL_MODE_NONE; rasterization.lineWidth = 1.0f;
        VkPipelineMultisampleStateCreateInfo multisample{VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
        multisample.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        VkPipelineColorBlendAttachmentState attachment{};
        attachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
        VkPipelineColorBlendStateCreateInfo blend{VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
        blend.attachmentCount = 1; blend.pAttachments = &attachment;
        VkDynamicState dynamic_states[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
        VkPipelineDynamicStateCreateInfo dynamic{VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
        dynamic.dynamicStateCount = 2; dynamic.pDynamicStates = dynamic_states;
        VkGraphicsPipelineCreateInfo info{VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
        info.stageCount = 2; info.pStages = stages;
        info.pVertexInputState = &input; info.pInputAssemblyState = &assembly; info.pViewportState = &viewport;
        info.pRasterizationState = &rasterization; info.pMultisampleState = &multisample; info.pColorBlendState = &blend;
        info.pDynamicState = &dynamic; info.layout = present_layout; info.renderPass = render_pass;
        VkResult r = vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &info, nullptr, &presenting);
        vkDestroyShaderModule(device, vertex, nullptr);
        vkDestroyShaderModule(device, fragment, nullptr);
        check(r, "vkCreateGraphicsPipelines");
    }
    void choose_format() {
        std::uint32_t count = 0;
        vkGetPhysicalDeviceSurfaceFormatsKHR(physical, surface, &count, nullptr);
        std::vector<VkSurfaceFormatKHR> formats(count);
        vkGetPhysicalDeviceSurfaceFormatsKHR(physical, surface, &count, formats.data());
        if (formats.empty()) throw std::runtime_error("Vulkan: surface has no formats");
        swap_format = formats.front().format;
        // UNORM: the 8-bit values are written as they are, like SDL did.
        for (const auto& f : formats) if (f.format == VK_FORMAT_B8G8R8A8_UNORM || f.format == VK_FORMAT_R8G8B8A8_UNORM) { swap_format = f.format; break; }
        if (swap_format == VK_FORMAT_UNDEFINED) swap_format = VK_FORMAT_B8G8R8A8_UNORM;
    }
    void destroy_swapchain_views() {
        for (auto f : framebuffers) vkDestroyFramebuffer(device, f, nullptr);
        for (auto v : views) vkDestroyImageView(device, v, nullptr);
        for (auto s : rendered) vkDestroySemaphore(device, s, nullptr);
        framebuffers.clear(); views.clear(); rendered.clear(); images.clear();
    }
    // Returns false while the window has no area (minimized).
    bool ensure_swapchain() {
        int width = 0, height = 0;
        SDL_GetWindowSizeInPixels(window, &width, &height);
        if (width <= 0 || height <= 0) return false;
        if (present_vsync != vsync_enabled()) swapchain_dirty = true;
        if (!swapchain_dirty && swapchain && extent.width == std::uint32_t(width) && extent.height == std::uint32_t(height)) return true;
        wait_idle();
        VkSurfaceCapabilitiesKHR caps;
        check(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physical, surface, &caps), "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");
        VkExtent2D size{std::uint32_t(width), std::uint32_t(height)};
        if (caps.currentExtent.width != 0xffffffffu) size = caps.currentExtent;
        size.width = std::clamp(size.width, caps.minImageExtent.width, caps.maxImageExtent.width);
        size.height = std::clamp(size.height, caps.minImageExtent.height, caps.maxImageExtent.height);
        if (size.width == 0 || size.height == 0) return false;
        std::uint32_t image_count = caps.minImageCount + 1;
        if (caps.maxImageCount && image_count > caps.maxImageCount) image_count = caps.maxImageCount;
        VkSwapchainCreateInfoKHR info{VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR};
        info.surface = surface; info.minImageCount = image_count; info.imageFormat = swap_format;
        info.imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR; info.imageExtent = size; info.imageArrayLayers = 1;
        info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT; info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
        info.preTransform = (caps.supportedTransforms & VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR) ? VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR : caps.currentTransform;
        info.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
        for (auto alpha : {VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR, VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR, VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR, VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR})
            if (caps.supportedCompositeAlpha & alpha) { info.compositeAlpha = alpha; break; }
        // FIFO (vsync) is always supported. Without vsync prefer mailbox (no
        // tearing, newest frame wins), then immediate.
        info.presentMode = VK_PRESENT_MODE_FIFO_KHR;
        present_vsync = vsync_enabled();
        if (!present_vsync) {
            std::uint32_t mode_count = 0;
            vkGetPhysicalDeviceSurfacePresentModesKHR(physical, surface, &mode_count, nullptr);
            std::vector<VkPresentModeKHR> modes(mode_count);
            vkGetPhysicalDeviceSurfacePresentModesKHR(physical, surface, &mode_count, modes.data());
            for (auto wanted : {VK_PRESENT_MODE_MAILBOX_KHR, VK_PRESENT_MODE_IMMEDIATE_KHR})
                if (std::find(modes.begin(), modes.end(), wanted) != modes.end()) { info.presentMode = wanted; break; }
        }
        info.clipped = VK_TRUE; info.oldSwapchain = swapchain;
        VkSwapchainKHR created;
        check(vkCreateSwapchainKHR(device, &info, nullptr, &created), "vkCreateSwapchainKHR");
        destroy_swapchain_views();
        if (swapchain) vkDestroySwapchainKHR(device, swapchain, nullptr);
        swapchain = created; extent = size;
        std::uint32_t count = 0;
        vkGetSwapchainImagesKHR(device, swapchain, &count, nullptr);
        images.resize(count);
        vkGetSwapchainImagesKHR(device, swapchain, &count, images.data());
        for (auto image : images) {
            VkImageViewCreateInfo view{VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO};
            view.image = image; view.viewType = VK_IMAGE_VIEW_TYPE_2D; view.format = swap_format;
            view.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
            VkImageView v;
            check(vkCreateImageView(device, &view, nullptr, &v), "vkCreateImageView");
            views.push_back(v);
            VkFramebufferCreateInfo fb{VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO};
            fb.renderPass = render_pass; fb.attachmentCount = 1; fb.pAttachments = &v;
            fb.width = size.width; fb.height = size.height; fb.layers = 1;
            VkFramebuffer f;
            check(vkCreateFramebuffer(device, &fb, nullptr, &f), "vkCreateFramebuffer");
            framebuffers.push_back(f);
            VkSemaphoreCreateInfo semaphore{VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
            VkSemaphore s;
            check(vkCreateSemaphore(device, &semaphore, nullptr, &s), "vkCreateSemaphore");
            rendered.push_back(s);
        }
        swapchain_dirty = false;
        return true;
    }
    void create_slots() {
        for (auto& slot : slots) {
            VkCommandPoolCreateInfo pool{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};
            pool.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT; pool.queueFamilyIndex = queue_family;
            check(vkCreateCommandPool(device, &pool, nullptr, &slot.pool), "vkCreateCommandPool");
            VkCommandBufferAllocateInfo allocate{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
            allocate.commandPool = slot.pool; allocate.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY; allocate.commandBufferCount = 1;
            check(vkAllocateCommandBuffers(device, &allocate, &slot.cmd), "vkAllocateCommandBuffers");
            VkFenceCreateInfo fence{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
            check(vkCreateFence(device, &fence, nullptr, &slot.fence), "vkCreateFence");
            VkSemaphoreCreateInfo semaphore{VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
            check(vkCreateSemaphore(device, &semaphore, nullptr, &slot.acquired), "vkCreateSemaphore");
            if (timestamp_period > 0) {
                VkQueryPoolCreateInfo query{VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO};
                query.queryType = VK_QUERY_TYPE_TIMESTAMP; query.queryCount = 3 + 3 * 20;
                if (vkCreateQueryPool(device, &query, nullptr, &slot.queries) != VK_SUCCESS) slot.queries = VK_NULL_HANDLE;
            }
        }
    }
    void wait_slot(Slot& slot) {
        if (!slot.serial) return;
        { ProfileScope scope(ProfileSection::FenceWait); check(vkWaitForFences(device, 1, &slot.fence, VK_TRUE, UINT64_MAX), "vkWaitForFences"); }
        check(vkResetFences(device, 1, &slot.fence), "vkResetFences");
        completed = std::max(completed, slot.serial);
        if (slot.timed) {
            std::uint64_t ticks[3 + 3 * 20]{};
            if (vkGetQueryPoolResults(device, slot.queries, 0, 3 + 3 * slot.draws, sizeof(std::uint64_t) * (3 + 3 * slot.draws), ticks, sizeof(std::uint64_t), VK_QUERY_RESULT_64_BIT | VK_QUERY_RESULT_WAIT_BIT) == VK_SUCCESS) {
                // Draw work only: the present pass waits for a swapchain image.
                const std::uint64_t end = slot.marked ? ticks[1] : ticks[2];
                auto& profile = frame_profile();
                profile.ns[unsigned(ProfileSection::GpuTime)] += std::uint64_t(double(end - ticks[0]) * timestamp_period);
                profile.calls[unsigned(ProfileSection::GpuTime)] += 1;
                for (unsigned i = 0; i < slot.draws; ++i) {
                    const auto* t = ticks + 3 + 3 * i;
                    profile.ns[unsigned(ProfileSection::GpuBin)] += std::uint64_t(double(t[1] - t[0]) * timestamp_period);
                    profile.ns[unsigned(ProfileSection::GpuRaster)] += std::uint64_t(double(t[2] - t[1]) * timestamp_period);
                    profile.calls[unsigned(ProfileSection::GpuBin)] += 1; profile.calls[unsigned(ProfileSection::GpuRaster)] += 1;
                }
            }
            slot.timed = slot.marked = false;
        }
        slot.serial = 0;
        collect();
    }
    void wait_idle() {
        if (slots[current].recording) submit_current(VK_NULL_HANDLE, VK_NULL_HANDLE);
        for (auto& slot : slots) wait_slot(slot);
    }
    VkCommandBuffer cmd() {
        Slot& slot = slots[current];
        if (!slot.recording) {
            wait_slot(slot);
            check(vkResetCommandPool(device, slot.pool, 0), "vkResetCommandPool");
            slot.chunk = 0; slot.used = 0;
            VkCommandBufferBeginInfo begin{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
            begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
            check(vkBeginCommandBuffer(slot.cmd, &begin), "vkBeginCommandBuffer");
            slot.recording = true;
            barrier();
            if (slot.queries && frame_profile().enabled.load(std::memory_order_relaxed)) {
                vkCmdResetQueryPool(slot.cmd, slot.queries, 0, 3 + 3 * 20); slot.draws = 0;
                vkCmdWriteTimestamp(slot.cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, slot.queries, 0);
                slot.timed = true;
            }
        }
        return slot.cmd;
    }
    // Everything before finishes (and is visible) before anything after.
    // The draws are few and large, so one full barrier per step is cheap.
    void barrier() {
        VkMemoryBarrier memory{VK_STRUCTURE_TYPE_MEMORY_BARRIER};
        memory.srcAccessMask = VK_ACCESS_MEMORY_WRITE_BIT;
        memory.dstAccessMask = VK_ACCESS_MEMORY_READ_BIT | VK_ACCESS_MEMORY_WRITE_BIT;
        vkCmdPipelineBarrier(slots[current].cmd, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT, 0, 1, &memory, 0, nullptr, 0, nullptr);
    }
    struct Allocation { const Buffer* buffer; VkDeviceSize offset; std::uint8_t* data; VkDeviceAddress address; };
    // Upload memory valid until this slot's submission completes.
    Allocation arena(VkDeviceSize size) {
        cmd();
        Slot& slot = slots[current];
        size = std::max<VkDeviceSize>(size, 4);
        for (;;) {
            if (slot.chunk < slot.arena.size()) {
                Buffer& b = slot.arena[slot.chunk];
                const VkDeviceSize offset = (slot.used + 255) & ~VkDeviceSize(255);
                if (offset + size <= b.size) {
                    slot.used = offset + size;
                    return {&b, offset, b.mapped + offset, b.address + offset};
                }
                if (slot.chunk + 1 < slot.arena.size()) { ++slot.chunk; slot.used = 0; continue; }
            }
            const VkDeviceSize previous = slot.arena.empty() ? 0 : slot.arena.back().size;
            slot.arena.push_back(create_buffer(std::max<VkDeviceSize>({VkDeviceSize(4) << 20, size, previous * 2}), Memory::Upload));
            slot.chunk = slot.arena.size() - 1; slot.used = 0;
        }
    }
    void submit_current(VkSemaphore wait, VkSemaphore signal) {
        Slot& slot = slots[current];
        if (!slot.recording) cmd();
        if (slot.timed) vkCmdWriteTimestamp(slot.cmd, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, slot.queries, 2);
        check(vkEndCommandBuffer(slot.cmd), "vkEndCommandBuffer");
        VkPipelineStageFlags stage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        VkSubmitInfo info{VK_STRUCTURE_TYPE_SUBMIT_INFO};
        info.commandBufferCount = 1; info.pCommandBuffers = &slot.cmd;
        if (wait) { info.waitSemaphoreCount = 1; info.pWaitSemaphores = &wait; info.pWaitDstStageMask = &stage; }
        if (signal) { info.signalSemaphoreCount = 1; info.pSignalSemaphores = &signal; }
        { ProfileScope scope(ProfileSection::QueueSubmit); check(vkQueueSubmit(queue, 1, &info, slot.fence), "vkQueueSubmit"); }
        slot.recording = false;
        slot.serial = ++submitted;
        current = (current + 1) % 2;
    }
    SurfaceRecord& record(Surface s) {
        auto it = surfaces.find(s);
        if (it == surfaces.end()) throw std::runtime_error("Vulkan: unknown surface");
        return it->second;
    }
    // Copy regions for a width x height rectangle at (x, y) that wraps at the
    // surface edges; source rows are tightly packed from source_offset.
    template <class Emit> static void wrapped_rows(int surface_width, int surface_height, int x, int y, int width, int height, Emit emit) {
        x = ((x % surface_width) + surface_width) % surface_width;
        y = ((y % surface_height) + surface_height) % surface_height;
        for (int row = 0; row < height; ++row) {
            const int ty = (y + row) % surface_height;
            const int first = std::min(width, surface_width - x);
            emit(row, 0, ty, x, first);
            if (first < width) emit(row, first, ty, 0, width - first);
        }
    }
    void destroy() {
        if (device) {
            wait_idle();
            for (auto& [id, s] : surfaces) free_buffer(s.buffer);
            surfaces.clear();
            for (auto& g : garbage) free_buffer(g.buffer);
            garbage.clear();
            free_buffer(bins); free_buffer(readback);
            for (auto& slot : slots) {
                for (auto& b : slot.arena) free_buffer(b);
                if (slot.pool) vkDestroyCommandPool(device, slot.pool, nullptr);
                if (slot.fence) vkDestroyFence(device, slot.fence, nullptr);
                if (slot.acquired) vkDestroySemaphore(device, slot.acquired, nullptr);
                if (slot.queries) vkDestroyQueryPool(device, slot.queries, nullptr);
            }
            destroy_swapchain_views();
            if (swapchain) vkDestroySwapchainKHR(device, swapchain, nullptr);
            for (auto p : {raster, binning, binning_ballot, presenting}) if (p) vkDestroyPipeline(device, p, nullptr);
            if (compute_layout) vkDestroyPipelineLayout(device, compute_layout, nullptr);
            if (present_layout) vkDestroyPipelineLayout(device, present_layout, nullptr);
            if (render_pass) vkDestroyRenderPass(device, render_pass, nullptr);
            vkDestroyDevice(device, nullptr);
        }
        if (surface) vkDestroySurfaceKHR(instance, surface, nullptr);
        if (instance && vkDestroyInstance) vkDestroyInstance(instance, nullptr);
    }
};

VulkanRenderer::VulkanRenderer(SDL_Window* window) : impl_(std::make_unique<Impl>()) {
    impl_->window = window;
    try {
        impl_->create_instance();
        impl_->pick_device();
        impl_->create_device();
        impl_->choose_format();
        impl_->create_pipelines();
        impl_->create_present_pipeline();
        impl_->create_slots();
        impl_->ensure_swapchain();
    } catch (...) {
        impl_->destroy();
        throw;
    }
}
VulkanRenderer::~VulkanRenderer() {
    try { impl_->destroy(); } catch (...) {}
}
const std::string& VulkanRenderer::device_name() const { return impl_->name; }

GpuBackend::Surface VulkanRenderer::create_surface(int width, int height) {
    if (width <= 0 || height <= 0) throw std::invalid_argument("Invalid GPU surface size");
    auto& d = *impl_;
    Impl::SurfaceRecord s{d.create_buffer(VkDeviceSize(width) * height * 2, Memory::Device), width, height};
    const Surface id = d.next_surface++;
    d.surfaces.emplace(id, s);
    VkCommandBuffer cmd = d.cmd();
    d.barrier();
    d.vkCmdFillBuffer(cmd, s.buffer.buffer, 0, s.buffer.size, 0);
    return id;
}
void VulkanRenderer::destroy_surface(Surface surface) {
    auto& d = *impl_;
    auto it = d.surfaces.find(surface);
    if (it == d.surfaces.end()) return;
    d.retire(it->second.buffer);
    d.surfaces.erase(it);
}
bool VulkanRenderer::has_surface(Surface surface) const { return impl_->surfaces.count(surface) != 0; }
std::pair<int,int> VulkanRenderer::surface_size(Surface surface) const {
    auto& s = impl_->record(surface);
    return {s.width, s.height};
}
void VulkanRenderer::copy_surface(Surface source, Surface destination) {
    auto& d = *impl_;
    auto& src = d.record(source); auto& dst = d.record(destination);
    VkCommandBuffer cmd = d.cmd();
    d.barrier();
    VkBufferCopy region{0, 0, std::min(src.buffer.size, dst.buffer.size)};
    d.vkCmdCopyBuffer(cmd, src.buffer.buffer, dst.buffer.buffer, 1, &region);
}
void VulkanRenderer::copy_rect(Surface source, int sx, int sy, Surface destination, int dx, int dy, int width, int height) {
    if (width <= 0 || height <= 0) return;
    auto& d = *impl_;
    if (source == destination) throw std::invalid_argument("copy_rect within one surface");
    auto& src = d.record(source); auto& dst = d.record(destination);
    std::vector<VkBufferCopy> regions;
    // Source and destination wrap independently; copy pixel runs that are
    // contiguous in both.
    for (int row = 0; row < height; ++row) {
        int col = 0;
        while (col < width) {
            const int x0 = (((sx + col) % src.width) + src.width) % src.width, y0 = (((sy + row) % src.height) + src.height) % src.height;
            const int x1 = (((dx + col) % dst.width) + dst.width) % dst.width, y1 = (((dy + row) % dst.height) + dst.height) % dst.height;
            const int run = std::min({width - col, src.width - x0, dst.width - x1});
            regions.push_back({VkDeviceSize(y0 * src.width + x0) * 2, VkDeviceSize(y1 * dst.width + x1) * 2, VkDeviceSize(run) * 2});
            col += run;
        }
    }
    VkCommandBuffer cmd = d.cmd();
    d.barrier();
    d.vkCmdCopyBuffer(cmd, src.buffer.buffer, dst.buffer.buffer, std::uint32_t(regions.size()), regions.data());
}
void VulkanRenderer::write(Surface surface, int x, int y, int width, int height, const std::uint16_t* pixels) {
    if (width <= 0 || height <= 0) return;
    auto& d = *impl_;
    auto& s = d.record(surface);
    if (width > s.width || height > s.height) throw std::invalid_argument("GPU write larger than its surface");
    auto staging = d.arena(VkDeviceSize(width) * height * 2);
    std::memcpy(staging.data, pixels, std::size_t(width) * height * 2);
    std::vector<VkBufferCopy> regions;
    if (x == 0 && y == 0 && width == s.width && height <= s.height) regions.push_back({staging.offset, 0, VkDeviceSize(width) * height * 2});
    else Impl::wrapped_rows(s.width, s.height, x, y, width, height, [&](int row, int col, int ty, int tx, int count) {
        regions.push_back({staging.offset + (VkDeviceSize(row) * width + col) * 2, (VkDeviceSize(ty) * s.width + tx) * 2, VkDeviceSize(count) * 2});
    });
    VkCommandBuffer cmd = d.cmd();
    d.barrier();
    d.vkCmdCopyBuffer(cmd, staging.buffer->buffer, s.buffer.buffer, std::uint32_t(regions.size()), regions.data());
}
void VulkanRenderer::draw(Surface destination, Surface vram, std::span<const GpuCommand> commands, GpuRect region) {
    if (commands.empty()) return;
    ProfileScope profile_scope(ProfileSection::BackendDraw);
    auto& d = *impl_;
    auto& dst = d.record(destination); auto& tex = d.record(vram);
    region.x0 = std::max(region.x0, 0); region.y0 = std::max(region.y0, 0);
    region.x1 = std::min(region.x1, dst.width - 1); region.y1 = std::min(region.y1, dst.height - 1);
    if (region.empty()) return;
    const int width = region.x1 - region.x0 + 1, height = region.y1 - region.y0 + 1;
    const int bins_x = (width + 31) / 32, bins_y = (height + 31) / 32;
    // Per-tile list sizes: a 2D difference grid of command bounds, summed.
    auto& grid = d.grid;
    grid.assign(std::size_t(bins_x + 1) * (bins_y + 1), 0);
    for (const auto& c : commands) {
        const int x0 = std::max(c.x0(), region.x0), y0 = std::max(c.y0(), region.y0);
        const int x1 = std::min(c.x1(), region.x1), y1 = std::min(c.y1(), region.y1);
        if (x0 > x1 || y0 > y1) continue;
        const int bx0 = (x0 - region.x0) >> 5, by0 = (y0 - region.y0) >> 5, bx1 = ((x1 - region.x0) >> 5) + 1, by1 = ((y1 - region.y0) >> 5) + 1;
        grid[std::size_t(by0) * (bins_x + 1) + bx0] += 1;
        grid[std::size_t(by0) * (bins_x + 1) + bx1] -= 1;
        grid[std::size_t(by1) * (bins_x + 1) + bx0] -= 1;
        grid[std::size_t(by1) * (bins_x + 1) + bx1] += 1;
    }
    for (int y = 0; y <= bins_y; ++y) for (int x = 0; x <= bins_x; ++x) {
        auto& v = grid[std::size_t(y) * (bins_x + 1) + x];
        if (x) v += grid[std::size_t(y) * (bins_x + 1) + x - 1];
        if (y) v += grid[std::size_t(y - 1) * (bins_x + 1) + x];
        if (x && y) v -= grid[std::size_t(y - 1) * (bins_x + 1) + x - 1];
    }
    const std::size_t bin_count = std::size_t(bins_x) * bins_y;
    auto offsets = d.arena((bin_count + 1) * 4);
    auto* out = reinterpret_cast<std::uint32_t*>(offsets.data);
    std::uint64_t total = 0;
    for (int y = 0; y < bins_y; ++y) for (int x = 0; x < bins_x; ++x) {
        out[std::size_t(y) * bins_x + x] = std::uint32_t(total);
        total += grid[std::size_t(y) * (bins_x + 1) + x];
    }
    out[bin_count] = std::uint32_t(total);
    if (total == 0) return;
    if (total > 0x3fffffffull) throw std::runtime_error("Vulkan: draw batch too large");
    if (d.bins.size < total * 4) { d.retire(d.bins); d.bins = d.create_buffer(std::max<VkDeviceSize>(total * 4 * 2, 1 << 20), Memory::Device); }
    // Bounds of every command packed together (16 bytes each): the binning
    // and the raster tile loop only test these, so they read far less memory.
    auto bounds = d.arena(commands.size() * 16);
    {
        auto* b = reinterpret_cast<std::int32_t*>(bounds.data);
        for (const auto& c : commands) { b[0] = c.x0(); b[1] = c.y0(); b[2] = c.x1(); b[3] = c.y1(); b += 4; }
    }
    auto list = d.arena(commands.size_bytes());
    std::memcpy(list.data, commands.data(), commands.size_bytes());
    VkCommandBuffer cmd = d.cmd();
    d.barrier();
    auto& timing = d.slots[d.current];
    const bool timed = timing.timed && timing.draws < 20;
    if (timed) d.vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, timing.queries, 3 + 3 * timing.draws);
    BinPush bin{bounds.address, d.bins.address, offsets.address, std::uint32_t(commands.size()), region.x0, region.y0, width, height, bins_x, 0, 0};
    d.vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, d.binning_ballot ? d.binning_ballot : d.binning);
    d.vkCmdPushConstants(cmd, d.compute_layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(bin), &bin);
    d.vkCmdDispatch(cmd, std::uint32_t(bins_x), std::uint32_t(bins_y), 1);
    if (timed) d.vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, timing.queries, 4 + 3 * timing.draws);
    d.barrier();
    RasterPush push{list.address, d.bins.address, offsets.address, dst.buffer.address, tex.buffer.address, bounds.address,
                    dst.width, dst.height, region.x0, region.y0, width, height, bins_x, 0};
    d.vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, d.raster);
    d.vkCmdPushConstants(cmd, d.compute_layout, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(push), &push);
    d.vkCmdDispatch(cmd, std::uint32_t((width + 15) / 16), std::uint32_t((height + 15) / 16), 1);
    if (timed) d.vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, timing.queries, 5 + 3 * timing.draws++);
}
void VulkanRenderer::read(Surface surface, int x, int y, int width, int height, std::uint16_t* pixels) {
    if (width <= 0 || height <= 0) return;
    auto& d = *impl_;
    auto& s = d.record(surface);
    if (width > s.width || height > s.height) throw std::invalid_argument("GPU read larger than its surface");
    const VkDeviceSize bytes = VkDeviceSize(width) * height * 2;
    if (d.readback.size < bytes) { d.wait_idle(); d.free_buffer(d.readback); d.readback = d.create_buffer(bytes, Memory::Readback); }
    std::vector<VkBufferCopy> regions;
    Impl::wrapped_rows(s.width, s.height, x, y, width, height, [&](int row, int col, int ty, int tx, int count) {
        regions.push_back({(VkDeviceSize(ty) * s.width + tx) * 2, (VkDeviceSize(row) * width + col) * 2, VkDeviceSize(count) * 2});
    });
    VkCommandBuffer cmd = d.cmd();
    d.barrier();
    d.vkCmdCopyBuffer(cmd, s.buffer.buffer, d.readback.buffer, std::uint32_t(regions.size()), regions.data());
    d.barrier();
    d.wait_idle();
    std::memcpy(pixels, d.readback.mapped, std::size_t(bytes));
}
void VulkanRenderer::submit() {
    auto& d = *impl_;
    if (d.slots[d.current].recording) d.submit_current(VK_NULL_HANDLE, VK_NULL_HANDLE);
}
void VulkanRenderer::present(const PresentSource& source, float x, float y, float width, float height) {
    auto& d = *impl_;
    if (!d.ensure_swapchain()) { submit(); return; }
    PresentPush push{};
    push.src_x = source.x; push.src_y = source.y; push.src_w = source.width; push.src_h = source.height;
    push.dst_x = x; push.dst_y = y; push.dst_w = width; push.dst_h = height;
    if (source.image) {
        const auto& image = *source.image;
        auto staging = d.arena(VkDeviceSize(image.pixels.size()) * 4);
        std::memcpy(staging.data, image.pixels.data(), image.pixels.size() * 4);
        push.source = staging.address; push.format = 0; push.stride = image.width;
    } else {
        auto& s = d.record(source.surface);
        push.source = s.buffer.address; push.stride = s.width;
        push.format = source.format == PresentSource::Format::Rgb24 ? 2 : 1;
    }
    if (push.src_w <= 0 || push.src_h <= 0) { submit(); return; }
    VkCommandBuffer cmd = d.cmd();
    auto& slot = d.slots[d.current];
    std::uint32_t index = 0;
    VkResult acquired;
    { ProfileScope scope(ProfileSection::Acquire); acquired = d.vkAcquireNextImageKHR(d.device, d.swapchain, UINT64_MAX, slot.acquired, VK_NULL_HANDLE, &index); }
    if (acquired == VK_ERROR_OUT_OF_DATE_KHR) {
        d.swapchain_dirty = true;
        if (!d.ensure_swapchain()) { submit(); return; }
        cmd = d.cmd();
        acquired = d.vkAcquireNextImageKHR(d.device, d.swapchain, UINT64_MAX, d.slots[d.current].acquired, VK_NULL_HANDLE, &index);
    }
    if (acquired != VK_SUCCESS && acquired != VK_SUBOPTIMAL_KHR) { d.swapchain_dirty = true; submit(); return; }
    if (auto& timed = d.slots[d.current]; timed.timed) { d.vkCmdWriteTimestamp(cmd, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, timed.queries, 1); timed.marked = true; }
    d.barrier();
    VkClearValue clear{};
    clear.color.float32[3] = 1.0f;
    VkRenderPassBeginInfo pass{VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO};
    pass.renderPass = d.render_pass; pass.framebuffer = d.framebuffers[index];
    pass.renderArea = {{0, 0}, d.extent}; pass.clearValueCount = 1; pass.pClearValues = &clear;
    d.vkCmdBeginRenderPass(cmd, &pass, VK_SUBPASS_CONTENTS_INLINE);
    VkViewport viewport{0, 0, float(d.extent.width), float(d.extent.height), 0, 1};
    VkRect2D scissor{{0, 0}, d.extent};
    d.vkCmdSetViewport(cmd, 0, 1, &viewport);
    d.vkCmdSetScissor(cmd, 0, 1, &scissor);
    d.vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, d.presenting);
    d.vkCmdPushConstants(cmd, d.present_layout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(push), &push);
    d.vkCmdDraw(cmd, 3, 1, 0, 0);
    d.vkCmdEndRenderPass(cmd);
    VkSemaphore wait = d.slots[d.current].acquired, done = d.rendered[index];
    d.submit_current(wait, done);
    VkPresentInfoKHR info{VK_STRUCTURE_TYPE_PRESENT_INFO_KHR};
    info.waitSemaphoreCount = 1; info.pWaitSemaphores = &done;
    info.swapchainCount = 1; info.pSwapchains = &d.swapchain; info.pImageIndices = &index;
    VkResult presented;
    { ProfileScope scope(ProfileSection::QueuePresent); presented = d.vkQueuePresentKHR(d.queue, &info); }
    if (presented == VK_ERROR_OUT_OF_DATE_KHR || presented == VK_SUBOPTIMAL_KHR) d.swapchain_dirty = true;
    else check(presented, "vkQueuePresentKHR");
}
}
