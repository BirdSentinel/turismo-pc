#ifdef VERSION_US
extern int g_gtmain_unit_torque_kgm_slash;
int tune_setup_page(int index)
{
    return ((int *)&g_gtmain_unit_torque_kgm_slash)[index];
}
#endif
