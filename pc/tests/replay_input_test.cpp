#include "replay_input.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
PlayerPad pad(unsigned i){PlayerPad p{};p.connected=1;p.analog=i&7;p.buttons=static_cast<unsigned short>(i*31);
    p.steer=static_cast<signed char>(i*13);p.throttle=i&15;p.brake=(i>>4)&15;return p;}
void compare(const PlayerPad& a,const PlayerPad& b){check(a.analog==b.analog && (a.buttons&255)==(b.buttons&255) && a.steer==b.steer && a.throttle==b.throttle && a.brake==b.brake,"Replay controls differ");}
int main(){try{
    ReplayInput stream;std::vector<PlayerPad> expected;
    for(unsigned i=0;i<1800;++i){auto p=pad(i/9);stream.record(p);expected.push_back(p);}
    stream.finish();auto bytes=stream.bytes();ReplayInput player(bytes);check(player.frames()==expected.size(),"Recorded length");
    PlayerPad output{};output.buttons=0xab00;
    // The original decrements remaining before decoding; the last frame is an end marker.
    for(unsigned i=0;i+1<expected.size();++i){check(player.play(output),"Replay ended early");compare(output,expected[i]);check((output.buttons&0xff00)==0xab00,"Playback changed live high button bits");}
    check(!player.play(output) && !player.play(output),"Replay end marker");player.rewind();check(player.play(output),"Replay rewind");compare(output,expected[0]);
    ReplayInput disconnected;auto p=pad(7);p.connected=0;disconnected.record(p);disconnected.record(p);disconnected.finish();disconnected.rewind();
    check(disconnected.play(output),"Disconnected sample missing");compare(output,PlayerPad{});
    ReplayInput empty;empty.finish();ReplayInput empty_player(empty.bytes());check(!empty_player.play(output),"Empty replay decoded input");
    ReplayInput full;unsigned accepted=0;for(;accepted<10000;++accepted)if(!full.record(pad(accepted)))break;
    check(accepted<10000 && full.full(),"Original stream capacity not enforced");full.finish();ReplayInput full_player(full.bytes());
    for(unsigned i=0;i+1<full.frames();++i){check(full_player.play(output),"Full replay ended early");compare(output,pad(i));}check(!full_player.play(output),"Full replay overrun");
    for(auto repeat:{7u,8u,1023u,1024u,131071u,131072u,16777215u,16777216u}){
        alignas(InputStream) std::array<std::uint8_t,0x2018> raw{};auto* s=reinterpret_cast<InputStream*>(raw.data());
        s->length=repeat+1;s->repeat=repeat;s->flags=0x78;s->pad_flags=7;s->buttons=42;s->steer=13;s->pedals=0xa5;
        input_stream_put_run(s);Bytes encoded(raw.begin(),raw.begin()+23+s->size);ReplayInput long_run(encoded);
        check(long_run.play(output) && output.analog==7 && output.throttle==5 && output.brake==10,"Variable run length decode");
        unsigned expected_size=5+(repeat<8?0:repeat<1024?1:repeat<131072?2:repeat<16777216?3:4);
        check(s->size==expected_size,"Original variable run length byte count");
    }
    auto reject=[](const Bytes& data){bool caught=false;try{ReplayInput invalid(data);}catch(const std::invalid_argument&){caught=true;}check(caught,"Malformed replay accepted");};
    for(unsigned size=0;size<bytes.size();++size){auto truncated=bytes;truncated.resize(size);reject(truncated);}
    auto corrupt=bytes;corrupt[23]&=~8;reject(corrupt);corrupt=bytes;corrupt[0]^=1;reject(corrupt);
    corrupt=bytes;corrupt[16]=corrupt[17]=255;reject(corrupt);
    std::cout<<"PASS: original input recording/playback, run length boundaries, capacity, disconnected pad, rewind and malformed data rejection\n";return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
