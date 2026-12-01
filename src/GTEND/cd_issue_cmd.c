/* Issue a CD command without waiting, remembering it and its parameter. */

extern int g_gtend_cd_last_cmd_arg;
extern unsigned char g_gtend_cd_last_cmd_op;
int CdControlF();

void cd_issue_cmd(int com, int param)
{
    g_gtend_cd_last_cmd_op = com;
    g_gtend_cd_last_cmd_arg = param;
    CdControlF(com & 0xff, param);
}
