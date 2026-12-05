#include "race_assets.hpp"
#include "simulation_courses.hpp"
#include "generated/native/gtmain_scene_strides.h"
#include <algorithm>
#include <stdexcept>
extern "C" {
extern const char* native_race_car_codes[40];
extern const char* native_race_course_codes[8];
extern const char* native_race_hifi_codes[3];
extern const unsigned char native_car_counts[12];
}
namespace turismo {
RaceRequest resolve_simulation_time_trial(const SystemData& system,const CarDatabase& db,const CarSettings& car,unsigned course){
    if(course>=simulation_course_names.size())throw std::out_of_range("Simulation course selection");
    auto base=db.row(13,car[0]|((unsigned(car[1])&15)<<8));
    RaceRequest out;out.selection.mode=1;out.selection.course=course;out.selection.color=car[1]>>4;
    out.selection.gear=car[93];out.selection.handling=car[94];
    if(out.selection.gear>1 || out.selection.handling>1)throw std::invalid_argument("Invalid garage driving settings");
    out.car_code=std::string(reinterpret_cast<const char*>(base.data()),5);if(car[34]|car[35])out.car_code[4]='r';
    out.car_id=system.car_index(out.car_code);out.course_code=simulation_course_names[course];
    out.course_id=out.menu_course_id=system.course_index(out.course_code);
    return out;
}
RaceCarSpecification load_garage_car_specification(const CarDatabase& db,const RaceRequest& request,const CarSettings& settings){
    unsigned base=settings[0]|((unsigned(settings[1])&15)<<8);auto row=db.row(13,base);
    std::string code(reinterpret_cast<const char*>(row.data()),5);if(settings[34]|settings[35])code[4]='r';
    if(code!=request.car_code || (settings[1]>>4)!=request.selection.color)throw std::invalid_argument("Garage car does not match race model/paint");
    return {settings,db.specification(settings)};
}
RaceCarSpecification load_race_car_specification(const CarDatabase& db,const RaceRequest& request) {
    auto& selection=request.selection;
    if(selection.handling<0 || selection.handling>1 || selection.gear<0 || selection.gear>1 || selection.color<0 || selection.color>15)
        throw std::invalid_argument("Invalid car specification selection");
    // arcade_setup_race's six-byte record: id, color, zero, gear, drift.
    // load_arcade_player_car_gtmain selects group 2 only for drift handling.
    auto settings=db.settings(request.car_code,selection.handling?2:1);
    settings[1]|=std::uint8_t(selection.color<<4);
    settings[92]=0;settings[93]=std::uint8_t(selection.gear);settings[94]=std::uint8_t(selection.handling);
    return {settings,db.specification(settings)};
}
RaceRequest resolve_race(const SystemData& system,const ArcadeRaceSelection& selection) {
    if(selection.mode!=0 && selection.mode!=1 && selection.mode!=6)throw std::invalid_argument("Unsupported native race mode");
    if(selection.maker<0 || selection.maker>=10 || selection.model<0 || selection.model>=native_car_counts[selection.maker])throw std::out_of_range("Race car selection");
    if(selection.course<0 || selection.course>=(selection.mode==6?3:8))throw std::out_of_range("Race course selection");
    if(selection.difficulty<0 || selection.difficulty>2 || selection.color<0 || selection.handling<0 || selection.handling>1 || selection.gear<0 || selection.gear>1)throw std::invalid_argument("Invalid race settings");
    RaceRequest out;out.selection=selection;
    out.car_code=native_race_car_codes[selection.maker*4+selection.model];
    out.car_id=system.car_index(out.car_code);
    std::string course=(selection.mode==6?native_race_hifi_codes:native_race_course_codes)[selection.course];
    out.menu_course_id=system.course_index(course);
    out.course_code=selection.mode==6?course:"arcade_"+course;
    out.course_id=system.course_index(out.course_code);
    return out;
}
RaceCourseAssets::RaceCourseAssets(const std::filesystem::path& data,unsigned course_id) {
    fog=SystemData(data).course_fog(course_id);
    Archive archive(read_file(data/"COURSE.DAT"));
    if(course_id>=archive.entries().size()/2)throw std::out_of_range("Race course archive index");
    // course_load.c swaps the pair in its local descriptor: texture is
    // original entry 2*i, course geometry is original entry 2*i+1.
    textures=archive.extract(course_id*2);geometry=archive.extract(course_id*2+1);
    auto word=[&](std::size_t p){if(p>textures.size() || textures.size()-p<4)throw std::runtime_error("Truncated course texture table");return std::uint32_t(textures[p])|(std::uint32_t(textures[p+1])<<8)|(std::uint32_t(textures[p+2])<<16)|(std::uint32_t(textures[p+3])<<24);};
    auto count=word(0);
    if(count>(textures.size()-4)/20)throw std::runtime_error("Invalid course texture count");
    for(unsigned i=0;i<count;++i) {
        auto p=4+i*20;auto first=textures.begin()+p,last=first+16,zero=std::find(first,last,0);
        // TexEntry names occupy a fixed 16-byte field; a full-width name
        // need not have an in-field terminator. Keep a native owned string.
        auto offset=word(p+16);
        if(offset<4+count*20 || offset>=textures.size())throw std::runtime_error("Invalid course TIM offset");
        decode_tim(std::span(textures).subspan(offset));
        Texture texture{std::string(first,zero),offset};
        auto half=[&](std::size_t pos){return word(pos)&65535;};
        auto flags=word(offset+4),pixel=offset+8;
        if(flags&8) {
            texture.clut=(half(pixel+4)>>4)|(half(pixel+6)<<6);
            pixel+=word(pixel);
        }
        auto x=half(pixel+4),y=half(pixel+6),depth=flags&7;
        if(depth>2)throw std::runtime_error("Unsupported race texture depth");
        texture.page=(x>>6)|((y>>8)<<4)|(depth<<7);
        texture.u=(x&63)<<(2-depth);texture.v=y&255;
        texture_entries.push_back(std::move(texture));
    }
    if(geometry.size()<404)throw std::runtime_error("Truncated course geometry header");
    // Native offsets replace all in-place PS1 pointer fixups. These sections
    // follow course_header_fixup.c and course_blocks_fixup.c verbatim in order.
    auto need=[&](std::size_t at,std::size_t n){if(at>geometry.size() || n>geometry.size()-at)throw std::runtime_error("Truncated course geometry section");};
    auto half=[&](std::size_t at){need(at,2);return unsigned(geometry[at])|(unsigned(geometry[at+1])<<8);};
    auto value=[&](std::size_t at){return half(at)|(half(at+2)<<16);};
    gap_point_count=value(28);
    if(gap_point_count>7)throw std::runtime_error("Invalid course gap point count");
    for(unsigned i=0;i<8;++i)gap_points[i]=static_cast<std::int32_t>(value(32+i*4));
    for(unsigned i=0;i<3;++i)grid_origin[i]=static_cast<std::int32_t>(value(64+i*4));
    grid_angle=static_cast<std::int16_t>(half(76));
    for(unsigned i=0;i<16;++i)for(unsigned j=0;j<3;++j)grid_positions[i][j]=static_cast<std::int32_t>(value(80+i*12+j*4));
    std::size_t p=404;
    auto advance=[&](std::size_t n){need(p,n);p+=n;};
    auto items=[&](unsigned count,unsigned stride){if(count>(geometry.size()-p)/stride)throw std::runtime_error("Invalid course section count");advance(std::size_t(count)*stride);};
    for(unsigned group=0;group<33;++group) {
        object_lists[group]=p;auto count=value(p);advance(4);auto start=p;items(count,28);
        for(unsigned i=0;i<count;++i) {
            auto at=start+i*28;Object object;
            for(unsigned j=0;j<3;++j) {
                object.angles[j]=static_cast<std::int16_t>(half(at+j*2));
                object.scale[j]=static_cast<std::int16_t>(half(at+8+j*2));
                object.position[j]=static_cast<std::int32_t>(value(at+16+j*4));
            }
            object.model=static_cast<std::int16_t>(half(at+6));object.size=static_cast<std::int16_t>(half(at+14));
            objects[group].push_back(object);
        }
    }
    need(p,12);lap_length=static_cast<std::int32_t>(value(p));auto block_count=half(p+4),texture_count=half(p+6);advance(12+block_count*4);
    constexpr unsigned strides[8]={12,12,20,24,12,12,20,24};
    auto mesh=[&]{
        Mesh out;out.header=p;need(p,68);out.vertex_count=value(p+44);
        for(unsigned i=0;i<8;++i)out.counts[i]=half(p+48+i*2);
        auto tail_a=half(p+64),tail_b=half(p+66);advance(68);
        out.vertices=p;items(out.vertex_count,8);
        for(unsigned i=0;i<8;++i){out.primitives[i]=p;advance(std::size_t(out.counts[i])*strides[i]);}
        out.billboards=p;out.billboard_count=tail_a;advance(tail_a*16);
        out.flares=p;out.flare_count=tail_b;advance(tail_b*20);out.end=p;return out;
    };
    for(unsigned i=0;i<block_count;++i) {
        Block block;block.header=p;block.previous=half(p);block.next=half(p+2);advance(164);
        if((block.previous!=65535 && block.previous>=block_count)||(block.next!=65535 && block.next>=block_count))throw std::runtime_error("Invalid course block link");
        block.meshes[0]=mesh();block.meshes[1]=mesh();
        auto walls=value(p);advance(4);auto wall_start=p;items(walls,8);
        for(unsigned j=0;j<walls;++j){auto at=wall_start+j*8;
            Block::Wall wall{static_cast<std::uint16_t>(half(at)),static_cast<std::uint16_t>(half(at+2)),
                static_cast<std::int16_t>(half(at+4)),static_cast<std::int16_t>(half(at+6))};
            if(wall.from>=block.meshes[0].vertex_count || wall.to>=block.meshes[0].vertex_count)
                throw std::runtime_error("Invalid course wall vertex");
            block.walls.push_back(wall);
        }
        need(p,104);block.surface_grid=p;
        std::array<unsigned,16> surface_counts;
        for(unsigned j=0;j<16;++j)surface_counts[j]=half(p+8+j*2);
        if(half(p+4)>31 || half(p+6)>31)throw std::runtime_error("Invalid course surface grid shift");
        advance(104);
        constexpr unsigned surface_strides[]={12,12,20,24,12,12,20,24};
        for(unsigned cell=0;cell<16;++cell)for(unsigned j=0;j<surface_counts[cell];++j) {
            auto surface=value(p);unsigned type=(surface>>16)&7,index=surface&65535;
            if(index>=block.meshes[0].counts[type])throw std::runtime_error("Invalid course surface reference");
            block.surfaces[cell].push_back(block.meshes[0].primitives[type]+index*surface_strides[type]);
            advance(4);
        }
        auto visible=half(p);
        for(unsigned j=0;j<visible;++j){auto entry=half(p+2+j*2);if((entry&0x3fff)>=block_count)throw std::runtime_error("Invalid visible course block");block.visibility.push_back(static_cast<std::uint16_t>(entry));}
        advance(((visible|1)*2)+2);
        blocks.push_back(block);
    }
    road_materials=p;road_material_count=texture_count;
    advance(texture_count*32);auto tail_count=value(p);advance(4);items(tail_count,16);
    model_table=p;
    auto model_count=value(p);advance(4);items(model_count,4);
    for(unsigned i=0;i<model_count;++i) {
        auto levels=half(p);advance(4);std::vector<Lod> lods;
        for(unsigned j=0;j<levels;++j) {
            Lod lod;lod.distance=static_cast<std::int32_t>(value(p));lod.mesh_index=static_cast<std::int32_t>(value(p+4));
            auto d=std::int64_t(lod.distance>>14);lod.squared_distance=static_cast<std::uint32_t>(d*d);
            lods.push_back(lod);advance(8);
        }
        models.push_back(std::move(lods));
    }
    auto mesh_count=value(p);advance(4);items(mesh_count,4);
    // The source declares seven strides but reads eight. The authenticated
    // US GTMAIN data contains the contiguous eighth entry, 36 (GT4).
    for(unsigned i=0;i<mesh_count;++i) {
        Mesh out;out.header=p;need(p,88);out.vertex_count=half(p+44);
        for(unsigned j=0;j<8;++j)out.counts[j]=half(p+48+j*2);
        auto billboards=half(p+64),flares=half(p+66);advance(88);
        out.vertices=p;items(out.vertex_count,8);
        for(unsigned j=0;j<8;++j){out.primitives[j]=p;items(out.counts[j],native_scene_strides[j]);}
        out.billboards=p;out.billboard_count=billboards;items(billboards,28);
        out.flares=p;out.flare_count=flares;items(flares,20);out.end=p;scene_meshes.push_back(out);
        auto extra=value(p);advance(4);items(extra,16);
    }
    for(auto& lods:models)for(auto& lod:lods)
        if(lod.mesh_index<-1 || (lod.mesh_index>=0 && unsigned(lod.mesh_index)>=mesh_count))throw std::runtime_error("Invalid course model mesh index");
    for(auto& list:objects)for(auto& object:list)
        if(object.model<0 || unsigned(object.model)>=models.size())throw std::runtime_error("Invalid course object model");
    auto camera_count=half(p);camera_lap_period=half(p+2);advance(4);items(camera_count,4);
    auto path=[&]{auto type=half(p),points=half(p+2);advance(4);
        if(type>1)throw std::runtime_error("Invalid course camera path type");items(points,type==0?16:56);};
    for(unsigned i=0;i<camera_count;++i) {
        CameraEvent event;event.offset=p;event.type=half(p);
        switch(event.type) {
        case 0:advance(24);path();break;
        case 1:advance(40);break;
        case 2:advance(20);break;
        case 3:advance(28);path();break;
        default:throw std::runtime_error("Invalid course camera event type");
        }
        event.end=p;camera_events.push_back(event);
    }
    line_table=p;need(p,40);
    if(static_cast<std::int32_t>(value(p))<=0)throw std::runtime_error("Expected relative driving-line pointers");
    for(unsigned i=0;i<7;++i) {
        auto offset=value(line_table+8+i*4);if(!offset)continue;
        if(offset>geometry.size()-line_table)throw std::runtime_error("Invalid driving-line offset");
        p=line_table+offset;auto segments=value(p);advance(4);
        if(segments>(geometry.size()-p)/40)throw std::runtime_error("Invalid driving-line count");
        for(unsigned j=0;j<segments;++j) {
            LineSegment segment;for(unsigned k=0;k<10;++k)segment.words[k]=static_cast<std::int32_t>(value(p+k*4));
            driving_lines[i].push_back(segment);advance(40);
        }
    }
    mesh_cache=make_course_mesh_cache(*this);
}
void RaceCourseAssets::upload_textures(PrimitiveRenderer& renderer) const {
    for(auto& texture:texture_entries)renderer.upload_tim(std::span(textures).subspan(texture.offset));
}
}
