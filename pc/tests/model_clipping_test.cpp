#include "model_renderer.hpp"
#include "polygon_clip.hpp"
#include <iostream>
#include <stdexcept>
using namespace turismo;
void check(bool good,const char* why){if(!good)throw std::runtime_error(why);}
unsigned xy(int x,int y){return (unsigned(x)&65535)|(unsigned(y)<<16);}
int main(){try{
    check(polygon_clip_weight(40,-40)==2048,"Half-edge reciprocal weight");
    check(polygon_clip_weight(1,-2)==1365,"Third-edge reciprocal truncation");
    check(polygon_clip_weight(2,-1)==2730,"Two-thirds reciprocal truncation");
    check(polygon_clip_weight(20000,-20000)==8191,"Signed-short depth overflow policy");
    check(polygon_clip_mix(0,63,2048)==31,"UV interpolation must floor half texels");
    check((polygon_clip_mix(64,8128,2048)>>7)==32,"Q7 texel centres must survive clipping before conversion to bytes");
    check(polygon_clip_mix(-1,0,2048)==-1,"Negative position rounding");
    check(polygon_clip_mix(32767,-32768,8191)==-32768,"Intersection IR saturation");
    check(polygon_clip_color(255,0,100,80)==1,"Clipped color must use post-projection cue");
    check(polygon_clip_color(0,255,100,80)==253,"Clipped color negative delta rounding");
    check(polygon_clip_color(128,0,100,80)==0 && polygon_clip_color(0,128,100,80)==127,"Clipped color byte quantization");
    check(polygon_clip_color(255,0,100,400)==0 && polygon_clip_color(0,255,100,400)==254,"Clipped color depth dependence");
    // Both normalized render paths must use the original integer edge
    // coordinates and UVs. Compare the entire image to explicit GPU packets.
    for(bool scene:{false,true}){
        PrimitiveRenderer actual,expected;
        std::vector<std::uint16_t> texture(64*64);
        for(unsigned y=0;y<64;++y)for(unsigned x=0;x<64;++x)texture[y*64+x]=1+x%31|((y%32)<<5);
        for(auto* gpu:{&actual,&expected}){gpu->upload(704,0,64,64,texture);const std::uint32_t clip=0xe4000000u|319|(239<<10);gpu->submit({&clip,1});}
        CarModelLod mesh;mesh.vertices={{-40,-40,40,0},{40,40,120,0},{-40,40,120,0}};
        ModelPrimitive p;p.group=4;p.vertex_count=3;p.vertices={0,1,2,0};p.words[3]=0x808080;
        p.texture_override=true;p.texture_page=0x10b;p.words[4]=0;p.words[5]=63|(63<<8);p.words[6]=63<<8;mesh.primitives={p};
        ModelView view;view.focal=100;view.near_z=80;view.scene_projection=scene;view.road_projection=!scene;
        auto stats=draw_model_body(actual,mesh,view);check(stats.triangles==2 && stats.near_clipped==1,"Normalized near clipping topology");
        const unsigned positions[]={xy(160,120),xy(193,86),xy(110,120),xy(126,86)};
        // Original clip_poly_ft inputs are Q7 texel centres: 64 and 8128.
        // Their midpoint is 4096, which becomes texel 32 after >>7.
        const unsigned coords[]={32|(32<<8),63|(63<<8),32<<8,63<<8};
        for(auto tri:std::array<std::array<unsigned,3>,2>{{{0,1,2},{1,2,3}}}){
            std::vector<std::uint32_t> packet{0x24808080};
            for(unsigned k=0;k<3;++k){packet.push_back(positions[tri[k]]);packet.push_back(coords[tri[k]]|(k==1?0x010b0000u:0));}
            expected.submit(packet);
        }
        check(actual.read_display(0,0,320,240).pixels==expected.read_display(0,0,320,240).pixels,"Normalized position/UV clipping differs from explicit packet reference");
    }
    for(bool scene:{false,true}){
        PrimitiveRenderer actual,expected;
        const std::uint32_t clip=0xe4000000u|319|(239<<10);actual.submit({&clip,1});expected.submit({&clip,1});
        CarModelLod mesh;mesh.vertices={{-10000,-10000,10000,0},{10000,-10000,10000,0},{0,10000,10000,0}};
        ModelPrimitive p;p.group=0;p.vertex_count=3;p.vertices={0,1,2,0};p.words[3]=0x808080;mesh.primitives={p};
        ModelView view;view.focal=100;view.translation[2]=30000;view.scene_projection=scene;view.road_projection=!scene;
        check(draw_model_body(actual,mesh,view).triangles==1,"Unclipped distant triangle rejected");
        std::vector<std::uint32_t> packet{0x20808080};
        for(const auto& v:mesh.vertices)packet.push_back(project_sky_vertex(v.x,-v.y,40000,100,160,120).xy);
        expected.submit(packet);
        check(actual.read_display(0,0,320,240).pixels==expected.read_display(0,0,320,240).pixels,"Direct packets incorrectly narrowed SZ to signed clipping depth");
    }
    for(bool scene:{false,true})for(unsigned group:{1u,5u}){
        PrimitiveRenderer actual,expected;std::vector<std::uint16_t> texture(65*65);
        for(unsigned y=0;y<65;++y)for(unsigned x=0;x<65;++x)texture[y*65+x]=1+x%31|((y%32)<<5);
        for(auto* gpu:{&actual,&expected}){gpu->upload(704,0,65,65,texture);const std::uint32_t clip=0xe4000000u|319|(239<<10);gpu->submit({&clip,1});}
        CarModelLod mesh;mesh.vertices={{-200,-100,100,0},{200,-100,100,0},{200,100,100,0},{-200,100,100,0}};
        ModelPrimitive p;p.group=group;p.vertex_count=4;p.vertices={0,1,2,3};p.words[3]=0x808080;
        p.texture_override=true;p.texture_page=0x10b;p.words[4]=0;p.words[5]=64;p.words[6]=(64u<<24)|(64u<<8)|64;mesh.primitives={p};
        ModelView view;view.focal=100;view.scene_projection=scene;view.road_projection=!scene;
        view.clip_planes={{{4096,0,4096},{-4096,0,4096},{0,-4096,2048},{0,4096,2048}}};
        auto stats=draw_model_body(actual,mesh,view);check(stats.triangles==2 && !stats.near_clipped,"Normalized four-plane topology");
        // Left/top cuts use weight 3072. The following right/bottom cuts
        // use 2730, not an exact 2/3: x=99, downward y=49. UVs retain
        // Q7 centres between cuts, so the final right edge is texel 48.
        // These explicit packets detect both float interpolation and using
        // upward-Y rounding, without calling the clipping helpers.
        const unsigned positions[]={xy(259,169),xy(259,70),xy(60,169),xy(60,70)};
        const unsigned coords[]={48|(16<<8),48|(48<<8),16|(16<<8),16|(48<<8)};
        std::vector<std::uint32_t> packet{group==5?0x2c808080u:0x28808080u};
        for(unsigned k=0;k<4;++k){packet.push_back(positions[k]);if(group==5)packet.push_back(coords[k]|(k==1?0x010b0000u:0));}
        expected.submit(packet);
        check(actual.read_display(0,0,320,240).pixels==expected.read_display(0,0,320,240).pixels,"Sequential side-plane position/UV rounding differs from original packets");
    }
    for(bool scene:{false,true}){
        PrimitiveRenderer actual,expected;
        const std::uint32_t clip=0xe4000000u|319|(239<<10);actual.submit({&clip,1});expected.submit({&clip,1});
        CarModelLod mesh;mesh.vertices={{-40,-40,40,0},{-120,40,120,0},{40,40,120,0}};
        ModelPrimitive p;p.group=0;p.vertex_count=3;p.vertices={0,1,2,0};p.words[3]=0x808080;mesh.primitives={p};
        ModelView view;view.focal=100;view.near_z=81;view.scene_projection=scene;view.road_projection=!scene;
        view.clip_planes[0]={4096,0,4096};
        draw_model_body(actual,mesh,view);
        // All original vertices satisfy x+z>=0. The near cut's weight 1996
        // rounds the first intersection to x=-82,z=81. Original outcodes
        // did not request the left plane, so this one-unit excess survives.
        const int points[][3]={{-82,2,81},{-120,40,120},{1,2,81},{40,40,120}};
        std::vector<std::uint32_t> packet{0x28808080};
        for(const auto& v:points)packet.push_back(project_sky_vertex(v[0],-v[1],v[2],100,160,120).xy);
        expected.submit(packet);
        check(actual.read_display(0,0,320,240).pixels==expected.read_display(0,0,320,240).pixels,"Clipping added a plane absent from original vertex outcodes");
    }
    for(bool scene:{false,true})for(unsigned group:{2u,6u}){
        PrimitiveRenderer actual,expected;std::vector<std::uint16_t> texture(64*64);
        for(unsigned y=0;y<64;++y)for(unsigned x=0;x<64;++x)texture[y*64+x]=1+x%31|((y%32)<<5)|(((x+y)%32)<<10);
        for(auto* gpu:{&actual,&expected}){gpu->upload(704,0,64,64,texture);const std::uint32_t clip=0xe4000000u|319|(239<<10);gpu->submit({&clip,1});}
        CarModelLod mesh;mesh.vertices={{-40,-40,40,0},{40,40,120,0},{-40,40,120,0}};
        ModelPrimitive p;p.group=group;p.vertex_count=3;p.vertices={0,1,2,0};p.words[3]=0x00000080;
        p.texture_override=true;p.texture_page=0x10b;p.words[4]=0;p.words[5]=63|(63<<8);p.words[6]=63<<8;
        unsigned extra=group==6?7:4;p.words[extra]=0x00008000;p.words[extra+1]=0x00800000;mesh.primitives={p};
        ModelView view;view.focal=100;view.near_z=80;view.scene_projection=scene;view.road_projection=!scene;
        check(draw_model_body(actual,mesh,view).triangles==2,"Normalized Gouraud clipping topology");
        const unsigned positions[]={xy(160,120),xy(193,86),xy(110,120),xy(126,86)};
        const unsigned coords[]={32|(32<<8),63|(63<<8),32<<8,63<<8};
        // Intersection RTPS sets cue=20, replacing edge weight 2048.
        // Outside red 128 falls to 127; inside green/blue 128 rounds to 0.
        const unsigned colors[]={0x7f,0x8000,0x7f,0x800000};
        std::vector<std::uint32_t> packet;
        for(unsigned k=0;k<4;++k){packet.push_back(colors[k]|(k==0?(group==6?0x3c000000u:0x38000000u):0));packet.push_back(positions[k]);if(group==6)packet.push_back(coords[k]|(k==1?0x010b0000u:0));}
        expected.submit(packet);
        check(actual.read_display(0,0,320,240).pixels==expected.read_display(0,0,320,240).pixels,"Gouraud intersection color differs from original RTPS/DPCS staging");
    }
    // Two near-plane crossings yield a four-vertex perimeter, not four
    // triangles formed by clipping the quad's original internal diagonal.
    for(unsigned group=0;group<8;++group)for(bool on_plane:{false,true}){
        bool quad=group&1;if(!quad && on_plane)continue;
        PrimitiveRenderer actual,expected;
        std::vector<std::uint16_t> texture(64*64);for(unsigned y=0;y<64;++y)for(unsigned x=0;x<64;++x)texture[y*64+x]=1+(x%31)|((y%32)<<5)|(((x+y)%32)<<10);
        actual.upload(704,0,64,64,texture);expected.upload(704,0,64,64,texture);
        const std::uint32_t clip=0xe4000000u|319|(239<<10);actual.submit({&clip,1});expected.submit({&clip,1});
        CarModelLod mesh;mesh.vertices={{-40,-40,40,0},{40,short(on_plane?0:-40),short(on_plane?80:40),0},{40,40,120,0},{-40,40,120,0}};
        if(!quad)mesh.vertices={{-40,-40,40,0},{40,40,120,0},{-40,40,120,0}};
        ModelPrimitive p;p.group=group;p.vertex_count=quad?4:3;p.vertices={0,1,2,3};p.words[3]=0x00000080;
        p.texture_override=true;p.texture_page=0x10b;p.words[4]=0;p.words[5]=63;p.words[6]=(63u<<24)|(63u<<8)|63;
        if(!quad){p.words[5]=63|(63<<8);p.words[6]=63<<8;}
        unsigned extra=group&4?7:4;if(group&2){p.words[extra]=0x00008000;p.words[extra+1]=0x00800000;p.words[extra+2]=0x00808080;}
        mesh.primitives={p};ModelView view;view.focal=100;view.near_z=80;
        auto stats=draw_model_body(actual,mesh,view);check(stats.near_clipped==1 && stats.triangles==2,"Quad was split before clipping, or duplicated an on-plane vertex");
        // Original clip_poly packet vertex order: first, next, last, before-last.
        // Explicit projection/attributes for right intersection, upper right,
        // left intersection, upper left; no model clipping code is reused.
        unsigned positions[]={xy(210,120),xy(193,86),xy(110,120),xy(126,86)};
        unsigned colors[]={on_plane?0x00008000u:0x00404000u,0x00800000,0x00404080,0x00808080};
        unsigned coords[]={63u|((on_plane?0u:32u)<<8),63u|(63u<<8),32u<<8,63u<<8};
        if(!quad){positions[0]=xy(160,120);colors[0]=0x00004040;colors[1]=0x00008000;colors[2]=0x00400040;colors[3]=0x00800000;coords[0]=32|(32<<8);}
        const unsigned triangles[][3]={{0,1,2},{1,2,3}}; // forward order inside one original OT entry
        for(auto& triangle:triangles){std::vector<std::uint32_t> packet;
            unsigned code=0x20000000u|((group&4)?0x04000000u:0)|((group&2)?0x10000000u:0);
            for(unsigned k=0;k<3;++k){auto index=triangle[k];if(k==0 || (group&2))packet.push_back(((group&2)?colors[index]:0x80)|(k==0?code:0));packet.push_back(positions[index]);
                if(group&4)packet.push_back(coords[index]|(k==1?0x010b0000u:0));}
            expected.submit(packet);
        }
        check(actual.read_display(0,0,320,240).pixels==expected.read_display(0,0,320,240).pixels,"Clipped polygon packet diagonal, UV/color interpolation or boundary differs");
    }
    // Intersections on a triangle's existing edge/point must not produce
    // degenerate packets; one-inside and one-outside quad cases retain the
    // original triangle and pentagon topologies respectively.
    for(auto depths:std::array<std::array<short,4>,5>{{{40,120,120,120},{120,40,40,40},{40,40,40,40},{80,40,40,40},{80,80,40,40}}}){
        PrimitiveRenderer renderer;CarModelLod mesh;mesh.vertices={{-40,-40,depths[0],0},{40,-40,depths[1],0},{40,40,depths[2],0},{-40,40,depths[3],0}};
        ModelPrimitive p;p.group=1;p.vertex_count=4;p.vertices={0,1,2,3};p.words[3]=0xffffff;mesh.primitives={p};ModelView view;view.near_z=80;view.focal=100;
        auto stats=draw_model_body(renderer,mesh,view);unsigned expected=depths[0]==120?1:depths[1]==120?3:0;
        check(stats.triangles==expected,"Near-plane polygon cardinality/degenerate endpoint handling");
    }
    unsigned order_sensitive=0;
    for(unsigned group:{1u,3u,5u,7u})for(unsigned blend=0;blend<4;++blend){
        PrimitiveRenderer actual,expected,reversed;
        unsigned page=0x10b|(blend<<5);
        std::vector<std::uint16_t> texture(64*64);for(unsigned y=0;y<64;++y)for(unsigned x=0;x<64;++x)texture[y*64+x]=0x8000|(1+x%31)|((y%32)<<5)|(((x+y)%32)<<10);
        for(auto* renderer:{&actual,&expected,&reversed}){
            renderer->upload(704,0,64,64,texture);
            const std::uint32_t setup[]={0xe1000000u|(blend<<5),0xe4000000u|319|(239<<10),0x60606060u,0,320|(240<<16)};renderer->submit(setup);
        }
        // A concave quad has overlapping GPU halves. Average blending and
        // unequal vertex colors make a reversed internal draw order observable.
        CarModelLod mesh;mesh.vertices={{-40,-40,100,0},{40,-40,100,0},{-20,-20,100,0},{-40,40,100,0}};
        ModelPrimitive p;p.group=group;p.vertex_count=4;p.vertices={0,1,2,3};p.words[3]=0x02000080;
        p.texture_override=true;p.texture_page=page;p.words[4]=0;p.words[5]=63;p.words[6]=(63u<<24)|(63u<<8)|63;
        unsigned extra=group&4?7:4;if(group&2){p.words[extra]=0x00008000;p.words[extra+1]=0x00800000;p.words[extra+2]=0x00808080;}
        mesh.primitives={p};ModelView view;view.focal=100;draw_model_body(actual,mesh,view);
        const unsigned positions[]={xy(120,160),xy(200,160),xy(120,80),xy(140,140)};
        const unsigned colors[]={0x80,0x8000,0x808080,0x800000};const unsigned coords[]={0,63,63<<8,63|(63<<8)};
        std::vector<std::uint32_t> packet;unsigned code=0x2a000000u|((group&4)?0x04000000u:0)|((group&2)?0x10000000u:0);
        for(unsigned k=0;k<4;++k){if(k==0 || (group&2))packet.push_back(((group&2)?colors[k]:0x80)|(k==0?code:0));packet.push_back(positions[k]);if(group&4)packet.push_back(coords[k]|(k==1?page<<16:0));}
        expected.submit(packet);
        for(auto triangle:std::array<std::array<unsigned,3>,2>{{{1,2,3},{0,1,2}}}){packet.clear();
            for(unsigned k=0;k<3;++k){auto i=triangle[k];if(k==0 || (group&2))packet.push_back(((group&2)?colors[i]:0x80)|(k==0?(code&~0x08000000u):0));packet.push_back(positions[i]);if(group&4)packet.push_back(coords[i]|(k==1?page<<16:0));}reversed.submit(packet);
        }
        auto reference=expected.read_display(0,0,320,240).pixels;
        check(actual.read_display(0,0,320,240).pixels==reference,"Native quad internal packet order differs from direct GPU quad");
        order_sensitive+=reversed.read_display(0,0,320,240).pixels!=reference;
    }
    check(order_sensitive>0,"Packet-order fixture cannot detect reversed triangles");
    for(unsigned group:{1u,3u,5u,7u}){
        PrimitiveRenderer actual,expected;std::vector<std::uint16_t> texture(65*65);
        for(unsigned y=0;y<65;++y)for(unsigned x=0;x<65;++x)texture[y*65+x]=1+x%31|((y%32)<<5);
        for(auto* gpu:{&actual,&expected}){gpu->upload(704,0,65,65,texture);const std::uint32_t clip=0xe4000000u|319|(239<<10);gpu->submit({&clip,1});}
        CarModelLod mesh;mesh.vertices={{-200,-100,100,0},{200,-100,100,0},{200,100,100,0},{-200,100,100,0}};
        ModelPrimitive p;p.group=group;p.vertex_count=4;p.vertices={0,1,2,3};p.words[3]=(group&2)?0:0x808080;
        p.texture_override=true;p.texture_page=0x10b;p.words[4]=0;p.words[5]=64;p.words[6]=(64u<<24)|(64u<<8)|64;
        unsigned extra=group&4?7:4;if(group&2){p.words[extra]=128;p.words[extra+1]=0x8080;p.words[extra+2]=0x8000;}mesh.primitives={p};
        ModelView view;view.focal=100;view.clip_planes={{{4096,0,4096},{-4096,0,4096},{0,-4096,2048},{0,4096,2048}}};
        auto stats=draw_model_body(actual,mesh,view);check(stats.triangles==2 && stats.near_clipped==0,"Side-frustum polygon topology");
        // All four side planes trim a constant-depth rectangle to x=+-100,
        // y=+-50. The resulting attributes are exact quarter interpolations.
        unsigned positions[]={xy(260,170),xy(260,70),xy(60,170),xy(60,70)};
        unsigned colors[]={0x2060,0x6060,0x2020,0x6020},coords[]={48|(16<<8),48|(48<<8),16|(16<<8),16|(48<<8)};
        unsigned code=0x28000000u|((group&4)?0x04000000u:0)|((group&2)?0x10000000u:0);std::vector<std::uint32_t> packet;
        for(unsigned i=0;i<4;++i){if(!i || (group&2))packet.push_back(((group&2)?colors[i]:0x808080)|(i?0:code));packet.push_back(positions[i]);if(group&4)packet.push_back(coords[i]|(i==1?0x010b0000u:0));}expected.submit(packet);
        check(actual.read_display(0,0,320,240).pixels==expected.read_display(0,0,320,240).pixels,"Four side planes did not preserve original clipping order/attributes");
        for(auto translation:std::array<LongVector,4>{{{-1000,0,0},{1000,0,0},{0,1000,0},{0,-1000,0}}}){view.translation=translation;check(draw_model_body(actual,mesh,view).triangles==0,"Wholly outside side plane emitted geometry");}
    }
    std::cout<<"PASS: whole-quad near clipping, original front/back packet diagonal, flat/Gouraud/textured variants and on-plane endpoint handling\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
