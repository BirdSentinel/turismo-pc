int CdReadyCallback();
int CdControlF();

void cd_pause(void)
{
    CdReadyCallback(0);
    CdControlF(9, 0);
}
