/* Blacks out the box of the choice not under the cursor. */
int darken_box();

int save_load_hide_other(int ot, int boxes, int slot)
{
    return darken_box(ot, boxes + ((slot ^ 1) << 3), 0xff);
}
