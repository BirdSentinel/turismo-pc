#include "license_description.hpp"
#include <algorithm>
#include <stdexcept>
namespace {thread_local turismo::BitmapFont* active_font=nullptr;thread_local unsigned face=1;
unsigned word(std::span<const std::uint8_t> b,unsigned at){return b[at]|(unsigned(b[at+1])<<8);}}
extern "C" {
int native_lic_text_g_gtmain_eu_language_index=0;
unsigned short native_lic_text_g_gtmain_license_desc_b_offsets[0x6000]{};
int native_lic_text_draw_description_text(int,int,int,int);
void native_lic_text_font_set_face(int value){face=value;}
int native_lic_text_font_string_width(int font,char* text){return active_font->width(font,text);}
int native_lic_text_font_print_string(int,int x,int y,int text){return active_font->draw(face,x,y,reinterpret_cast<const char*>(text));}
}
namespace turismo {
LicenseDescription::LicenseDescription(PrimitiveRenderer& renderer,const std::filesystem::path& data):text_(Archive(read_file(data/"MESSAGES.DAT")).extract(18)),font_(renderer,read_file(data/"GAMEFONT.DAT"),5){
    if(text_.size()<48 || text_.size()>sizeof(native_lic_text_g_gtmain_license_desc_b_offsets))throw std::invalid_argument("Invalid license description bank");
    for(unsigned id=0;id<24;++id){std::size_t at=word(text_,id*2),end=id==23?text_.size():word(text_,id*2+2);
        if(at<48 || at+3>end || end>text_.size())throw std::invalid_argument("Invalid license description offset");
        auto rows=text_[at];at+=2;
        auto token=[&](bool heading){if(at>=end)throw std::invalid_argument("Truncated license text token");auto size=text_[at++];
            if(!size || size>end-at || text_[at+size-1] || std::find(text_.begin()+at,text_.begin()+at+size-1,0)!=text_.begin()+at+size-1)throw std::invalid_argument("Invalid license text token");
            std::string_view value(reinterpret_cast<const char*>(text_.data()+at),size-1);
            if(!heading && font_.width(1,value)>280)throw std::invalid_argument("License word exceeds original line width");at+=size;};
        token(true);for(unsigned row=0;row<rows;++row){if(at>=end)throw std::invalid_argument("Truncated license paragraph");auto words=text_[at++];for(unsigned i=0;i<words;++i)token(false);}
    }
}
int LicenseDescription::render(unsigned test,bool draw,int y){
    if(test>=24)throw std::out_of_range("License description index");
    std::copy(text_.begin(),text_.end(),reinterpret_cast<std::uint8_t*>(native_lic_text_g_gtmain_license_desc_b_offsets));
    active_font=&font_;struct Cleanup{~Cleanup(){active_font=nullptr;}}cleanup;
    return native_lic_text_draw_description_text(test,draw,y,0);
}
int LicenseDescription::draw(unsigned test,int y){return render(test,true,y);}
unsigned LicenseDescription::scroll_limit(unsigned test){return static_cast<unsigned>(std::max(0,render(test,false,0)-11));}
std::string_view LicenseDescription::title(unsigned test)const{if(test>=24)throw std::out_of_range("License description index");auto at=word(text_,test*2)+2;return {reinterpret_cast<const char*>(text_.data()+at+1),std::size_t(text_[at]-1)};}
}
