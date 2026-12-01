/* Memory card screen: calls the screen's draw routine with its ordering table, position and shade. */
static void mc_invoke_draw_callback(int draw, int ot, int x, int y, int shade)
{
    ((int (*)())draw)(ot, x, y, shade);
}
asm("\t.globl\tmc_call_draw_callback\nmc_call_draw_callback = mc_invoke_draw_callback\n");
