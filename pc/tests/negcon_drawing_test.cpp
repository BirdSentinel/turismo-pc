#include "negcon_drawing.hpp"
#include "options_preview.hpp"
#include <iostream>
#include <set>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* why){if(!value)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data and captures");Platform platform;PrimitiveRenderer renderer;
    ArcadeMenuAssets assets(renderer,argv[1]);MenuRenderer painter(renderer,read_file(std::filesystem::path(argv[1])/"GAMEFONT.DAT"));
    OptionsPreview car(renderer,argv[1]);unsigned car_triangles=0;
    {
        // The ARCADE2 preview's near mesh has shift 18. Original normalization
        // therefore retains its matrix, but quantizes world translation by
        // six bits before applying the camera rotation.
        auto view=car.view({139,92,0,0});
        check(view.body_projection && view.near_z==226 && view.ordering_depth_scale==0.25 && view.ordering_bucket_size==32,
            "Options preview bypasses original normalized projection");
        check(view.rotation==identity_rotation && view.translation==LongVector{0,-1332,12800},"Options original neutral transform");
        check(view.center_x==139 && view.center_y==92 && view.focal==450 && view.texture_page==21 && view.clut==0x4018,
            "Options preview projection/material parameters");
        auto pitched=car.view({139,92,1024,0});
        check(pitched.rotation==FixedMatrix{4096,0,0,0,0,-4096,0,4096,0} && pitched.translation==LongVector{0,-1331,11776},
            "Options must quantize relative coordinates before camera rotation");
        auto yawed=car.view({139,92,0,1024});
        check(yawed.rotation==FixedMatrix{0,0,4096,0,4096,0,-4096,0,0} && yawed.translation==view.translation,
            "Options body yaw altered the camera offset");
    }
    ControllerProfiles profiles;NegconCalibration calibration(profiles,0);check(calibration.begin(),"Calibration begin");
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    NegconCalibrationInput input;unsigned preview_calls=0;NegconPreviewPose pose{};
    auto draw=[&](int brightness=255){
        const std::uint32_t clear[]={0x60000000,0,320u|(240u<<16)};renderer.submit(clear);
        Bytes before(46048);profiles.commit(before);
        draw_negcon_calibration(painter,assets,profiles,0,calibration,input,[&](const NegconPreviewPose& value){pose=value;++preview_calls;car_triangles+=car.draw(value).triangles;},brightness);
        Bytes after(46048);profiles.commit(after);check(before==after,"Drawing mutated calibration");return renderer.read_display(0,0,320,240);
    };
    input.axes[0]=40;auto left=draw();input.axes[0]=210;auto right=draw();
    check(left.pixels!=right.pixels && !preview_calls,"Capture gauge did not track twist, or drew car too early");
    input.axes[0]=40;input.pressed=R1;calibration.update(input);input.pressed=0;
    auto opposite=draw();check(opposite.pixels!=left.pixels && !preview_calls,"Second endpoint prompt/reference missing");
    input.axes={210,120,100,0};input.pressed=R1;calibration.update(input);input.pressed=0;
    auto gauges=draw();check(preview_calls==1 && pose.x==160 && pose.y==82 && pose.camera_pitch==0xe00 && pose.body_yaw==1024 && car_triangles>0,"Original preview steering pose/car rendering");
    std::filesystem::create_directories(argv[2]);platform.present(gauges);platform.save_frame(std::filesystem::path(argv[2])/"negcon-gauges.bmp");
    platform.present(opposite);platform.save_frame(std::filesystem::path(argv[2])/"negcon-capture.bmp");
    input.axes[0]=40;auto car_left=draw();check(pose.body_yaw==-1024,"Opposite preview steering pose");
    input.axes[0]=128;auto car_center=draw();check(pose.body_yaw==0,"Centered preview steering pose");
    check(car_left.pixels!=car_center.pixels && gauges.pixels!=car_center.pixels,"Car preview did not rotate");
    std::set<std::vector<std::uint32_t>> rows;rows.insert(draw().pixels);
    for(unsigned row=1;row<8;++row){input.pressed=Down;calibration.update(input);input.pressed=0;check(calibration.row()==int(row),"Calibration row selection");rows.insert(draw().pixels);}
    check(rows.size()==8,"Calibration selection/help labels do not change per row");
    auto visible=draw();check(draw(0).pixels!=visible.pixels,"Calibration brightness ignored");
    input.connected=false;auto disabled=draw();check(disabled.pixels!=visible.pixels,"Disconnected gauge remains active");
    bool rejected=false;try{draw_negcon_calibration(painter,assets,profiles,2,calibration,input,[](auto&){});}catch(const std::invalid_argument&){rejected=true;}check(rejected,"Invalid drawing player accepted");
    std::cout<<"PASS: original capture prompts/cursor, all eight gauge rows/help, calibration values, brightness, disconnected controls and car-preview poses; drawing preserves profiles\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
