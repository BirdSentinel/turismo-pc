extern int g_gtos_xa_filter_file;
extern int g_gtos_xa_filter_channel;

void xa_stream_set_filter(int file_id, int channel_id)
{
    *(char *)&g_gtos_xa_filter_file = file_id;
    *(char *)&g_gtos_xa_filter_channel = channel_id;
}
