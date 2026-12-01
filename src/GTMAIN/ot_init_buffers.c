/* Ordering tables: gives the OT pool its two tables and clears both. */
void ot_pool_init();
void clear_ots();

void ot_init_buffers(int ot0, int ot1, int len)
{
    ot_pool_init(ot0, ot1, len);
    clear_ots(2);
}
asm("\t.globl\tot_init_and_clear\not_init_and_clear = ot_init_buffers\n");
