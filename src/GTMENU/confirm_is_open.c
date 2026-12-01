/* Confirm dialog: whether it is open. */
extern int confirm_active;
static int confirm_is_open(void)
{
    return confirm_active;
}
