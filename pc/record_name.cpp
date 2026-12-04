#include "record_name.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" {
void native_name_init(KbState*,int,int,char*);
int native_name_input(KbState*,unsigned short*);
void native_name_draw(int,KbState*,int,int,int);
char native_name_measure[2]{};
char* native_name_end_text=nullptr;
extern signed char g_gtos_ui_pulse_frame;
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
}
namespace turismo {
RecordNameEntry::RecordNameEntry(const std::filesystem::path& data,bool simulation,std::string_view initial,bool replay):messages_(Archive(read_file(data/"MESSAGES.DAT")).extract(6)){
    auto limit=replay?31u:simulation?11u:3u;
    if(initial.size()>limit || std::any_of(initial.begin(),initial.end(),[](unsigned char c){return c<32 || c>126;}))throw std::invalid_argument("Invalid initial record name");
    for(unsigned offset:{0x662u,0x6e5u})if(offset>=messages_.size() || std::find(messages_.begin()+offset,messages_.end(),0)==messages_.end())
        throw std::runtime_error("Invalid name entry labels");
    native_name_init(&state_,limit,replay?256:simulation?128:0,buffer_.data());
    std::copy(initial.begin(),initial.end(),buffer_.begin());state_.len=state_.pos=static_cast<signed char>(initial.size());
}
bool RecordNameEntry::update(MenuRenderer& drawing,std::uint16_t pressed,std::uint16_t repeated,const std::function<void(int)>& sound){
    unsigned short pad[5]={0,0,pressed,0,repeated};
    auto result=drawing.invoke([&]{return native_name_input(&state_,pad);},sound);
    if(result==-2 && sound)sound(6); // Original name screens reject cancellation.
    return result==0;
}
void RecordNameEntry::draw(MenuRenderer& drawing,unsigned frame,std::string_view custom_title){
    native_name_end_text=reinterpret_cast<char*>(messages_.data()+0x662);g_gtos_ui_pulse_frame=frame%17;
    std::string label(custom_title);
    drawing.render([&]{auto title=custom_title.empty()?reinterpret_cast<const char*>(messages_.data()+0x6e5):label.c_str();
        bmp_font_select(3);font_set_code(0);bmp_font_set_color(0x808080);
        bmp_font_draw_string(16,(320-drawing.font.width(3,title))/2,17,title);
        native_name_draw(32,&state_,32,56,255);
    });
    native_name_end_text=nullptr;
}
void store_record_name(std::span<std::uint8_t> records,unsigned mode,unsigned course,unsigned mask,int rank,std::string_view name){
    if(records.size()!=2332 || (mode!=0 && mode!=1 && mode!=6) || course>=(mode==6?3u:8u) || mask>3 ||
       rank< -1 || rank>(mode==0?5:7) || name.size()>3 || std::any_of(name.begin(),name.end(),[](unsigned char c){return c<32 || c>126;}))
        throw std::invalid_argument("Invalid record name destination");
    unsigned base=mode==0?course*40:(mode==6?1760:320)+course*180;
    auto write=[&](unsigned at){std::copy(name.begin(),name.end(),records.begin()+at);records[at+name.size()]=0;};
    if(mask&1)write(base);
    if(mode==0){if(mask&2)write(base+20);}
    else if(rank>=0)write(base+20+unsigned(rank)*20);
}
}
