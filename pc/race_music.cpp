#include "race_music.hpp"
#include "formats.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
RaceMusic::RaceMusic(const std::filesystem::path& data){
    SystemData system(data);codes_=system.music_codes;
    if(std::filesystem::exists(resolve_data_path(data/"MUSIC.XA")))player_=std::make_unique<XaMusicPlayer>(data/"MUSIC.XA",system.music_tracks);
}
void RaceMusic::request(int song,bool loop){
    static constexpr const char* names[]={"gar","ash","gar","high","aut","oxy","oxy","skel","aut","ind","sq","sr","eq","er","ret","wr","los","ran","gc","gold","silv","bro","info","ma","qm","good"};
    if(song<0){if(player_)player_->stop();return;}
    if(unsigned(song)>=std::size(names))throw std::out_of_range("Invalid US race song ID");
    auto found=std::find(codes_.begin(),codes_.end(),names[song]);
    if(found==codes_.end())throw std::runtime_error("Missing original race song");
    if(player_)player_->play(static_cast<unsigned>(found-codes_.begin()),loop);
}
}
