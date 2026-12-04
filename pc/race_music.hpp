#pragma once
#include "xa_player.hpp"
#include <memory>
namespace turismo {
// Resolves original US logical song IDs by name, as xa_song_track does.
// Duplicate names intentionally select the first SYSTEM.DAT match.
class RaceMusic {
public:
    explicit RaceMusic(const std::filesystem::path& data);
    void request(int song,bool loop);
    // US restart_xa_track uses xa_resume: retain the read position and decoder
    // state while the race is paused, including already decoded pending PCM.
    void set_paused(bool paused){paused_=paused;}
    std::vector<std::int16_t> render(unsigned frames){return player_ && !paused_?player_->render(frames):std::vector<std::int16_t>(std::size_t(frames)*2);}
private:
    std::vector<std::string> codes_;
    std::unique_ptr<XaMusicPlayer> player_;
    bool paused_=false;
};
}
