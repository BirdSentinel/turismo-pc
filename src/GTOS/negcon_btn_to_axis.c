int negcon_btn_to_axis(int a0)
{
    switch (a0) {
    case 14:
        a0 = 17;
        break;
    case 15:
        a0 = 18;
        break;
    case 10:
        a0 = 19;
        break;
    }
    return a0;
}
