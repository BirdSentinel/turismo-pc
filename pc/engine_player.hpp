#pragma once
#include "audio_mixer.hpp"
#include "engine_controller.hpp"
#include <map>
namespace turismo {
// Mixer must outlive the player. Banks are decoded into owned immutable assets.
class EnginePlayer {
public:
    EnginePlayer(AudioMixer&,const EngineSoundBank&,unsigned group=0,unsigned priority=8);
    ~EnginePlayer();
    EnginePlayer(const EnginePlayer&)=delete;
    EnginePlayer& operator=(const EnginePlayer&)=delete;
    void update(unsigned rpm,int left,int right,int gain=4096);
    void stop();
    void priority(unsigned priority);
    unsigned active_voice_count() const;
private:
    AudioMixer& mixer_;
    EngineController controller_;
    std::map<unsigned,std::shared_ptr<const AdpcmSample>> samples_;
    std::array<AudioMixer::Handle,2> handles_{};
    std::array<unsigned,2> generations_{};
};
}
