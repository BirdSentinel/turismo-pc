#include "menu_stack.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace turismo;
namespace {
MenuStack* stack;
GTScreenDescriptor* destination;
int action=0,updates=0,inits=0,resumes=0;
void check(bool value,const char* message) {if(!value) throw std::runtime_error(message);}
int update() {
    ++updates;
    if(!stack->context.active[0]) return 0;
    int result=action; action=0;
    if(result==3) check(stack->push(*destination)==0,"Push failed");
    return result;
}
int init() {++inits;return 0;}
int resume() {++resumes;return 0;}
struct Draw {GTScreenDescriptor* screen;int x,y;bool leaving;};
std::vector<Draw> draw() {
    std::vector<Draw> result;
    stack->draw([&](auto& screen,int x,int y,bool leaving){result.push_back({&screen,x,y,leaving});});
    return result;
}
}
int main() {
    try {
        MenuStack instance; stack=&instance;
        GTScreenDescriptor root{0,nullptr,update,nullptr,init,resume,0};
        GTScreenDescriptor child=root,grandchild=root;
        instance.start(root); check(inits==1,"Root init missing");
        auto poll=[](MenuContext& c){c.pad[0].trig=0;return 1;};
        destination=&child;action=3;instance.update(poll);
        check(instance.context.depth==1 && instance.context.leaving==&root && inits==2,"Push/init ordering");
        auto frames=draw();
        check(frames.size()==2 && frames[0].screen==&root && frames[0].y==0 && frames[1].screen==&child && frames[1].y==240,"Original push draw positions");
        action=1;
        for(int frame=1;frame<=20;++frame) {
            instance.update(poll);
            check(instance.context.depth==1 && !instance.context.active[0],"Input allowed during vertical slide");
        }
        check(instance.context.slide_y==0 && instance.context.slide==4,"Zero-offset terminal slide frame");
        instance.update(poll);
        check(instance.context.depth==0 && resumes==1 && instance.context.leaving==&child && instance.context.slide==3,"Cancel/resume after slide");
        frames=draw();
        check(frames.size()==2 && frames[0].screen==&root && frames[0].y==-240 && frames[1].screen==&child && frames[1].y==0,"Original pop draw positions");
        for(int i=0;i<21;++i) instance.update(poll);
        check(instance.context.slide==0 && instance.context.active[0],"Slide did not settle");
        // Stack capacity and lower-bound behavior use original push/pop C.
        for(int i=0;i<15;++i) check(instance.push(child)==0,"Stack capacity too small");
        check(instance.push(child)==-1 && instance.context.depth==15,"Stack overflow accepted");
        for(int i=0;i<15;++i) check(instance.pop()==0,"Stack pop failed");
        check(instance.pop()==-1 && instance.context.depth==0,"Stack underflow accepted");
        instance.push(child);instance.push(grandchild);action=2;instance.update(poll);
        check(instance.context.depth==0 && resumes==2,"Double-pop did not resume root");
        for(int i=0;i<21;++i) instance.update(poll);
        action=5;instance.update(poll);
        check(instance.context.slide==1 && instance.context.slide_x==320,"Horizontal slide start");
        instance.update(poll);check(instance.context.slide_x==293 && instance.context.active[0],"Horizontal input/step");
        action=6;instance.update(poll);
        check(instance.context.slide==2 && instance.context.slide_x==54,"Horizontal reversal continuity");
        action=7;instance.update(poll);check(instance.exiting(),"Exit command");
        instance.start(root);root.flags=1;
        instance.update([](MenuContext& c){c.pad[0].trig=8;return 1;});
        check(instance.exiting(),"Start-to-exit flag");
        instance.start(root);int before=updates;
        check(instance.update([](MenuContext&){return 0;})==0 && updates==before,"Failed pad poll dispatched screen");
        std::cout<<"PASS: original menu stack callbacks, capacity, vertical input suppression, draw positions, horizontal reversal, double-pop and exits.\n";
    } catch(const std::exception& e) {std::cerr<<e.what()<<'\n';return 1;}
}
