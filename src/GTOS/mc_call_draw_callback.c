/* Memory card screen: calls the current screen's draw routine with the shared draw arguments. */

void mc_call_draw_callback(void (*draw)(int, int, int, int), int ot, int x, int y, int shade)
{
    draw(ot, x, y, shade);
}
