#include "negcon_adapter.hpp"
#include <algorithm>
#include <cctype>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
namespace turismo {
void NegconAdapterConfig::validate()const{
    if(guid.size()!=32 || !std::all_of(guid.begin(),guid.end(),[](unsigned char c){return std::isxdigit(c)!=0;}))throw std::invalid_argument("neGcon device requires a 32-digit SDL GUID");
    if(occurrence>31 || hat < -1 || hat>255)throw std::invalid_argument("Invalid neGcon device occurrence/hat");
    for(auto axis:axes)if(axis.index<0 || axis.index>255 || axis.minimum < -32768 || axis.minimum>32767 || axis.maximum < -32768 || axis.maximum>32767 || axis.minimum==axis.maximum)throw std::invalid_argument("Invalid neGcon axis index/endpoints");
    for(auto button:buttons)if(button < -1 || button>255)throw std::invalid_argument("Invalid neGcon button index");
}
NegconAdapters read_negcon_adapters(const std::filesystem::path& path){
    std::ifstream file(path);if(!file)throw std::runtime_error("Cannot open neGcon adapter configuration");
    NegconAdapters result;std::string line;unsigned number=0;
    while(std::getline(file,line)){
        ++number;line=line.substr(0,line.find('#'));std::istringstream input(line);std::string command;if(!(input>>command))continue;
        try{
            unsigned player;if(!(input>>player) || player<1 || player>2)throw std::invalid_argument("Player must be 1 or 2");--player;
            if(command=="device"){
                if(result[player])throw std::invalid_argument("Duplicate device");
                NegconAdapterConfig config;if(!(input>>config.guid>>config.occurrence))throw std::invalid_argument("Expected GUID and occurrence");
                result[player]=config;
            }else{
                if(!result[player])throw std::invalid_argument("Declare device before its channels");auto& config=*result[player];
                if(command=="axis"){
                    std::string name;NegconAxis axis;if(!(input>>name>>axis.index>>axis.minimum>>axis.maximum))throw std::invalid_argument("Expected axis name, index, minimum, maximum");
                    constexpr const char* names[]={"twist","i","ii","l"};auto pos=std::find(std::begin(names),std::end(names),name);
                    if(pos==std::end(names))throw std::invalid_argument("Unknown neGcon axis");auto& slot=config.axes[pos-std::begin(names)];
                    if(slot.index!=-1)throw std::invalid_argument("Duplicate axis");slot=axis;
                }else if(command=="button"){
                    std::string name;int index;if(!(input>>name>>index))throw std::invalid_argument("Expected button name and index");
                    constexpr const char* names[]={"select","l3","r3","start","up","right","down","left","l2","r2","l1","r1","triangle","circle","cross","square"};
                    auto pos=std::find(std::begin(names),std::end(names),name);if(pos==std::end(names))throw std::invalid_argument("Unknown button");config.buttons[pos-std::begin(names)]=index;
                }else if(command=="hat"){if(!(input>>config.hat))throw std::invalid_argument("Expected hat index");}
                else if(command=="serial"){if(!(input>>std::quoted(config.serial)))throw std::invalid_argument("Expected device serial");}
                else throw std::invalid_argument("Unknown directive");
            }
            std::string extra;if(input>>extra)throw std::invalid_argument("Unexpected trailing field");
        }catch(const std::exception& e){throw std::invalid_argument("neGcon configuration line "+std::to_string(number)+": "+e.what());}
    }
    validate_negcon_adapters(result);
    return result;
}
void validate_negcon_adapters(const NegconAdapters& configs){
    for(auto& config:configs)if(config)config->validate();
    if(!configs[0] || !configs[1])return;
    const auto& a=*configs[0];const auto& b=*configs[1];auto ga=SDL_StringToGUID(a.guid.c_str()),gb=SDL_StringToGUID(b.guid.c_str());
    if(std::memcmp(ga.data,gb.data,16)!=0)return;
    if(a.serial.empty()!=b.serial.empty())throw std::invalid_argument("Use serial identifiers for both identical adapters, or neither");
    if(a.serial==b.serial && a.occurrence==b.occurrence)throw std::invalid_argument("Both players select the same neGcon adapter");
}
NegconAdapter::NegconAdapter(const NegconAdapterConfig& config):config_(config){config_.validate();refresh();}
NegconAdapter::~NegconAdapter(){if(joystick_)SDL_CloseJoystick(joystick_);}
SDL_JoystickID NegconAdapter::id()const{return joystick_ && SDL_JoystickConnected(joystick_)?SDL_GetJoystickID(joystick_):0;}
void NegconAdapter::refresh(SDL_JoystickID reserved){
    if(id())return;
    if(joystick_){SDL_CloseJoystick(joystick_);joystick_=nullptr;}
    int count=0;auto ids=SDL_GetJoysticks(&count);unsigned occurrence=0;
    const auto wanted=SDL_StringToGUID(config_.guid.c_str());
    for(int i=0;i<count;++i){
        auto guid=SDL_GetJoystickGUIDForID(ids[i]);if(std::memcmp(guid.data,wanted.data,16)!=0)continue;
        auto candidate=SDL_OpenJoystick(ids[i]);if(!candidate)continue;
        auto serial=SDL_GetJoystickSerial(candidate);
        if(!config_.serial.empty() && (!serial || config_.serial!=serial)){SDL_CloseJoystick(candidate);continue;}
        if(occurrence++!=config_.occurrence){SDL_CloseJoystick(candidate);continue;}
        // An identical adapter that remains attached belongs to its current
        // player. Enumeration changes must not assign it to both players.
        if(ids[i]==reserved){SDL_CloseJoystick(candidate);break;}
        joystick_=candidate;break;
    }
    SDL_free(ids);
}
std::optional<NegconSample> NegconAdapter::sample()const{
    if(!id())return {};
    auto axis_count=SDL_GetNumJoystickAxes(joystick_),button_count=SDL_GetNumJoystickButtons(joystick_),hat_count=SDL_GetNumJoystickHats(joystick_);
    for(auto axis:config_.axes)if(axis.index>=axis_count)return {};
    for(auto button:config_.buttons)if(button>=button_count)return {};
    if(config_.hat>=hat_count)return {};
    NegconSample result;
    for(unsigned i=0;i<4;++i){auto axis=config_.axes[i];int raw=SDL_GetJoystickAxis(joystick_,axis.index);
        int range=std::abs(axis.maximum-axis.minimum),value=axis.maximum>axis.minimum?raw-axis.minimum:axis.minimum-raw;
        result.axes[i]=std::uint8_t((std::clamp(value,0,range)*255+range/2)/range);
    }
    for(unsigned i=0;i<16;++i)if(config_.buttons[i]>=0 && SDL_GetJoystickButton(joystick_,config_.buttons[i]))result.buttons|=1u<<i;
    // Original GTOS/GTMAIN player_pad_update promotes these pressure channels
    // to menu buttons at 0x68, independently of saved driving calibration.
    if(result.axes[1]>=0x68)result.buttons|=1u<<14;
    if(result.axes[2]>=0x68)result.buttons|=1u<<15;
    if(result.axes[3]>=0x68)result.buttons|=1u<<10;
    if(config_.hat>=0){auto hat=SDL_GetJoystickHat(joystick_,config_.hat);if(hat&SDL_HAT_UP)result.buttons|=1u<<4;if(hat&SDL_HAT_RIGHT)result.buttons|=1u<<5;if(hat&SDL_HAT_DOWN)result.buttons|=1u<<6;if(hat&SDL_HAT_LEFT)result.buttons|=1u<<7;}
    return result;
}
}
