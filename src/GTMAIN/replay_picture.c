void add_sprite_prim(int, int, int, int, int);
void add_tpage_prim(int, int);

void draw_replay_picture(int ot, int x, int y, int r, int g, int b)
{
    int rgb = (r & 0xff) | ((g & 0xff) << 8) | ((b & 0xff) << 16) | 0x01000000;
    add_sprite_prim(ot, (x & 0xffff) | (y << 16), 0x3ff00000, 0x00f00100, rgb);
    add_tpage_prim(ot, 684);
    add_sprite_prim(ot, ((x + 256) & 0xffff) | (y << 16), 0x3ff00000, 0x00f00040, rgb);
    add_tpage_prim(ot, 686);
}

#if !defined(VERSION_US) && !defined(VERSION_EU)
const unsigned int zero_word = 0; /* 4 bytes; nothing reads it */
const char grand_valley_distance[8] = "4.960km";
const char special_route5_distance[8] = "3.776km";
const char deep_forest_distance[8] = "3.580km";
const char autumn_ring_distance[8] = "2.950km";
const char clubman_route5_distance[8] = "2.466km";
const char grand_valley_east_distance[8] = "3.025km";
const char trial_mountain_distance[8] = "3.979km";
const char high_speed_ring_distance[8] = "3.100km";
const char special_route11_distance[8] = "4.894km";
#endif
