#ifdef VERSION_EU
void apply_volume_noop_eu(void)
{
}
#ifdef VERSION_EU
asm("\t.globl\tapply_volume\napply_volume = apply_volume_noop_eu\n");
#endif
#endif
