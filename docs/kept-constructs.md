# Constructs the original's bytes need

The original's code has constructs that plain C would not write. Each one below is in the source
because the original's bytes need it: written in its plain form, it compiles to different code. The
first list says what each is and why; the second keeps the few where the cause, or whether the
authors wrote it so, is not established.

242 constructs in 156 routines: 177 whose cause is established and 65 whose cause is not.

## What the original has, and why

The original's frame keeps room for a local that no instruction touches: the source declares the local and does not use it. (16)

- `src/BOOT/region_screen.c`, `show_region_screen`: `int unused[4];`
  GCC 2.7.2 assigns the unused four-word automatic array a stack slot during RTL expansion without emitting body instructions, giving the empty US stub its original 16-byte stack frame.
- `src/GTMAIN/camera_build_horiz_planes.c`, `camera_build_horiz_planes`: `int pad[6];`
  GCC 2.7.2 assigns the unused six-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra 24 bytes of stack frame.
- `src/GTMAIN/camera_build_vert_planes.c`, `camera_build_vert_planes`: `int pad[6];`
  GCC 2.7.2 assigns the unused six-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra 24 bytes of stack frame.
- `src/GTMAIN/car_grid_place.c`, `place_car_on_grid`: `volatile int t;`
  An unused volatile integer local reserves the original 4-byte stack frame slot at sp+16 without emitting code.
- `src/GTMAIN/course_fog_lut.c`, `build_course_fog_lut`: `char unused[8];`
  GCC allocates the unused automatic array during expand and rounds the local area to eight bytes.
- `src/GTMAIN/engine_torque_curve.c`, `engine_sample_dyno`: `int unused[2];`
  Nothing reads it; without it the frame is 8 bytes smaller.
- `src/GTMAIN/meter_point_rotate.c`, `rotate_meter_point`: `short v[2];`
  Casting the multiplier to short in the product forces a distinct temporary operand so the compiler does not swap commutative operands before instruction combining drops the sign-extension shifts.
- `src/GTMAIN/setup_gear_ratios.c`, `setup_load_gear_ratios`: `int pad[2];`
  GCC 2.7.2 reserves a frame slot for the existing unused aggregate local; it remains a frame-layout stand-in pending recovery of the original locals.
- `src/GTMAIN/setup_row_gears_draw.c`, `setup_row_gears_draw`: `SetupRowBounds unused;`
  GCC allocates the unused local aggregate during declaration expansion without emitting instructions for it; removing it gives an 88-byte frame instead of 96.
