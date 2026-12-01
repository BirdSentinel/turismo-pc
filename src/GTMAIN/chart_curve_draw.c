void chart_line_draw(int, int, int, int, int, int, int, int, int, int);

void chart_curve_draw(int a0, int a1, int a2, int a3, int a4, unsigned short *a5, unsigned short *a6, int a7, int a8)
{
    int i;
    for (i = 0; i < a4; i++) {
        chart_line_draw(a0, a1, a2, a5[i], a6[i], a5[i + 1], a6[i + 1], a7, a8, a3);
    }
}
