/* GTMAIN .rdata constants k_gtmain_mc_format_path_seed and _crt_buf_size (12 B, identical JP/US/EU). */

const int k_gtmain_mc_format_path_seed[2] = { 0, 42 };
asm("\t.globl file_search_glob\nfile_search_glob = k_gtmain_mc_format_path_seed + 4\n");
const int _crt_buf_size = 0x4000;