- `src/GTMENU/garage_pack_ids.c`, `garage_pack_car_ids`: `v1 = garage_car_count();`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTOS/car_code_index.c`, `car_code_index`: `int frame_slot[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTOS/car_code_index_eu.c`, `car_code_index`: `int stack_slot[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTOS/course_and_machine_eu.c`, `course_index`: `int stack_slot[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTOS/course_index.c`, `course_index`: `int stack_slots[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTOS/part_mask.c`, `part_mask`: `char scratch[8];`
  With the landed guarded cursor loop and no scratch array, the default recipe matches every body instruction; only the 56-byte frame adjustment and save/restore offsets differ from the original 64-byte frame.
- `src/GTOS/tune_group_refresh_labels.c`, `tune_group_refresh_labels`: `char scratch[8];`
  GCC 2.7.2 assigns an unused eight-byte automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.

Both arms of a test are the same statements: the compiler keeps one copy of them and the test before it. (3)

- `src/GTMAIN/car_drivetrain.c`, `car_calc_drivetrain`: `car->flag_f = 0;`
  Keeping both identical lateral-acceleration arms preserves the original branch layout and register schedule in GCC 2.7.2 where collapsing the test alters the emitted instructions.
- `src/GTMAIN/car_proximity.c`, `car_update_proximity`: `if (dy < dz) { dist = dx + ((dy + dz) >> 2); if (dist > 0x64000) return 0; } else { dist = dx + ((dy + dz) >> 2); if (dist > 0x64000) return 0; }`
  An extra assignment keeps the distance temporary from looking single-set to the first instruction scheduler so the large constant load is not hoisted to the top of the block.
- `src/GTMENU/menu_font_draw_amount_char.c`, `menu_font_draw_amount_char`: `if (mode == 0) { if (ch == ',') advance = 10; else advance = font->height - 2; } else { if (ch == ',') advance = 10; else advance = font->height - 2; }`
  Keeping both identical branches on mode == 0 preserves the original font-identifier load and branch layout that GCC 2.7.2 at -O1 does not collapse across separate nested conditionals.

One source serves every build: a construct that compiles to nothing in one build does work in another. (20)

- `src/GTMAIN/draw_license_test_records.c`, `draw_license_test_records`: `int half;`; `int indent;`
  The layout temporaries indent and half are referenced in another regional build arm of this shared routine.
- `src/GTMAIN/font_render_string.c`, `font_render_string`: `register int c __asm__("$6");`; `register int idx __asm__("$2");`; `register int kern __asm__("$3");`; `register int next __asm__("$4");`; `register unsigned int *row __asm__("$3");`; `register unsigned int *row __asm__("$4");`; `register unsigned int ep __asm__("$2") = ((unsigned int)idx << 2)`; `register unsigned int idx __asm__("$2");`; `register unsigned int val __asm__("$3");`; `register unsigned int val __asm__("$4");`; `register unsigned int w1 __asm__("$7") = glyphs[c].w1;`
  Explicit placement of glyphs and idx preserves the loop output across all regional editions.
- `src/GTMAIN/prize_and_champion_screens.c`, `prize_result_init`: `char *title;`
  Empty tied inline-assembly barriers on the menu and Western title pointers prevent address folding from collapsing a base-plus-offset load into a direct symbol address.
- `src/GTOS/title_load_graphics.c`, `title_load_graphics`: `int v17;`; `int v18;`; `int v4;`; `int v5;`; `int v6;`; `int v8;`
  The local variables v4 through v18 are referenced across regional preprocessor branches of this shared routine.

A loop that runs once: its body alone compiles otherwise, so the original's source had the loop around it. (1)

- `src/GTMAIN/engine_torque_curve.c`, `engine_sample_dyno`: `do { raw_power = product >> 12; power = ((long long)raw_power << 12) / 2864; power = power * 1000 / 1014; if (out->rpm[i] == rpm) { out->power[i] = power; out->`
  Keeping the pad array and single-pass power loop preserves the original layout and order.

A jump the original takes where every loop and conditional tried compiles differently. (1)

- `src/GTOS/clear_info_course_card.c`, `clear_info_draw_course_card`: `goto nextColumn;`
  A single-iteration do-while wrapper around the column loop keeps loop-weighting active for register allocation while preventing the loop optimizer from hoisting per-column fade and sprite base calculations.

A statement or declaration that leaves no instruction of its own but decides which registers hold the routine's values or the order of its instructions. (58)

- `src/BOOT/exec_image.c`, `exec_image`: `register int (*bios)() __asm__("$10");`
  Pinning the PlayStation BIOS A0 Exec trampoline pointer to $10 ($t2) keeps the stack-resident indirect call from colliding with the $9 ($t1) BIOS function selector or being assigned another caller-saved register by GCC 2.7.2 local-alloc.
- `src/GTEND/psx_exe_exec_trampoline.c`, `psx_exe_exec_trampoline`: `register int (*bios)() __asm__("$10");`
  Pinning the PlayStation BIOS A0 Exec trampoline pointer to $10 ($t2) keeps the stack-resident indirect call from colliding with the $9 ($t1) BIOS function selector or being assigned another caller-saved register by GCC 2.7.2 local-alloc.
- `src/GTMAIN/course_block_matrix.c`, `setup_course_block_matrix`: `volatile long *lt;`
  Qualifying the translation pointer as volatile prevents GCC 2.7.2 sched2 from hoisting loads across preceding GTE coprocessor instructions, while the tied, volatile, and dead-input empty asm barriers preserve the original sched2 instruction order and local-alloc register weights.
- `src/GTMAIN/exec_psx_buffer.c`, `exec_psx_buffer`: `register int (*bios)() __asm__("$10");`
  Pinning the PlayStation BIOS A0 Exec trampoline pointer to $10 ($t2) keeps the stack-resident indirect call from colliding with the $9 ($t1) BIOS function selector or being assigned another caller-saved register by GCC 2.7.2 local-alloc.
- `src/GTMAIN/font_render_string.c`, `font_render_string`: `register GlyphPair *glyphs __asm__("$12");`; `register int kern __asm__("$4");`; `register int shift __asm__("$3");`; `register int shift __asm__("$4");`; `register int x1 __asm__("$3");`; `register int x1 __asm__("$4");`; `register unsigned int **kerns __asm__("$11");`; `register unsigned int adv __asm__("$2");` (2 places); `register unsigned int color __asm__("$10");`; `register unsigned int hdr __asm__("$13") = 0x04000000;`; `register unsigned int off __asm__("$3") = c << 2;`; `register unsigned int off __asm__("$4") = c << 2;`; `register unsigned int ot_next __asm__("$3");`; `register unsigned short tpage __asm__("$9");`
  Explicit placement of glyphs and idx preserves the loop output across all regional editions.
- `src/GTMAIN/render_shadow_mesh.c`, `render_shadow_mesh`: `register RenderCtx *ca0 __asm__("$4") = p1;`; `register int cy0 __asm__("$2") = ctx->cam_pos[1];`; `register int neg __asm__("$2") = -exp;`; `register int nquads __asm__("$5") = mesh->num_quads;`; `register int opz __asm__("$2") = opz1 & opz2;`; `register int sz1 __asm__("$2");`; `register unsigned int *ot_e __asm__("$4");`; `register unsigned int qcol __asm__("$17") = 0x28000000;`; `register unsigned int qtag __asm__("$19") = 0x05000000;`
  Explicit register bindings on lx0, cy0, nquads, and the other shadow rasterizer temporaries hold them in their original registers across geometry coprocessor waits.
- `src/GTMAIN/tim_upload_image.c`, `tim_upload_image`: `tim_upload_block((char *)tim + 8, pos, -1);`
  Pinning the local temporaries to explicit registers preserves the retail register assignment; removing the register pins produces the same instruction sequence with renamed registers.
- `src/GTMENU/camera_build_horiz_planes.c`, `camera_build_horiz_planes`: `register int a __asm__("$6") = a0->x0;`; `register int b __asm__("$18") = a0->x1;`; `register int vx __asm__("$6") = v.x;`; `register int vx2 __asm__("$18") = v.x;`; `register unsigned int hi __asm__("$3") = h << 16;`; `register unsigned int lo __asm__("$2") = a & 0xffff;`
  Explicit register bindings lock the frustum-plane temporaries around vec2_normalize_q12 to the original MIPS registers where GCC 2.7.2 local-alloc and global-alloc otherwise select different registers.
- `src/GTMENU/camera_build_vert_planes.c`, `camera_build_vert_planes`: `register int a __asm__("$6") = a0->y0;`; `register int b __asm__("$18") = a0->y1;`; `register int vx __asm__("$6") = v.x;`; `register int vx2 __asm__("$18") = v.x;`; `register unsigned int hi __asm__("$3") = h << 16;`; `register unsigned int lo __asm__("$2") = a & 0xffff;`
  Explicit register bindings lock the frustum-plane temporaries around vec2_normalize_q12 to the original MIPS registers where GCC 2.7.2 local-alloc and global-alloc otherwise select different registers.
- `src/GTMENU/carinfo_more_open_jp.c`, `carinfo_more_open_jp`: `volatile int *handler = &g_gtmenu_active_event_handler;`
  Routing the event-handler update through a volatile int pointer stops GCC 2.7.2 CSE from folding the access into separate %hi/%lo symbol references and changing the store sequence.
- `src/GTMENU/exec_overlay_stub.c`, `exec_overlay_stub`: `register int (*bios)() __asm__("$10");`
  Pinning the PlayStation BIOS A0 Exec trampoline pointer to $10 ($t2) keeps the stack-resident indirect call from colliding with the $9 ($t1) BIOS function selector or being assigned another caller-saved register by GCC 2.7.2 local-alloc.
- `src/GTMENU/gte_load_rot_mat_neg_y.c`, `gte_load_rot_mat_neg_y`: `register unsigned int w1 __asm__("$3") = a0[1];`
  Pinning the matrix word temporaries to $3 through $5 with tied barriers preserves the original GTE rotation-matrix loader register assignment and middle-row negation sequence, which GCC 2.7.2 local-alloc and combine otherwise reassign or fold across ctc2.
- `src/GTMENU/init_kanji_vram_cache.c`, `init_kanji_vram_cache`: `register KanjiVramCacheBuf *tb __asm__("$6");`
  Pinning the texture buffer pointer to an explicit register preserves the retail register assignment; removing the register pin produces the same instruction sequence with renamed registers.
- `src/GTMENU/wheel_transform_pos.c`, `wheel_transform_pos`: `register int ry __asm__("$6") = a2 << 4;`
  Pinning the scaled coordinates and vector pointers to explicit registers preserves the retail register assignment; removing the register pins produces the same instruction sequence with renamed registers.
- `src/GTOS/car_shadow_render.c`, `car_shadow_render`: `register RenderCtx *ca0 __asm__("$4") = p1;`; `register int cy0 __asm__("$2") = ctx->cam_pos[1];`; `register int neg __asm__("$2") = -exp;`; `register int nquads __asm__("$5") = mesh->num_quads;`; `register int opz __asm__("$2") = opz1 & opz2;`; `register int sz1 __asm__("$2");`; `register unsigned int *ot_e __asm__("$4");`; `register unsigned int qcol __asm__("$17") = 0x28000000;`; `register unsigned int qtag __asm__("$19") = 0x05000000;`
  Explicit register bindings on lx0, cy0, nquads, and the other shadow rasterizer temporaries hold them in their original registers across geometry coprocessor waits.
- `src/GTOS/exec_trampoline.c`, `exec_trampoline`: `register int (*bios)() __asm__("$10");`
  Pinning the PlayStation BIOS A0 Exec trampoline pointer to $10 ($t2) keeps the stack-resident indirect call from colliding with the $9 ($t1) BIOS function selector or being assigned another caller-saved register by GCC 2.7.2 local-alloc.
- `src/GTOS/machine_select_update.c`, `machine_select_update`: `register signed char *p_tr __asm__("$16") = &g_gtos_car_sel_img_slot;`; `{ register int lim __asm__("$2") = g_gtos_car_sel_color_count; __asm__("" : "=r"(lim) : "0"(lim)); c = lim - 1; }`
  Pinning the slot pointer and colour count limit to explicit registers preserves the retail register assignment; removing the register pins produces the same instruction sequence with renamed registers.

A test or loop the compiler removes whose presence still shapes the code around it. (1)

- `src/GTMAIN/camera_driver.c`, `camera_update_driver`: `if (view) { view = result; }`
  In the landed Western path the guard on v6 assigns its existing value back to an otherwise dead local.

A declaration nothing uses whose presence still changes how the compiler lays out the routine. (2)

- `src/GTMAIN/render_shadow_mesh.c`, `render_shadow_mesh`: `register int lx0 __asm__("$3") = xf->pos[0];`
  Explicit register bindings on lx0, cy0, nquads, and the other shadow rasterizer temporaries hold them in their original registers across geometry coprocessor waits.
- `src/GTOS/car_shadow_render.c`, `car_shadow_render`: `register int lx0 __asm__("$3") = xf->pos[0];`
  Explicit register bindings on lx0, cy0, nquads, and the other shadow rasterizer temporaries hold them in their original registers across geometry coprocessor waits.

A declaration or form the original's code needs: each plainer one tried compiles differently. (75)

- `src/BOOT/frame_loop.c`, `boot_frame_loop_run`: `for (;;) {`
  The infinite loop with an internal break keeps the exit test at the top of the loop; a plain while loop causes the jump pass to copy the exit test below the loop body.
- `src/GTEND/ot_layer_add.c`, `ot_layer_add`: `unsigned int *p = &g_gtend_ot_pool_state.used;`
  GCC 2.7.2 CSE keeps &g_gtend_ot_pool_state.used in a register and reaches limit (+4) and head (-12) through related-value addressing only when those addresses are formed arithmetically from that pointer.
- `src/GTMAIN/ai_sample_lookahead.c`, `ai_sample_lookahead`: `register int dx __asm__("$5");`
  Pinning the coordinate deltas to explicit argument registers preserves the retail register assignment across the lookahead computation.
- `src/GTMAIN/camera_car_angle.c`, `camera_place_car_angle`: `do {` (2 places)
  Both single-iteration do-while wrappers increase loop-depth reference weights during dataflow analysis so register allocation keeps the original register assignments and addition instruction.
- `src/GTMAIN/car_camera_sort.c`, `sort_car_by_camera_distance`: `__asm__ volatile ("div $0, %0, %1" : : "r"(num), "r"(scale + 1));`; `__asm__ volatile("lui $1, %%hi(g_gtmain_car_render_sort_head)`
  Inline division assembly emits the raw unchecked hardware divide without the divide-by-zero guard macro, and the explicit two-part address load keeps the retail list-head materialization.
- `src/GTMAIN/car_collisions.c`, `car_slide_along_wall`: `__asm__ volatile ("");`
  The empty volatile asm after the separate sum blocks a sched1 birthing boost that otherwise moves the in-place m2 shift earlier, and the trailing use-only asm keeps m2 live past dot = sum - m2 so global-alloc does not copy dot's $a0 preference onto m2 before dz2.
- `src/GTMAIN/car_corner_course_span.c`, `car_corner_course_span`: `CarPhys *row = (CarPhys *)((char *)car + ((i << 3) + (car->edge_side << 5)));`
  Explicit scaled byte-offset arithmetic preserves the retail register operand order in the emitted addition; plain array indexing swaps the two source operands.
- `src/GTMAIN/car_engine.c`, `init_car_engine`: `int unused[2];`
  GCC 2.7.2 assigns an unused two-word automatic array a stack slot during RTL expansion without emitting body instructions, reserving the original routine's extra eight bytes of stack frame.
- `src/GTMAIN/car_update_body_pose.c`, `car_update_body_pose`: `__asm__ volatile ("");`
  Empty asm volatile after z_r = dr >> 12 is a sched1 barrier.
- `src/GTMAIN/car_update_corners.c`, `car_update_corners`: `off = (unsigned int)car - (0U - off);`
  Writing the positive-stride update as an unsigned subtraction emits neg then minus in RTL, which combine folds into plus(base, stride) without GCC 2.7.2 optabs swapping the commutative add operands to put stride first.
- `src/GTMAIN/championship_standings_draw.c`, `draw_championship_standings`: `for (;;) {`
  The infinite loop with an internal break keeps the exit test at the top of the loop; a plain while loop causes the jump pass to copy the exit test below the loop body.
- `src/GTMAIN/course_block_matrix.c`, `setup_course_block_matrix`: `__asm__ ("" : "=r"(k4) : "0"(k4), "r"(k5));`; `__asm__ ("" : "=r"(lm) : "0"(lm), "r"(s));`; `__asm__ ("" : "=r"(q1) : "0"(q1), "r"(k2));`; `__asm__ ("" : : "r"(b0), "r"(b1));`; `__asm__ ("" : : "r"(l0), "r"(l1), "r"(l1), "r"(l1));`; `__asm__ volatile ("");`
  Same backward sched2 priority inversion on row 1.
- `src/GTMAIN/current_license_test.c`, `current_license_test`: `return (struct LicenseTestInfo *)(test * 24 + (int)k_gtmain_license_test_tables[g_gtmain_active_series_or_license_class]);`
  Computing the scaled index plus the cast base pointer keeps the scaled offset as the first operand of MIPS addsi3 so addu emits the original rs and rt register order instead of swapping them.
- `src/GTMAIN/draw_record_row.c`, `draw_record_row`: `do {`
  A single-iteration do-while wrapper around the name-render call preserves loop-depth weighting at global register allocation even though the constant-false backedge emits no instructions.
- `src/GTMAIN/engine_torque_curve.c`, `engine_build_torque_curve`: `register int off __asm__("$3") = i << 2;`
  Computing the scaled word offset in a pinned temporary register preserves the saved-register assignment for the car and engine pointers; plain array indexing swaps their saved registers.
- `src/GTMAIN/engine_torque_curve.c`, `engine_sample_dyno`: `do {`
  Keeping the pad array and single-pass power loop preserves the original layout and order.
- `src/GTMAIN/font_upload_sheet.c`, `font_upload_sheet`: `__asm__ volatile("swl %0, 14(%1)" : : "r"(col), "r"(info) : "memory");`
  Inline unaligned store-word-left assembly writes the three colour bytes while leaving the primitive command byte untouched; no plain C expression emits that single partial-word store.
- `src/GTMAIN/lap_result.c`, `record_lap`: `car = *(short *)&g_gtmain_race_lap_limit;`
  Reusing the car parameter to hold the loaded race lap count preserves the original register assignment and instruction bytes across all three regional builds.
- `src/GTMAIN/mc_file_prepare.c`, `mc_prepare_replay_load`: `g_gtmain_mc_done_callback = vsync_func;`
  Assigning directly to the scalar callback symbols keeps the draw callback store scheduled before the buffer store; storing through a struct pointer reverses their scheduled order.
- `src/GTMAIN/pause_menu_draw.c`, `draw_pause_menu`: `__asm__("" : "=r"(box) : "0"(&g_gtmain_pause_menu_box));`; `out = buf;`
  The repeated width measurement, tied box pointer barrier, and separate output pointer are retained because every plainer form alters the emitted instructions.
- `src/GTMAIN/pause_menu_draw_jp.c`, `draw_pause_menu`: `__asm__("" : : "r"(prim));`
  Kept asm use of prim after the loop.
- `src/GTMAIN/player_reset.c`, `reset_player_car`: `car_model_half_extents(g_gtmain_car0_model_ptr, g_gtmain_player_car_records + 0xC0);`
  Addressing the car specification block as g_gtmain_player_car_records + 0xC0 lets GCC 2.7.2 CSE share one callee-saved base pointer with the following loads from g_gtmain_player_car_records instead of materializing a second symbol address.
- `src/GTMAIN/race_grid_init.c`, `race_grid_init`: `__asm__("lui %0, %%hi(g_gtmain_race_grid_menu_screen)" : "=r"(menu));`
  Splitting the address of g_gtmain_race_grid_menu_screen into explicit lui and addiu instructions lets GNU as move the addiu into the jal delay slot.
- `src/GTMAIN/result_update.c`, at file scope: `#define NAME_ENTRY_SCREEN_ADDRESS ({     int address;     __asm__("lui %0,%%hi(name_entry_screen)" : "=r"(address));     __asm__("addiu %0,%1,%%lo(name_entry_screen)" : "=r"(address) : "r"(address));     address; })`
  Splitting the address of name_entry_screen via NAME_ENTRY_SCREEN_ADDRESS lets GNU as place the addiu into the switch-arm jump delay slots.
- `src/GTMAIN/scroll_menu_input.c`, `scroll_menu_input`: `register struct ScrollMenu *m __asm__("$17") = menu;`
  Pinning the menu and key-state pointers to explicit saved registers preserves the retail register assignment across the input handler.
- `src/GTMAIN/setting_slider_row_draw.c`, `setting_slider_row_draw`: `label = *(char **)meter;`
  Reading the label through a raw pointer cast keeps the label load scheduled ahead of the meter rectangle stores; reading the struct field lets the scheduler sink the load after those stores.
- `src/GTMAIN/solve_wheel_suspension.c`, `solve_wheel_suspension`: `register int kp __asm__("$3") = spec->d_pos_speed1;`
  Explicit register bindings on the damper locals keep register allocation aligned across the suspension branches, though the exact original source form is still open.
- `src/GTMAIN/speed_test_record.c`, `store_speed_test_record`: `for (;;) {`
  The infinite loop with an internal break keeps the exit test at the top of the loop; a plain while loop causes the jump pass to copy the exit test below the loop body.
- `src/GTMAIN/spu_enable_audio.c`, `spu_enable_audio`: `__asm__("" : "=r"(spu) : "0"(spu));`
  An empty inline-assembly barrier on the hardware base pointer stops common subexpression elimination from folding the base address plus 426 into an absolute memory address.
- `src/GTMAIN/spu_enable_audio.c`, `spu_enable_audio_west`: `__asm__ __volatile__("");`
  Two empty inline-assembly barriers keep the hardware base address live without folding into a constant or shifting the multiply registers.
- `src/GTMAIN/tune_details_row_draw.c`, `tune_details_row_draw`: `__asm__ ("" : "=r" (c) : "0" (c));`
  In the Japanese build, an end-of-function volatile inline-assembly barrier with dead outputs marks three coordinate temporaries as assigned twice so the instruction scheduler leaves segment additions unboosted and fills the reload stall.
- `src/GTMAIN/tune_icon_menu_draw.c`, `tune_icon_menu_draw`: `__asm__ ("" : "=r"(y) : "0"(y));`
  A zero-instruction inline-assembly barrier on the y coordinate prevents common subexpression elimination from replacing the third argument register with the longer-lived y register before the call.
- `src/GTMAIN/tune_part_list_init.c`, `tune_part_list_init`: `if (!((*(struct ScrollMenuItem **)((char *)&g_gtmain_tune_part_list_menu + 4))[i].flags & 0x40)) {`
  An explicit extern size declaration precedes the routine and the loop indexes the table through a pointer cast so the small-data load sequence stays exact.
- `src/GTMAIN/update_wheel_contacts.c`, `update_wheel_contacts`: `register int amp __asm__("$2") = wheel->ripple_amp;`
  Pinned register locals and direct query access preserve the register assignment and load placement around the wheel ripple division, though the exact original source form is still open.
- `src/GTMAIN/update_wheel_offsets.c`, `update_wheel_offsets`: `CarCfg *planar;`
  Separate configuration pointers and staged fixed-point products preserve the original load order and multiply schedule, though the exact original source form is still open.
- `src/GTMENU/build_engine_curve.c`, `build_engine_curve`: `register int off __asm__("$3") = i << 2;`
  Computing the scaled word offset in a pinned temporary register preserves the saved-register assignment for the car and engine pointers; plain array indexing swaps their saved registers.
- `src/GTMENU/car_model_mesh.c`, `car_model_patch_tpage`: `p = *(char **)((char *)mesh + (i << 2) + 8);`
  Explicit scaled byte-offset arithmetic preserves the retail register operand order in the emitted addition; plain array indexing swaps the two source operands.
- `src/GTMENU/car_model_mesh.c`, `car_model_relocate_mesh`: `*(char **)((char *)mesh + (i << 2) + 8) = p;`
  Explicit scaled byte-offset arithmetic preserves the retail register operand order in the emitted addition; plain array indexing swaps the two source operands.
- `src/GTMENU/car_spec_draw.c`, `car_spec_draw`: `__asm__("" : "=r"(entry) : "0"(entry));`; `__asm__("" : "=r"(ofs) : "0"(ofs));`; `if (((char *)&car_spec_mode)[1] == 0) {`
  Two tied inline-assembly barriers on the offset and one on the entry pointer keep the database copy scheduled ahead of the shift chain and stop common subexpression elimination from folding the negative field offset.
- `src/GTMENU/cursor_history_find.c`, `cursor_history_find`: `for (;;) {`
  A for or while loop on slot < 32 is rotated by GCC 2.7.2 so the slot test sits at the loop foot (bgez found exits); the original tests slot at the head and branches back on found < 0 (bltz), which only for(;;) with continue/break reproduces.
- `src/GTMENU/cursor_snap_nearest.c`, `cursor_snap_nearest_rect`: `__asm__ volatile("");`; `__asm__("" : : "r"(x));`
  The sched1 dump puts both centre sums before the empty volatile asm and both deltas after it.
- `src/GTMENU/dealer_list_create.c`, `dealer_list_create`: `struct { int a, b; } zeroed;`
  The zeroed two-int local is a stack-resident struct whose dead stores GCC 2.7.2 -O2 keeps; dropping it shrinks the frame 40->32 and loses both sw $0.
- `src/GTMENU/draw_cached_glyph.c`, `draw_cached_glyph`: `__asm__("" : "=r"(color) : "0"(color));`
  An empty volatile inline-assembly barrier after computing the bottom coordinate prevents the first instruction scheduler from boosting the set-once addition and sinking it below the texture offset calculation.
- `src/GTMENU/gtmenu_ot_insert.c`, `gtmenu_ot_insert`: `unsigned int *counter = &g_gtmenu_ot_pool.used;`
  Reading used and limit directly makes distinct relocated loads instead of reusing the first field address.
- `src/GTMENU/load_packed_tpage_tex.c`, `load_packed_tpage_tex`: `__asm__ volatile("swl %0, 14(%1)" : : "r"(col), "r"(font) : "memory");`
  Inline unaligned store-word-left assembly writes the three colour bytes while leaving the primitive command byte untouched; no plain C expression emits that single partial-word store.
- `src/GTMENU/measure_kerned_string.c`, `measure_kerned_string`: `MenuFontGlyph *glyph = (MenuFontGlyph *)((c << 3) + (int)glyphs);`
  Explicit scaled byte-offset arithmetic preserves the retail register operand order in the emitted addition; plain array indexing swaps the two source operands.
- `src/GTMENU/menu_font_set_color.c`, `menu_font_set_color`: `__asm__ ("swl %1, 0(%2)" : "=m"(*((unsigned char *)&g_gtmenu_ascii_font_color + 2)) : "r"(rgb), "r"((unsigned char *)&g_gtmenu_ascii_font_color + 2));`
  Inline unaligned store-word-left assembly writes the three colour bytes while leaving the primitive command byte untouched; no plain C expression emits that single partial-word store.
- `src/GTMENU/page_widget_alloc.c`, `page_widget_alloc`: `*(PageWidgetBox *)&widget->x = *box;`
  Copying through a word-aligned box record emits two 32-bit word moves; copying a halfword-aligned rectangle emits four 16-bit halfword moves.
- `src/GTMENU/part_row_get_name_ref.c`, `part_row_get_name_ref`: `return table_row(table, id, db) + *(unsigned char *)((int)&k_gtmenu_part_text_off_biased + table);`
  Adding the table index to the biased table address emits a direct symbol reference; subtracting the base index inside a plain subscript relocates against the read-only section instead.
- `src/GTMENU/trade_set_page.c`, `trade_set_page`: `register short *s __asm__("$3") = &g_gtmenu_trade_input_delay.state;`
  Pinning the delay-state pointer to an explicit temporary register preserves the retail register assignment across the page transition.
- `src/GTOS/add_draw_mode.c`, `add_draw_mode`: `register unsigned int link __asm__("$5");`
  Pinning the ordering-table link word to an explicit register preserves the retail register assignment in the packet builder.
- `src/GTOS/cd_find_file.c`, `cd_find_file`: `__asm__ volatile("lwl %0, 13(%1)\n\tlwr %0, 10(%1)" : "=r"(size) : "r"(rec));`; `__asm__ volatile("move %0, $31" : "=r"(caller));`
  Inline unaligned load assembly reads the unaligned directory size field in two instructions, and moving the link register directly captures the caller address without extra frame work.
- `src/GTOS/font_upload_atlas.c`, `font_upload_atlas`: `register unsigned int col __asm__("$7");`
  Holding the colour word in a fixed register keeps the original register allocation; leaving it unconstrained changes the register choice.
- `src/GTOS/frame_loop_exec.c`, `frame_loop_exec`: `for (;;) {`
  The infinite loop with an internal break keeps the exit test at the top of the loop; a plain while loop causes the jump pass to copy the exit test below the loop body.
- `src/GTOS/ghost_load.c`, `mc_setup_replay_save`: `int run_mode, exec_mode, mode_detail, time, vsync, draw;`
  Volatile stack parameters copied into locals after the first store prevent GCC 2.7.2 from hoisting the six argument loads into the function prologue.
- `src/GTOS/model_relocate.c`, `model_relocate`: `*(char **)((char *)model + (i << 2) + 8) = p;`; `__asm__("addu %0, %1, %2" : "=r"(p) : "r"(vert_count << 3), "0"(p));`
  Explicit scaled byte-offset arithmetic and inline addition preserve the retail register operand order in the emitted additions; plain array indexing swaps the two source operands.
- `src/GTOS/model_set_clut.c`, `model_set_clut`: `char *prim = *(char **)((int)model + (i << 2) + 8);`
  Explicit scaled byte-offset arithmetic preserves the retail register operand order in the emitted addition; plain array indexing swaps the two source operands.
- `src/GTOS/movie_select_clip.c`, `movie_select_clip`: `entry = (struct MovieClip *)((clip << 3) + g_gtos_sysdat_stream_movies);`
  Explicit scaled byte-offset arithmetic preserves the retail register operand order in the emitted addition; plain array indexing swaps the two source operands.
- `src/GTOS/pad_act_poll_all.c`, `pad_act_poll_all`: `int bufs;`
  Holding the buffer base in an integer local preserves the retail register operand order in the emitted addition; a pointer variable places the base first.
- `src/GTOS/pad_update.c`, `gtos_pad_update`: `if ((one << slot) & present) {`
  GCC 2.7.2 recognizes memcpy with a constant 128-byte length and expands an inline block-move loop; the address-spelled helper keeps the call.
- `src/GTOS/play_sfx_sample.c`, `play_sfx_sample`: `sound_play_sample((struct Sample *)(index * sizeof(struct Sample) + (int)g_gtos_sfx_inst_bank.samples), vol, pan, prio);`
  Computing the scaled index plus the cast base pointer keeps the scaled offset as the first operand of MIPS addsi3 so addu emits the original rs and rt register order instead of swapping them.
- `src/lib/libpad/padcmd.c`, `_padLoadActInfo`: `if ((*(int (*)(void))_padFuncChkEng)() != 0)`
  Calling _padFuncChkEng with no argument through an int (*)(void) cast reproduces the original Sony 4.2-patches LIBPAD call sequence, whereas a prototyped call passing pad compiles differently under the LIBPAD build flags.

## Kept with the cause not established

Each construct below is in the source because the original's bytes need it: every plainer form tried compiles differently, and why the compiler needs this one is not established. It stays as written until its cause is found. (65)

- `src/BOOT/cd_file_query.c`, `cd_file_query_gtend`: `__asm__ volatile("" : "=r"(size) : "0"(size));`
- `src/BOOT/cd_load_poll.c`, at file scope: `extern short g_boot_cd_load_state_state;`
- `src/BOOT/splash_tiles.c`, `draw_splash_tiles`: `{`
- `src/GTEND/movie_poll_status.c`, `movie_poll_status`: `if ((unsigned short)movie->ring.count == 0) {`
- `src/GTEND/prim_buf_init.c`, `prim_buf_init`: `int *p = g_gtend_gpu_pkt_bufs_buf;`
- `src/GTMAIN/camera_chase_intro.c`, `camera_update_chase`: `r1 = 0;`; `t = 0;`
- `src/GTMAIN/car_wheel_spin.c`, `car_store_wheel_slip`: `{`
- `src/GTMAIN/course_objects_draw.c`, `draw_course_objects`: `char unused[8];`
  All non-frame rows match with the plain body; the original reserves eight additional stack bytes with no accesses.
- `src/GTMAIN/course_ranking.c`, `draw_course_ranking`: `flag = 1;`
- `src/GTMAIN/course_times.c`, `draw_course_times`: `idx = course;`
- `src/GTMAIN/license_acquired_init.c`, `license_acquired_init`: `short state;`
- `src/GTMAIN/license_title.c`, `license_set_title`: `__asm__("lui %0, %%hi(g_gtmain_jp_license_title_buf)" : "=r"(title));`
- `src/GTMAIN/mc_file_prepare.c`, `mc_prepare_replay_save`: `int run_mode, exec_mode, mode_detail, best_time, vsync_func, draw_func;`
- `src/GTMAIN/menu_slide_transition.c`, `menu_step_slide_transition`: `if (runner->slide_x < 0) { runner->slide = MENU_SCREEN_SLIDE_NONE; }`
- `src/GTMAIN/model_relocate.c`, `gtmain_model_set_clut` (inlined): `prim = *(char **)((char *)model + (i << 2) + 8);`
- `src/GTMAIN/model_relocate.c`, `model_relocate_parts` (inlined): `*(char **)((char *)model + (i << 2) + 8) = p;`; `__asm__("addu %0, %1, %2" : "=r"(p) : "r"(vert_count << 3), "0"(p));`
- `src/GTMAIN/ot_register.c`, `ot_register`: `unsigned char *counter = (unsigned char *)&g_gtmain_ot_pool_state.used;`
- `src/GTMAIN/packed_str_at.c`, `packed_str_at`: `int step;`
  Adding the step in place compiles differently.
- `src/GTMAIN/packed_u16_list_at.c`, `packed_u16_list_at`: `int step;`
  Adding the step in place compiles differently.
- `src/GTMAIN/pad_poll_ports.c`, `pad_poll_ports`: `int pad_poll_ports(int state)`
  The plain for-loop form compiles differently.
- `src/GTMAIN/race_cars_draw.c`, `draw_race_cars`: `out = dest;`; `register unsigned int frame __asm__("$3") = (unsigned short)g_gtmain_race_display_frame;`
  The plain forms of this copy and the ot read compile differently.
- `src/GTMAIN/result_screen_dispatch.c`, at file scope: `asm("\t.globl g_gtmain_speed_test_result_title_ptr\ng_gtmain_speed_test_result_title_ptr = speed_test_results_screen + 4\n");`
  speed_test_result_init stores the title through this scalar alias; through the field, GCC holds the field's address in a register across both stores.
- `src/GTMAIN/setup_aero.c`, `setup_load_aero`: `unsigned char *p;`
- `src/GTMAIN/setup_apply_parts.c`, `setup_apply_gear_ratios`: `printf("---------------- CARINFMODIFY parameter -----------------\n", tuned);`
- `src/GTMAIN/tune_part_list_init.c`, at file scope: `asm(".extern " XSTR(g_gtmain_menu_work_area) ", 1644");`
- `src/GTMAIN/tune_setting_input.c`, `tune_setting_input`: `if (status < -1 && status == -3) {`
- `src/GTMENU/carinfo_event.c`, at file scope: `void car_preview_rotate_yaw(int);`
  The definition takes unsigned short; that prototype compiles differently here.
- `src/GTMENU/cd_search_file.c`, `cd_search_file`: `__asm__ volatile("" : "=r"(size) : "0"(size));`
- `src/GTMENU/confirm_draw.c`, `confirm_draw`: `__asm__ ("" : "=r" (unit) : "0" (unit));`; `__asm__ volatile ("");`; `if (v7 != v8) {`; `w1 = 0;`
  Identical draw arms keep the same conversions and calls; the compiled conditional disappears, but removing it changes conversion register allocation and the height copy.
- `src/GTMENU/input_init.c`, `init_input`: `*(volatile unsigned short *)&r.h`; `*(volatile unsigned short *)&r.w`; `w = *(volatile unsigned short *)&r.w;`
  GCC 2.7.2 .rtl/.cse dumps show that plain reads of the inset width and height are initially emitted, then CSE removes both stack halfword loads and reuses the pre-store values.
- `src/GTMENU/mc_request_poll.c`, at file scope: `void mc_poll_state_gtmenu(void);`
- `src/GTMENU/pad_scan_ports.c`, `pad_scan_ports`: `one = 1;`
- `src/GTMENU/seq_bank_relocate.c`, `seq_bank_relocate`: `*(unsigned char **)&b->entries[i].tracks[j] += delta;`
  A pointer-typed track array with direct += changes the matched IDO 7.1 relocation loop, shortening the unit from 240 to 192 bytes.
- `src/GTMENU/trade_select_car.c`, `trade_select_car`: `trade = g_gtmenu_trade_selected_opt;`
- `src/GTMENU/upload_kanji_vram.c`, `upload_kanji_vram`: `int pad[2];`
- `src/GTOS/battle_2p_update_player.c`, `battle_2p_update_player`: `int pad_sp[2];`
- `src/GTOS/camera_calc_h_planes.c`, `camera_calc_h_planes`: `int pad[6];`
- `src/GTOS/camera_calc_v_planes.c`, `camera_calc_v_planes`: `int pad[6];`
- `src/GTOS/clear_info_course_card.c`, `clear_information_draw`: `do {`; `do { table = ot; } while (0);`
  Cc1 loop dump recognizes the single-iteration table copy as phony; it adds loop weighting to the ordering-table reference without covering the rectangle-address computation.
- `src/GTOS/fixed_sqrt.c`, `fixed_sqrt`: `int scratch[2];`
  GCC 2.7.2 reserves eight local bytes for the unused automatic array during RTL expansion.
- `src/GTOS/format_signed_byte.c`, `format_signed_byte`: `if ((small ^ 1) | hundreds) {`
- `src/GTOS/ghost_load.c`, at file scope: `extern int g_gtos_mc_op_replay_size;`
  Its field stores compile differently from these offset stores.
- `src/GTOS/mc_screen.c`, at file scope: `#define MC_CAPTION(symbol) ({ \`; `typedef struct {`
  The caption address as two asm halves; a plain reference compiles differently.
- `src/GTOS/mc_setup_west.c`, at file scope: `asm("\t.comm\tgtos_mc_op_state, 1200\n");`
- `src/GTOS/menu_loop.c`, `menu_slide_step`: `if (menu->slide_x < 0) { menu->slide = MENU_SCREEN_SLIDE_NONE; }`
- `src/GTOS/movie_poll_status.c`, `movie_poll_status`: `if ((unsigned short)movie->ring.count == 0) {`
- `src/GTOS/option_screen_enter.c`, `option_screen_enter`: `base = (int)g_gtos_save_game_ram;`
- `src/GTOS/ot_pool_insert.c`, `ot_pool_insert`: `unsigned char *counter = (unsigned char *)&g_gtos_ot_pool_state.used;`
- `src/GTOS/pad_bind_actions.c`, `pad_bind_analog_action`: `u_char *slots = bind->btn;`
- `src/GTOS/player_car.c`, `draw_player_car`: `if (player != 0 && player == 1) {`
- `src/GTOS/player_pad_update.c`, `player_pad_update`: `PadState *p = pad;`
- `src/GTOS/replay_blocks_init.c`, `replay_blocks_init`: `char **header = &g_gtos_replay_header_ptr;`
- `src/GTOS/setting_save_list_draw.c`, `setting_save_list_draw_us`: `rows = &layout;`
- `src/lib/cd/bios.c`, `set_intr` (inlined): `static inline void set_intr(int i, u_char intr)`
- `src/lib/cd/sys.c`, at file scope: `extern u_char CD_status;`
