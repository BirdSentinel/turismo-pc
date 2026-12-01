/* BOOT uninitialized globals (.bss) and first common bucket. */

asm("\t.bss\n"
    "\t.globl\tg_boot_pad_input_state\n"
    "g_boot_pad_input_state:\n"
    "\t.space\t80\n"
    "\t.globl\tg_boot_splash_ot_node\n"
    "g_boot_splash_ot_node:\n"
    "\t.space\t16\n"
    "\t.space\t8\n"
    "\t.globl\tg_boot_splash_ot_cur\n"
    "g_boot_splash_ot_cur:\n"
    "\t.space\t4\n"
    "\t.space\t4\n"
    "\n"
    "\t.comm\tg_boot_prim_buf_0, 32768\n");
