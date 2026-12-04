#include "engine_controller.hpp"
#include <stdexcept>
extern "C" {
#include "physics_compat/native_engine_driver.h"
void engine_sound_init(void*,void*,int,int);
void engine_sound_update(void*);
void engine_sound_stop(void*);
void engine_sound_set_priority(void*,unsigned char);
}
namespace {
struct Dispatch {std::array<turismo::EngineVoice,2>* voices;std::array<signed char*,2> handles;};
thread_local Dispatch* dispatch=nullptr;
struct Scope {
    Dispatch context;Dispatch* prior;
    Scope(std::array<turismo::EngineVoice,2>& voices,signed char* a,signed char* b):context{&voices,{a,b}},prior(dispatch){dispatch=&context;}
    ~Scope(){dispatch=prior;}
};
turismo::EngineVoice& voice(signed char* handle){
    if(!dispatch)throw std::logic_error("Engine command without controller");
    for(unsigned i=0;i<2;++i)if(dispatch->handles[i]==handle)return (*dispatch->voices)[i];
    throw std::logic_error("Engine command with invalid channel");
}
}
extern "C" {
void native_engine_voice_play(signed char* handle,VoiceDesc* descriptor){
    auto& out=voice(handle);out.active=true;++out.generation;out.sample_offset=unsigned(descriptor->ssa)*8;
    out.pitch=descriptor->pitch;out.left=descriptor->vol.l;out.right=descriptor->vol.r;
    out.adsr=descriptor->adsr;out.priority=descriptor->prio;out.reverb=descriptor->rev!=0;
    *handle=dispatch->handles[0]==handle?0:1;
}
void native_engine_voice_set_pitch(signed char* handle,unsigned short pitch){voice(handle).pitch=pitch;}
void native_engine_voice_set_volume(signed char* handle,VolPair* volume){auto& out=voice(handle);out.left=volume->l;out.right=volume->r;}
void native_engine_voice_key_off(signed char* handle){voice(handle).active=false;}
void native_engine_voice_release(signed char* handle){voice(handle).active=false;*handle=-1;}
void native_engine_voice_set_priority(signed char* handle,unsigned char priority){voice(handle).priority=priority;}
}
namespace turismo {
EngineController::EngineController(std::span<const EngineSoundBank::Band> bands,unsigned priority):bands_(bands.begin(),bands.end()){
    static_assert(sizeof(State)==40 && sizeof(Channel)==12 && sizeof(EngineSoundBank::Band)==16);
    if(bands.empty() || bands.size()>127 || priority>255)throw std::invalid_argument("Invalid engine controller bank");
    for(std::size_t i=0;i<bands.size();++i){auto& band=bands[i];
        if(band.divisor<=0 || band.min_rpm>band.max_rpm || band.sample_offset%16 || band.sample_offset>0x7fff8 ||
            (i && bands[i-1].max_rpm>=band.min_rpm))throw std::invalid_argument("Invalid engine controller band");
    }
    struct Bank {int words[6]{};struct Group {int count;void* data;} group;};
    Bank bank{};bank.group={static_cast<int>(bands_.size()),bands_.data()};
    engine_sound_init(&state_,&bank,0,static_cast<int>(priority));
}
void EngineController::update(unsigned rpm,int left,int right,int gain){
    if(rpm>65535 || left<0 || left>16383 || right<0 || right>16383 || gain<0 || gain>32767)
        throw std::invalid_argument("Invalid engine controller input");
    Scope scope(voices_,&state_.channels[0].handle,&state_.channels[1].handle);
    state_.rpm=static_cast<unsigned short>(rpm);state_.left=static_cast<short>(left);state_.right=static_cast<short>(right);state_.gain=static_cast<short>(gain);
    engine_sound_update(&state_);
}
void EngineController::stop(){
    Scope scope(voices_,&state_.channels[0].handle,&state_.channels[1].handle);engine_sound_stop(&state_);
}
void EngineController::invalidate_voice(unsigned channel){
    if(channel>=2)throw std::out_of_range("Engine voice channel");
    state_.channels[channel].handle=-1;voices_[channel].active=false;
}
void EngineController::priority(unsigned priority){
    if(priority>255)throw std::invalid_argument("Invalid engine priority");
    Scope scope(voices_,&state_.channels[0].handle,&state_.channels[1].handle);
    engine_sound_set_priority(&state_,static_cast<unsigned char>(priority));
}
}
