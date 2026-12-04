#include "champion_model.hpp"
#include "platform.hpp"
#include "menu_model.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(int argc,char** argv){try{
    check(argc==3,"Need data/captures");Platform platform;PrimitiveRenderer renderer;ChampionModel model(argv[1]);
    auto neutral=menu_model_view(identity_rotation,{0,0,0},90000,18,160,106,540,8,36);
    check(neutral.body_projection && neutral.rotation==identity_rotation && neutral.translation==LongVector{0,-2226,12288} &&
        neutral.near_z==271 && neutral.ordering_depth_scale==0.25,"Original trophy normalized camera/near plane");
    auto turned=menu_model_view(rotation_yxz(0,1024,0),{0,0,0},90000,18,160,106,540,8,36);
    // Positive pitch is clockwise: the 90000-unit Y offset rotates to -Z.
    check(turned.translation==LongVector{0,-820,13694},"Trophy rotated origin must precede position reduction");
    std::filesystem::create_directories(argv[2]);model.upload(renderer);
    check(!model.model().lods.empty() && !model.model().lods[0].primitives.empty(),"Empty championship trophy");
    unsigned environment_faces=0;for(const auto& face:model.model().lods[0].primitives)environment_faces+=(face.words[0]&0x10000000u)!=0;
    auto pose=champion_initial_pose();check(pose.rotation[0]==0x4c0 && pose.rotation[1]==0x6a0 && pose.rotation[2]==128 && pose.position[2]==-864000 && pose.remaining==120,"Original trophy initial pose");
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});unsigned triangles=0;
    for(unsigned frame=1;frame<=240;++frame){update_champion_pose(pose);
        if(frame==120)check(pose.remaining==0 && pose.position[1]==0 && pose.position[2]==0 && pose.rotation[0]==0 && pose.rotation[1]==0,"Original trophy entrance end pose");
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);auto stats=model.draw(renderer,pose);triangles+=stats.triangles;
        if(frame==120)check(stats.primitives==model.model().lods[0].primitives.size()+environment_faces,"Trophy environment packets missing");
        if(frame==30 || frame==90 || frame==120 || frame==240){auto image=renderer.read_display(0,0,320,240);platform.present(image);
            platform.save_frame(std::filesystem::path(argv[2])/("trophy-"+std::to_string(frame)+".bmp"));if(frame>=120)check(stats.triangles>0,"Trophy not visible after entrance");}
    }
    check(pose.rotation[1]==1440 && pose.position[2]==0,"Original trophy idle rotation");
    std::cout<<"PASS: original championship trophy assets, "<<environment_faces<<" environment surfaces, 120-frame entrance/idle rotation and "<<triangles<<" rendered triangles\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
