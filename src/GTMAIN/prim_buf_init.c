/* Sets the two primitive buffers prim_buf_select chooses between, and their size. */
extern int g_gtmain_prim_buf_size;
extern char g_gtmain_prim_buf_bases[];

void prim_buf_init_gtmain(int buf0, int buf1, int size)
{
    int *p = (int *)(g_gtmain_prim_buf_bases + 0);

    *p++ = buf0;
    *p = buf1;
    g_gtmain_prim_buf_size = size;
}
asm("\t.globl\tprim_buf_init\nprim_buf_init = prim_buf_init_gtmain\n");
