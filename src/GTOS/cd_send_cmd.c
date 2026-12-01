/* CD command: issues a command without waiting and remembers it with its parameters. */
extern unsigned char *g_gtmain_arcade_class_b_cars;
extern unsigned char g_gtos_cd_last_cmd_opcode;
int CdControlF();

void cd_send_cmd(int com, unsigned char *param)
{
    g_gtos_cd_last_cmd_opcode = com;
    g_gtmain_arcade_class_b_cars = param;
    CdControlF(com & 0xff, param);
}
