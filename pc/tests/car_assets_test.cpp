#include "car_assets.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool value,const char* message){if(!value)throw std::runtime_error(message);}
template<class F> void reject(F callback) {
    bool rejected=false;try{callback();}catch(const std::exception&){rejected=true;}
    check(rejected,"Malformed car asset accepted");
}
int main(int argc,char** argv) {
    try {
        check(argc==2,"Need data path");ArcadeCars cars(argv[1]);
        unsigned lods=0,vertices=0,primitives=0,colors=0;
        for(unsigned i=0;i<cars.pair_count();++i) {
            try {
                auto car=cars.load_pair(i);lods+=car.model.lods.size();colors+=car.texture.palettes.size();
                for(auto& lod:car.model.lods){vertices+=lod.vertices.size();primitives+=lod.primitives.size();}
                PrimitiveRenderer renderer;car.texture.upload(renderer,21,384,256);
                check(renderer.pixel(320,256)==car.texture.texels[0],"Native texture upload");
                for(unsigned c=0;c<car.texture.palettes.size();++c)
                    check(renderer.pixel(384,256+c*4)==car.texture.palettes[c][0],"Native color palette upload");
            } catch(const std::exception& e){throw std::runtime_error("Car pair "+std::to_string(i)+": "+e.what());}
        }
        const unsigned counts[]={4,4,4,4,2,4,4,4,3,3};
        for(unsigned maker=0;maker<10;++maker) for(unsigned model=0;model<counts[maker];++model)
            check(!cars.load(maker,model).model.lods.empty(),"Selectable car missing");
        // The last two maker rows previously used shifted/repeated slots.
        for(unsigned maker=8;maker<10;++maker)for(unsigned model=0;model<3;++model) {
            auto selected=cars.load(maker,model),expected=cars.load_pair((maker==8?8:36)+model);
            check(selected.texture.texels==expected.texture.texels && selected.texture.palettes==expected.texture.palettes,"Bonus maker model/archive mapping");
        }
        reject([&]{cars.load(10,0);});reject([&]{cars.load(4,2);});
        Archive archive(read_file(std::filesystem::path(argv[1])/"CARCADE.DAT"));
        auto model=archive.extract(1),texture=archive.extract(0);
        reject([&]{CarModel::decode(std::span(model).first(63));});
        reject([&]{CarTexture::decode(std::span(texture).first(0x805f));});
        auto bad=model;bad[60]=255;bad[61]=255;reject([&]{CarModel::decode(bad);});
        bad=texture;bad[14]=255;bad[15]=255;reject([&]{CarTexture::decode(bad);});
        auto u16=[](const Bytes& b,unsigned p){return unsigned(b[p])|(unsigned(b[p+1])<<8);};
        unsigned first_model=64+u16(model,60)*8;
        unsigned first_primitive=first_model+80+(u16(model,first_model+40)+u16(model,first_model+42))*8;
        check(u16(model,first_model+40)<511,"Corruption fixture needs a smaller model");
        bad=model;bad[first_primitive]=255;bad[first_primitive+1]|=1;
        reject([&]{CarModel::decode(bad);});
        reject([&]{CarModel::decode(std::span(model).first(first_primitive));});
        reject([&]{CarTexture::decode(std::span(texture).first(0x8060+u16(texture,14)*512-1));});
        check(lods==120 && vertices==12379 && primitives==14457 && colors==270,"US car asset inventory changed");
        std::cout<<"PASS: "<<cars.pair_count()<<" real car asset pairs, "<<lods<<" LODs, "<<vertices<<" vertices, "<<primitives<<" primitives, "<<colors<<" color palettes; all 36 selectable cars and malformed bounds.\n";
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
