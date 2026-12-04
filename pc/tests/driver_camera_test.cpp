#include "driver_camera.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
int main(){try{
    CourseView base;auto mirror=rear_mirror_view(base);
    check(mirror.camera.position==LongVector{0,0x3333,0x8000},"Original mirror offset");
    check(mirror.camera.focal==55 && mirror.camera.center_x==55 && mirror.camera.center_y==16 &&
        mirror.width==110 && mirror.height==32 && mirror.x==105 && mirror.y==14 && mirror.flip_cull,"Original mirror viewport/winding");
    check(!mirror.camera.scene_objects && !mirror.camera.light_flares,"Mirror enabled an absent scene pass");
    // Rear objects stay on the same lateral side in a mirror, whereas turning
    // the camera through 180 degrees would reverse the horizontal direction.
    const auto behind=rotate_long(mirror.camera.rotation,{10000,0,-100000});
    const auto ahead=rotate_long(mirror.camera.rotation,{10000,0,100000});
    check(behind[0]>0 && behind[2]>0 && ahead[2]<0,"Mirror reflection direction");
    for(int yaw=0;yaw<4096;yaw+=64){
        base.rotation=matrix_transpose(rotation_yxz(yaw,96,-48));base.position={123456,-65432,98765};
        const auto a=rear_mirror_view(base);auto moved=base;const LongVector shift{700,-800,900};
        for(unsigned i=0;i<3;++i)moved.position[i]+=shift[i];
        const auto b=rear_mirror_view(moved);
        check(a.camera.rotation==b.camera.rotation,"Mirror orientation depends on translation");
        for(unsigned i=0;i<3;++i)check(b.camera.position[i]-a.camera.position[i]==shift[i],"Mirror lost active-camera translation");
    }
    CarOrbitCamera orbit,translated;LongVector translation{100000,-200000,300000};CourseView first;
    for(unsigned frame=1;frame<=4353;++frame){
        orbit.update({});translated.update(translation);
        auto a=orbit.view(),b=translated.view();
        for(unsigned i=0;i<3;++i)check(b.position[i]-a.position[i]==translation[i],"Orbit lost followed-car position");
        check(a.rotation==b.rotation && a.focal==214 && a.center_y==104,"Orbit projection/orientation");
        if(frame==1)first=a;
        if((frame-1)%256==0)check(a.position==first.position && a.rotation==first.rotation,"Orbit period or 16-bit yaw wrap");
        if(frame==64)check(a.position[0]<-350000 && a.position[2]==0,"Orbit quarter-turn direction/radius");
        if(frame==256)check(a.position[0]==0 && a.position[2]<-350000,"Orbit full-turn position");
    }
    for(unsigned preset=0;preset<3;++preset){DriverCamera a(preset),b(preset);
        for(int frame=269;frame>=0;--frame){a.update({100,200,300},{32,400,-16},20,frame,frame/30,30,false,false);
            b.update({100,200,300},{32,400,-16},20,frame*2,frame/30,60,false,false);
            check(a.view().position==b.view().position && a.view().rotation==b.view().rotation,"Camera differs at equivalent 30/60 Hz time");}
        check(!a.introduction() && a.selected()==preset,"Intro changed selected preset");
        check(a.view().focal==214 && a.view().center_y==104,"Original US camera projection");
    }
    for(unsigned focal:{154u,214u,244u}){DriverCamera configured(1,focal);
        configured.update({},{},0,59,1,30,false,false);check(configured.view().focal==214,"View option altered original intro projection");
        configured.update({},{},0,58,1,30,false,false);check(configured.view().focal==focal,"Configured driving view volume ignored");}
    DriverCamera camera;camera.update({},{},0,0,0,30,false,false);camera.update({},{},0,0,0,30,false,false);
    check(camera.in_car() && camera.view().position==LongVector{0,0xcccc,0},"Bumper camera position");
    check(camera.forward_bumper(),"Forward bumper must enable mirror");
    camera.update({},{},0,0,0,30,false,true);
    check(camera.selected()==1 && !camera.in_car() && camera.view().position==LongVector{0,0x19999,-0x4cccc},"Near chase position");
    check(!camera.forward_bumper(),"Chase must not enable mirror");
    camera.update({},{},0,0,0,30,false,true);
    check(camera.selected()==2 && camera.view().position==LongVector{0,0x1cccc,-0x6cccc},"Far chase position");
    camera.update({},{},0,0,0,30,true,false);
    // Original negative quarter-wave peak is -4095 rather than -4096.
    check(camera.view().position==LongVector{0,0x1cccc,445535} && camera.view().rotation==rotation_yxz(2048,0,0),"Rear chase offset/direction");
    camera.update({},{},0,0,0,30,false,true);check(camera.selected()==0 && camera.in_car(),"Camera cycle wrap");
    ShortVector angles{128,256,-32};camera.update({100,200,300},angles,1000,0,0,30,false,false);
    check(camera.view().rotation==matrix_transpose(rotation_yxz(256,128,-32)),"Bumper body pitch/roll or heading delta");
    camera.update({100,200,300},angles,1000,0,0,30,true,false);
    check(camera.view().rotation==matrix_transpose(rotation_yxz(2304,-128,32)),"Bumper rear body orientation");
    check(camera.in_car() && !camera.forward_bumper(),"Rear bumper must not enable mirror");
    camera.update({100,200,300},angles,1000,0,0,30,false,true);
    check(camera.view().rotation==matrix_transpose(rotation_yxz(1256,0,0)),"Chase heading delta / body isolation");
    DriverCamera intro(1);intro.update({},{},0,59,1,30,false,true);
    check(!intro.introduction() && intro.selected()==1 && intro.view().position==LongVector{0,104857,-314572},"Final intro frame or input suppression");
    intro.update({},{},0,58,1,30,false,true);check(intro.selected()==2,"First driver frame ignores input");
    std::cout<<"PASS: US countdown camera at 30/60 Hz, three driving views, projection, rear look, body/heading orientation and transition\n";
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
