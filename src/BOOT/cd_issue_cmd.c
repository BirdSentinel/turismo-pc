/* Issues a CD-ROM command without waiting, remembering it and its parameter. */
extern int g_boot_cd_param;
extern unsigned char g_boot_cd_com;
int CdControlF();

void cd_issue_cmd(int com, int param)
{
    g_boot_cd_com = com;
    g_boot_cd_param = param;
    CdControlF(com & 0xff, param);
}
