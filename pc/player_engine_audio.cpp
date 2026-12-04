#include "player_engine_audio.hpp"
#include "generated/native/audio_pan.h"
#include <stdexcept>
#include <algorithm>
namespace turismo {
PlayerEngineAudio::PlayerEngineAudio(const std::filesystem::path& data,const CarSpecification& spec,int reverb_depth):PlayerEngineAudio(Archive(read_file(data/"SOUND.DAT")),spec,reverb_depth){}
PlayerEngineAudio::PlayerEngineAudio(const Archive& archive,const CarSpecification& spec,int reverb_depth):owned_mixer_(std::make_unique<AudioMixer>()),mixer_(*owned_mixer_){
    // Original init/init_race_music use preset 4 and this output depth.
    if(reverb_depth)mixer_.configure_reverb(4,reverb_depth,reverb_depth);
    initialize(archive,spec);
}
PlayerEngineAudio::PlayerEngineAudio(AudioMixer& mixer,const Archive& archive,const CarSpecification& spec):mixer_(mixer){initialize(archive,spec);}
void PlayerEngineAudio::initialize(const Archive& archive,const CarSpecification& spec){
    auto id=[&](unsigned at){return unsigned(spec[at])|(unsigned(spec[at+1])<<8);};
    // Original car_banks.c: intake at 0x176, exhaust ten bytes later.
    EngineSoundBank intake(archive.extract(id(0x176)+3)),exhaust(archive.extract(id(0x180)+3));
    intake_=std::make_unique<EnginePlayer>(mixer_,intake,0,9);
    exhaust_=std::make_unique<EnginePlayer>(mixer_,exhaust,0,8);
    rival_bank_=std::make_unique<EngineSoundBank>(archive.extract(57));
    effects_=std::make_unique<RaceEffects>(mixer_,InstrumentSoundBank(archive.extract(0)));
}
std::vector<std::int16_t> PlayerEngineAudio::render(unsigned rpm,unsigned rate){
    if(rate!=30 && rate!=60)throw std::invalid_argument("Invalid race audio frame rate");
    update_player(rpm);return mixer_.render(44100/rate);
}
void PlayerEngineAudio::play_menu(unsigned id){effects_->play(id,16384,64,0);}
void PlayerEngineAudio::play_race_sfx(unsigned id){
    if(id!=8 && id!=10){play_menu(id);return;}
    effects_->play(id,16384,0,0);effects_->play(id+1,16384,127,0);
}
void PlayerEngineAudio::stop_cars(){
    // update_race_audio -> stop_car_sounds keys off owned engine/skid/turbo
    // voices. One-shot effects and the shared reverb buffer keep running.
    intake_->stop();exhaust_->stop();for(auto& rival:rivals_)rival->stop();
    effects_->continuous(21,skid_,0,64,0);effects_->continuous(24,turbo_,0,64,0);
}
std::vector<std::int16_t> PlayerEngineAudio::render_tail(unsigned rate){
    if(rate!=30 && rate!=60)throw std::invalid_argument("Invalid race audio frame rate");
    return mixer_.render(44100/rate);
}
void PlayerEngineAudio::update_player(unsigned rpm,unsigned view_mode){
    // Original US update_car_audio: centered live-player pan and unity
    // Doppler, with intake/exhaust gains selected by car_camera_visibility.
    auto update=[&](EnginePlayer& engine,int gain){int volume=(0x4000*gain)>>12;
        engine.update(rpm,(audio_pan[63]*volume)>>14,(audio_pan[64]*volume)>>14);};
    constexpr int intake_gain[]={1228,1720,2457},exhaust_gain[]={2457,2211,1228};
    update(*intake_,intake_gain[view_mode]);update(*exhaust_,exhaust_gain[view_mode]);
}
std::vector<std::int16_t> PlayerEngineAudio::render_race(unsigned rpm,unsigned rate,std::span<const RivalAudio> cars,const AudioCamera& camera,const LongVector& player_position,std::span<const CarAudioEffects> effects,unsigned view_mode){
    update_race(rpm,rate,cars,camera,player_position,effects,view_mode);
    return mixer_.render(44100/rate);
}
void PlayerEngineAudio::update_race(unsigned rpm,unsigned rate,std::span<const RivalAudio> cars,const AudioCamera& camera,const LongVector& player_position,std::span<const CarAudioEffects> effects,unsigned view_mode,unsigned base_priority){
    if(cars.size()>5 || (rate!=30 && rate!=60))throw std::invalid_argument("Invalid race audio field");
    if(base_priority>226)throw std::invalid_argument("Invalid race audio priority");
    if(view_mode>2)throw std::invalid_argument("Invalid car audio view");
    if(!effects.empty() && effects.size()!=cars.size()+1)throw std::invalid_argument("Invalid effect field");
    while(rivals_.size()<cars.size())rivals_.push_back(std::make_unique<EnginePlayer>(mixer_,*rival_bank_));
    while(rivals_.size()>cars.size())rivals_.pop_back();
    std::array<SpatialAudio,6> spatial;std::array<unsigned,6> order{0,1,2,3,4,5};
    spatial[0]=rival_audio_spatial({player_position,{},rpm},camera,rate);
    for(unsigned i=0;i<cars.size();++i)spatial[i+1]=rival_audio_spatial(cars[i],camera,rate);
    std::stable_sort(order.begin(),order.begin()+cars.size()+1,[&](unsigned a,unsigned b){return spatial[a].distance<spatial[b].distance;});
    for(unsigned rank=0;rank<=cars.size();++rank){unsigned i=order[rank],priority=base_priority+rank*5;
        if(!effects.empty() && (!i || spatial[i].volume)){
            const auto& input=effects[i];int volume=i?spatial[i].volume:16384,pan=i?spatial[i].pan:64;
            if(!i){unsigned pitch=static_cast<unsigned>((std::uint64_t(input.turbo_peak)*4096)/6144);
                constexpr int whine_gain[]={737,1720,2457};
                int whine=(16384*whine_gain[view_mode])>>12;if(pitch<4096)whine=(whine*int(pitch))>>12;
                effects_->continuous(24,turbo_,whine,pan,priority+2,pitch);
                effects_->continuous(21,skid_,static_cast<int>((std::int64_t(input.skid_level)*12288)/16384),pan,priority+4);
            }
            if(input.impact_trigger){unsigned strength=std::min<std::uint64_t>(std::uint64_t(input.impact)*8,4096);
                effects_->play(13,(volume*strength)>>12,pan,priority+3);}
        }
        if(!i){intake_->priority(priority+1);exhaust_->priority(priority);update_player(rpm,view_mode);continue;}
        auto& voice=*rivals_[i-1];auto& s=spatial[i];
        // Original update_car_audio returns before touching voices at zero scale.
        if(!s.volume)continue;
        voice.priority(priority);
        int volume=(s.volume*2457)>>12;
        voice.update(cars[i-1].rpm,(audio_pan[127-s.pan]*volume)>>14,(audio_pan[s.pan]*volume)>>14,s.pitch);
    }
}
}
