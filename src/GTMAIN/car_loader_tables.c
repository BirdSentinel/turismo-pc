/* GTMAIN car setup table k_gtmain_car_vram_tex_slots..end of car-loader table block (40 B, identical JP/US/EU). */

const unsigned short k_gtmain_car_vram_tex_slots[6] = { 7, 8, 9, 23, 24, 25 };
asm("\t.globl\tk_gtmain_car_vram_tex_slots_sub\nk_gtmain_car_vram_tex_slots_sub = k_gtmain_car_vram_tex_slots + 2\n");

const unsigned short k_gtmain_car_vram_clut_coords[14] = {
    0x4014, 0x5014, 0x6014, 0x7014, 0x4018, 0x5018, 0x6018, 0x7018,
    0x001c, 0x0020, 0x0024, 0x401c, 0x4020, 0x4024,
};
asm("\t.globl\tk_gtmain_car_vram_clut_coords_sub\nk_gtmain_car_vram_clut_coords_sub = k_gtmain_car_vram_clut_coords + 2\n");
