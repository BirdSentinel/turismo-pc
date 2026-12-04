#pragma once
#include "engine_player.hpp"
#include "car_database.hpp"
#include "audio_spatial.hpp"
#include "race_effects.hpp"
namespace turismo {
struct CarAudioEffects {unsigned turbo_peak=0;int skid_level=0;unsigned impact=0;bool impact_trigger=false;};
class PlayerEngineAudio {
public:
    PlayerEngineAudio(const std::filesystem::path&,const CarSpecification&,int reverb_depth=0x1999);
    PlayerEngineAudio(const Archive&,const CarSpecification&,int reverb_depth=0x1999);
    // The supplied bus must outlive this player; its owner renders it once
    // after updating all players and configures the shared reverb.
    PlayerEngineAudio(AudioMixer&,const Archive&,const CarSpecification&);
    ~PlayerEngineAudio(){stop_cars();}
    std::vector<std::int16_t> render(unsigned rpm,unsigned frame_rate);
    void play_menu(unsigned id);
    // play_race_sfx: SFX 8/10 play their entry and the next one as a stereo pair.
    void play_race_sfx(unsigned id);
    void stop_cars();
    std::vector<std::int16_t> render_tail(unsigned frame_rate);
    unsigned active_voice_count() const {return mixer_.active_count();}
    std::vector<std::int16_t> render_race(unsigned rpm,unsigned rate,std::span<const RivalAudio>,const AudioCamera&,const LongVector& player_position,std::span<const CarAudioEffects> effects={},unsigned view_mode=1);
    void update_race(unsigned rpm,unsigned rate,std::span<const RivalAudio>,const AudioCamera&,const LongVector& player_position,std::span<const CarAudioEffects> effects={},unsigned view_mode=1,unsigned base_priority=8);
private:
    std::unique_ptr<AudioMixer> owned_mixer_;
    AudioMixer& mixer_;
    std::unique_ptr<RaceEffects> effects_;
    AudioMixer::Handle skid_,turbo_;
    std::unique_ptr<EnginePlayer> intake_,exhaust_;
    std::unique_ptr<EngineSoundBank> rival_bank_;
    std::vector<std::unique_ptr<EnginePlayer>> rivals_;
    void update_player(unsigned rpm,unsigned view_mode=1);
    void initialize(const Archive&,const CarSpecification&);
};
}
