/* Sets up the pair of ordering tables, len entries each, and clears both. */
void ot_pool_init();
void ot_clear_disp();

void ot_init(int ot0, int ot1, int len)
{
    ot_pool_init(ot0, ot1, len);
    ot_clear_disp(2);
}
