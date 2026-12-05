#include "rear_mirror.hpp"
namespace turismo {
void draw_rear_mirror(PrimitiveRenderer& output,const SkyAssets& sky,const RaceCourseAssets& course,const CourseView& active,
    const std::function<void(ModelDrawQueue&,const CourseView&)>& cars){
    const auto mirror=rear_mirror_view(active);const auto& view=mirror.camera;
    ModelView sky_view;sky_view.rotation=view.rotation;sky_view.focal=view.focal;
    sky_view.center_x=view.center_x;sky_view.center_y=view.center_y;sky_view.flip_cull=true;
    sky_view.clip_planes=course_clip_planes(view);
    if(output.has_output_target()){
        // PC output target: draw the mirror straight into the high-resolution
        // frame, centred like the rest of the 4:3 layout. The black frame is
        // the original two outlines; the view is offset to the mirror's corner
        // and clipped to its interior, matching the copied 15-bit pixels.
        const auto anchor=output.anchor();const auto vertical=output.vertical_anchor();
        output.set_anchor(ScreenAnchor::Center);output.set_vertical_anchor(VerticalAnchor::Top);
        const std::uint32_t frame[]={0xe3000000u,0xe4000000u|1023u|(1023u<<10),0xe5000000u,
            0x60000000u,unsigned(mirror.x)|(unsigned(mirror.y)<<16),unsigned(mirror.width)|(unsigned(mirror.height)<<16),
            0xe3000000u|unsigned(mirror.x+2)|(unsigned(mirror.y+2)<<10),
            0xe4000000u|unsigned(mirror.x+mirror.width-3)|(unsigned(mirror.y+mirror.height-3)<<10),
            0xe5000000u|unsigned(mirror.x)|(unsigned(mirror.y)<<11)};
        output.submit(frame);
        draw_sky_backdrop(output,sky,sky_view,mirror.width,mirror.height);
        ModelDrawQueue queue;append_road(queue,course,view);if(cars)cars(queue,view);queue.draw(output);
        const std::uint32_t restore[]={0xe3000000u,0xe4000000u|unsigned(output.logical_width()-1)|(unsigned(output.logical_height()-1)<<10),0xe5000000u};
        output.submit(restore);output.set_anchor(anchor);output.set_vertical_anchor(vertical);
        return;
    }
    // Keep the main viewport and texture uploads intact while using a local
    // 110x32 draw area. Final transfer preserves original 15-bit pixels.
    PrimitiveRenderer renderer=output;
    const std::uint32_t area[]={0xe3000000u,0xe4000000u|109u|(31u<<10),0xe5000000u};renderer.submit(area);
    // Original rear_view_mirror_draw emits the horizon backdrop only.
    // The full sky mesh belongs exclusively to the main viewport pass.
    draw_sky_backdrop(renderer,sky,sky_view,mirror.width,mirror.height);
    ModelDrawQueue queue;append_road(queue,course,view);if(cars)cars(queue,view);queue.draw(renderer);
    // Original two black outlines: (0,0)-(109,31), (1,1)-(108,30), around
    // the interior copied from the local draw area (on the graphics card
    // when the renderers run there).
    const std::array<std::uint16_t,RearMirrorView::width*RearMirrorView::height> black{};
    output.upload(mirror.x,mirror.y,mirror.width,mirror.height,black);
    output.copy_vram(renderer,2,2,mirror.width-4,mirror.height-4,mirror.x+2,mirror.y+2);
}
}
