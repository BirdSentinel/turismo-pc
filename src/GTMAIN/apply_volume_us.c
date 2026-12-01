#ifdef VERSION_US
void apply_volume_noop_us(void)
{
}
#ifdef VERSION_US
asm("\t.globl\tapply_volume\napply_volume = apply_volume_noop_us\n");
#endif
#endif
