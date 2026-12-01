/* Darkens the box of the choice not under the cursor. */
int darken_box();

void save_load_darken_other(int ot, int boxes, int slot)
{
    darken_box(ot, boxes + ((slot ^ 1) << 3), 0x80);
}
