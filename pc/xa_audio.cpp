#include "xa_audio.hpp"
#include <algorithm>
#include <stdexcept>
namespace turismo {
XaAudioBlock XaAudioDecoder::decode(std::span<const std::uint8_t> sector){
    if(sector.size()!=2336)throw std::runtime_error("XA audio requires a complete 2336-byte sector; 2048-byte extraction loses audio data");
    if(!std::equal(sector.begin(),sector.begin()+4,sector.begin()+4))throw std::runtime_error("XA subheader copies differ");
    if((sector[2]&0x24)!=0x24)throw std::runtime_error("Not a Form 2 XA audio sector");
    unsigned coding=sector[3];
    if((coding&0xaa) || (coding&0x40))throw std::runtime_error("Unsupported XA coding or emphasis");
    bool stereo=(coding&1)!=0,eight=(coding&16)!=0;
    XaAudioBlock output;output.sample_rate=(coding&4)?18900:37800;
    unsigned units=eight?4:8,channels=stereo?2:1;
    output.stereo.reserve(18*units*28*2/channels);
    auto history=history_; // Invalid sectors do not corrupt the running stream.
    constexpr int positive[]={0,60,115,98},negative[]={0,0,-52,-55};
    for(unsigned group=0;group<18;++group){auto bytes=sector.subspan(8+group*128,128);
        if(!std::equal(bytes.begin(),bytes.begin()+4,bytes.begin()+4) ||
            !std::equal(bytes.begin()+8,bytes.begin()+12,bytes.begin()+12))throw std::runtime_error("XA sound header copies differ");
        for(unsigned unit=0;unit<units;unit+=channels){std::array<std::array<std::int16_t,28>,2> decoded{};
            for(unsigned channel=0;channel<channels;++channel){unsigned u=unit+channel,header=bytes[4+u];
                if(header&0xc0)throw std::runtime_error("Invalid XA predictor header");
                unsigned shift=header&15;if(shift>12)shift=9;unsigned filter=(header>>4)&3;
                auto& h=history[channel];
                for(unsigned n=0;n<28;++n){int sample;
                    if(eight)sample=static_cast<std::int8_t>(bytes[16+n*4+u])*256;
                    else {sample=(bytes[16+n*4+u/2]>>((u&1)*4))&15;if(sample>=8)sample-=16;sample*=4096;}
                    sample=(sample>>shift)+((h[0]*positive[filter]+h[1]*negative[filter]+32)>>6);
                    sample=std::clamp(sample,-32768,32767);h[1]=h[0];h[0]=sample;decoded[channel][n]=static_cast<std::int16_t>(sample);
                }
            }
            for(unsigned n=0;n<28;++n){output.stereo.push_back(decoded[0][n]);output.stereo.push_back(decoded[stereo?1:0][n]);}
        }
    }
    history_=history;return output;
}
}
