int ot_pool_tail();
void DrawOTag();
void ot_pool_draw(int pool_index)
{
    int v1;

    v1 = ot_pool_tail(pool_index);
    DrawOTag(v1);
}
