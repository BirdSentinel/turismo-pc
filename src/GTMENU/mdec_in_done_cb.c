/* MDEC image loading: the input-done callback clears itself and waits for the decoded output. */
int DecDCToutSync();
int DecDCTinCallback();

void mdec_in_done_cb(void)
{
    DecDCTinCallback(0);
    DecDCToutSync(0);
}
