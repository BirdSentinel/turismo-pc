/* Option screen: the row a view volume value shows (0xf4 Narrow, 0x9a Wide, any other Normal). */
int option_view_volume_index(int volume)
{
    int index;

    if (volume != 0x9a) {
        index = (unsigned char)((volume ^ 0xf4) != 0);
    } else {
        index = 2;
    }
    return index;
}
