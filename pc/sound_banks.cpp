#include "sound_banks.hpp"
#include <stdexcept>
#include <algorithm>
namespace turismo {
std::span<const std::uint8_t> sound_sample_stream(std::span<const std::uint8_t> data,std::size_t offset){
    if(offset%16 || offset>=data.size())throw std::runtime_error("Invalid sound sample start");
    for(auto at=offset;at<=data.size() && data.size()-at>=16;at+=16)
        if(data[at+1]&1)return data.subspan(offset,at+16-offset);
    throw std::runtime_error("Sound sample has no end block within bank");
}
namespace {
struct Reader {
    std::span<const std::uint8_t> data;
    void need(std::size_t p,std::size_t size) const {
        if(p>data.size() || size>data.size()-p)throw std::runtime_error("Truncated sound bank");
    }
    unsigned half(std::size_t p) const {need(p,2);return data[p]|(unsigned(data[p+1])<<8);}
    unsigned word(std::size_t p) const {return half(p)|(half(p+2)<<16);}
    std::size_t pointer(std::size_t p) const {
        auto value=word(p),base=word(4);
        if(value<base)throw std::runtime_error("Sound bank pointer precedes base");
        auto offset=value-base;need(offset,0);return offset;
    }
    Bytes payload() const {
        auto start=pointer(20);auto declared=word(16);
        // Retail INST banks can declare more upload bytes than the archive
        // contains. Preserve actual bytes only; never read adjacent storage or
        // invent samples. Playback must validate a complete ADPCM stream.
        auto size=std::min<std::size_t>(declared,data.size()-start);
        if(start<word(8) || declared%16 || size%16)throw std::runtime_error("Invalid sound sample region");
        return Bytes(data.begin()+start,data.begin()+start+size);
    }
    unsigned sample_offset(unsigned address,std::size_t size) const {
        auto base=word(12);
        if(address<base || address-base>=size || (address-base)%16)
            throw std::runtime_error("Sound sample address outside bank");
        return address-base;
    }
    void table(std::size_t offset,unsigned count,unsigned stride) const {
        auto end=word(8);
        if(offset>end || count>(end-offset)/stride)throw std::runtime_error("Sound table outside header");
        need(offset,std::size_t(count)*stride);
    }
};
}
EngineSoundBank::EngineSoundBank(std::span<const std::uint8_t> bytes){
    Reader r{bytes};r.need(0,40);
    if(r.word(0)!=0x4e474e45)throw std::runtime_error("Not an ENGN sound bank");
    declared_sample_bytes=r.word(16);samples=r.payload();
    for(unsigned group=0;group<2;++group){
        unsigned count=r.word(24+group*8);if(!count)continue;
        auto at=r.pointer(28+group*8);r.table(at,count,16);
        for(unsigned i=0;i<count;++i,at+=16){
            Band band{static_cast<std::int16_t>(r.half(at)),static_cast<std::int16_t>(r.half(at+2)),
                static_cast<std::int16_t>(r.half(at+4)),static_cast<std::int16_t>(r.half(at+6)),r.word(at+8),
                r.sample_offset(r.word(at+12),samples.size())};
            if(band.divisor<=0 || band.min_rpm>band.max_rpm)throw std::runtime_error("Invalid engine RPM band");
            groups[group].push_back(band);
        }
    }
}
InstrumentSoundBank::InstrumentSoundBank(std::span<const std::uint8_t> bytes){
    Reader r{bytes};r.need(0,40);
    if(r.word(0)!=0x54534e49)throw std::runtime_error("Not an INST sound bank");
    declared_sample_bytes=r.word(16);samples=r.payload();unsigned count=r.word(24);auto at=r.pointer(28);r.table(at,count,20);
    for(unsigned i=0;i<count;++i,at+=20){
        instruments.push_back({r.sample_offset(r.half(at)*8,samples.size()),static_cast<std::int16_t>(r.half(at+2)),
            static_cast<std::uint16_t>(r.half(at+4)),static_cast<std::uint16_t>(r.half(at+6)),
            bytes[at+8],bytes[at+9],bytes[at+10],bytes[at+12],bytes[at+13],bytes[at+14],bytes[at+15],r.word(at+16)});
    }
    count=r.word(32);at=r.pointer(36);r.table(at,count,4);
    for(unsigned i=0;i<count;++i){auto p=r.pointer(at+i*4);r.table(p,1,4);
        unsigned n=bytes[p];r.table(p+4,n,1);
        Program program{bytes[p+1],static_cast<std::int16_t>(r.half(p+2)),{}};
        for(unsigned j=0;j<n;++j){auto sample=bytes[p+4+j];
            if(sample>=instruments.size())throw std::runtime_error("Invalid instrument program sample");
            program.samples.push_back(sample);
        }
        programs.push_back(std::move(program));
    }
}
}
