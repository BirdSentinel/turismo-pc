int CdReadyCallback();
int CdControlF();
void cd_pause_stream(void)
{
    CdReadyCallback(0);
    CdControlF(9, 0);
}
