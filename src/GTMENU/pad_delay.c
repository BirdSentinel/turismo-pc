/* Holds pad events back for the first frames after a page loads. */
extern int pad_delay;

int pad_delay = 0;

void delay_pad_input(void)
{
    pad_delay = 4;
}
