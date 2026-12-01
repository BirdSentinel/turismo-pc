/* GTMAIN physics/HUD .rdata table k_gtmain_steer_scale_table..end of steer-scale table (28 B, identical JP/US/EU). */

const int k_gtmain_yaw_spring_stiffness_tbl[7] = {
    0x3c000, 0x1e000, 0xa000, 0xa000, 0xa000, 0x5000, 0,
};
asm("\t.globl\tk_gtmain_yaw_damping_gain_tbl\nk_gtmain_yaw_damping_gain_tbl = k_gtmain_yaw_spring_stiffness_tbl + 12\n");
