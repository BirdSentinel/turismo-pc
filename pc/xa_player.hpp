#pragma once
#include "xa_music.hpp"
#include "xa_resampler.hpp"
namespace turismo {
class XaMusicPlayer {
public:
    XaMusicPlayer(const std::filesystem::path& path,std::span<const SystemData::MusicTrack> tracks):reader_(path,tracks){}
    void play(unsigned track,bool loop){reader_.play(track,loop);resampler_.reset();pending_.clear();position_=0;}
    void stop(){reader_.stop();resampler_.reset();pending_.clear();position_=0;}
    bool playing()const{return reader_.playing() || position_<pending_.size();}
    // Exactly frames stereo samples at 44100 Hz; silence after the track ends.
    std::vector<std::int16_t> render(unsigned frames,unsigned volume=255);
private:
    XaMusicReader reader_;
    XaResampler resampler_;
    std::vector<std::int16_t> pending_;
    std::size_t position_=0;
};
}
