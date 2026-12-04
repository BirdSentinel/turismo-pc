#include "sequence_bank.hpp"
#include <stdexcept>
namespace turismo {
SequenceBank::SequenceBank(Bytes data):bytes_(std::move(data)){
    auto word=[&](std::size_t p){
        if(p>bytes_.size() || bytes_.size()-p<4)throw std::runtime_error("Truncated sequence bank");
        return std::uint32_t(bytes_[p])|(std::uint32_t(bytes_[p+1])<<8)|(std::uint32_t(bytes_[p+2])<<16)|(std::uint32_t(bytes_[p+3])<<24);
    };
    if(word(0)!=0x47514553)throw std::runtime_error("Invalid SEQG magic");
    auto base=word(4),count=word(8);
    if(count>(bytes_.size()-12)/72)throw std::runtime_error("Truncated sequence headers");
    auto payload=12+std::size_t(count)*72;
    for(unsigned i=0;i<count;++i){
        auto p=12+std::size_t(i)*72;Sequence sequence;
        sequence.volume=static_cast<std::uint16_t>(word(p));sequence.tempo=word(p+4);
        if(sequence.tempo==0 || sequence.tempo>0x7fffffff)throw std::runtime_error("Invalid sequence tempo");
        for(unsigned track=0;track<16;++track){
            auto address=word(p+8+track*4);if(!address)continue;
            if(address<base)throw std::runtime_error("Sequence track precedes bank base");
            auto offset=std::size_t(address-base);
            if(offset<payload || offset>=bytes_.size())throw std::runtime_error("Sequence track outside payload");
            sequence.tracks[track]=offset;
        }
        sequences_.push_back(sequence);
    }
}
}
