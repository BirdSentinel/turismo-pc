#include "xa_music.hpp"
#include "formats.hpp"
#include <algorithm>
#include <stdexcept>

namespace turismo {
XaMusicReader::XaMusicReader(const std::filesystem::path& path,std::span<const SystemData::MusicTrack> tracks)
    :file_(resolve_data_path(path),std::ios::binary),tracks_(tracks.begin(),tracks.end()){
    if(!file_)throw std::runtime_error("Cannot open XA music source: "+path.string());
    if(tracks_.empty())throw std::invalid_argument("Empty music directory");
    std::uint64_t end=0;
    for(const auto& track:tracks_){
        if(!track.sectors)throw std::invalid_argument("Empty music track");
        end=std::max(end,std::uint64_t(track.offset)+track.sectors);
    }
    file_.seekg(0,std::ios::end);const auto size=file_.tellg();
    if(size<0)throw std::runtime_error("Cannot determine XA source size");
    if(std::uint64_t(size)==end*2336)sector_bytes_=2336;
    else if(std::uint64_t(size)==end*2352)sector_bytes_=2352;
    else throw std::runtime_error("XA music needs complete 2336- or 2352-byte sectors matching SYSTEM.DAT; 2048-byte extraction is incomplete");
}
void XaMusicReader::play(unsigned track,bool loop){
    if(track>=tracks_.size())throw std::out_of_range("Music track index");
    file_.clear();decoder_.reset();track_=track;loop_=loop;cursor_=tracks_[track].offset;
}
void XaMusicReader::stop(){track_.reset();decoder_.reset();}
std::optional<XaAudioBlock> XaMusicReader::next(){
    if(!track_)return {};
    const unsigned selected=*track_;const auto range=tracks_[selected];
    const auto end=std::uint64_t(range.offset)+range.sectors;
    try{
        // xa_set_track uses file 1 and channel (track & 3). Interleaved
        // channels do not share ADPCM predictor history. Scan at most one
        // complete range, so an empty/misfiltered loop cannot hang playback.
        for(unsigned scanned=0;scanned<range.sectors;++scanned){
            if(cursor_==end){
                if(!loop_){stop();return {};}
                cursor_=range.offset;
            }
            std::array<std::uint8_t,2352> bytes{};
            file_.seekg(static_cast<std::streamoff>(cursor_*sector_bytes_));
            file_.read(reinterpret_cast<char*>(bytes.data()),sector_bytes_);
            if(!file_)throw std::runtime_error("Truncated XA music sector");
            ++cursor_;
            unsigned skip=sector_bytes_==2352?16:0;
            if(skip && (bytes[0]!=0 || bytes[11]!=0 || bytes[15]!=2 ||
                !std::all_of(bytes.begin()+1,bytes.begin()+11,[](auto b){return b==255;})))
                throw std::runtime_error("Invalid raw Mode 2 music sector header");
            auto sector=std::span<const std::uint8_t>(bytes).subspan(skip,2336);
            if(sector[0]!=1 || sector[1]!=(selected&3) || (sector[2]&0x24)!=0x24)continue;
            return decoder_.decode(sector);
        }
        if(loop_)throw std::runtime_error("Music track contains no matching XA audio channel");
        stop();return {};
    }catch(...){stop();throw;}
}
}
