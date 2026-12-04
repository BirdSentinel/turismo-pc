#include "rear_mirror.hpp"
namespace turismo {
void draw_rear_mirror(PrimitiveRenderer& output,const SkyAssets& sky,const RaceCourseAssets& course,const CourseView& active,
    const std::function<void(ModelDrawQueue&,const CourseView&)>& cars){
    const auto mirror=rear_mirror_view(active);const auto& view=mirror.camera;
    // Keep the main viewport and texture uploads intact while using a local
    // 110x32 draw area. Final transfer preserves original 15-bit pixels.
    PrimitiveRenderer renderer=output;
    const std::uint32_t area[]={0xe3000000u,0xe4000000u|109u|(31u<<10),0xe5000000u};renderer.submit(area);
    ModelView sky_view;sky_view.rotation=view.rotation;sky_view.focal=view.focal;
    sky_view.center_x=view.center_x;sky_view.center_y=view.center_y;sky_view.flip_cull=true;
    sky_view.clip_planes=course_clip_planes(view);
    // Original rear_view_mirror_draw emits the horizon backdrop only.
    // The full sky mesh belongs exclusively to the main viewport pass.
    draw_sky_backdrop(renderer,sky,sky_view,mirror.width,mirror.height);
    ModelDrawQueue queue;append_road(queue,course,view);if(cars)cars(queue,view);queue.draw(renderer);
    std::array<std::uint16_t,RearMirrorView::width*RearMirrorView::height> pixels{};
    for(int y=2;y<mirror.height-2;++y)for(int x=2;x<mirror.width-2;++x)pixels[y*mirror.width+x]=renderer.pixel(x,y);
    // Original two black outlines: (0,0)-(109,31), (1,1)-(108,30).
    output.upload(mirror.x,mirror.y,mirror.width,mirror.height,pixels);
}
}
