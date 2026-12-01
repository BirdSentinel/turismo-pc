/* Draws the two choice boxes with the selected one blinking. */
extern short g_gtmain_footer_choice_index;
extern short k_gtmain_footer_choice_left_rect[4];
extern short k_gtmain_footer_choice_right_rect[4];
int choice_box_blink_color(int);
void draw_choice_box(unsigned int *, unsigned int, const char *, short *, int);

void draw_two_choice_boxes(void *ot, void *left_label, void *right_label)
{
    int left = choice_box_blink_color(0);
    int right = 0;
    if (g_gtmain_footer_choice_index != 0) {
        int blink_color = left;
        left = right;
        right = blink_color;
    }
    draw_choice_box(ot, left, left_label, k_gtmain_footer_choice_left_rect, 64);
    draw_choice_box(ot, right, right_label, k_gtmain_footer_choice_right_rect, 160);
}
