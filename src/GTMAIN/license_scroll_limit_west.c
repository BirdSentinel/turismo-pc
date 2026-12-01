int draw_description_text();

int license_description_scroll_limit_west(int desc_id)
{
    int v1;

    v1 = draw_description_text(desc_id, 0, 0, 0) - 0xb;
    if (v1 < 0) {
        v1 = 0;
    }
    return v1;
}
