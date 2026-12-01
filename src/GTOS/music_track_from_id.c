#ifdef VERSION_US
const char *k_gtos_bgm_track_names[26] = {
    "gar", "ash", "gar", "high", "aut", "oxy", "oxy", "skel",
    "aut", "ind", "sq", "sr", "eq", "er", "ret", "wr",
    "los", "ran", "gc", "gold", "silv", "bro", "info", "ma",
    "qm", "good",
};
#elif defined(VERSION_EU)
const char *k_gtos_bgm_track_names[26] = {
    "gar", "ash", "swt", "coab", "sha", "tan", "oxy", "skel",
    "aut", "ind", "sq", "sr", "eq", "er", "ret", "wr",
    "los", "ran", "gc", "gold", "silv", "bro", "info", "ma",
    "qm", "good",
};
#else
const char *k_gtos_bgm_track_names[26] = {
    "freedom", "nobody", "green", "gt_1", "gt_2", "motc_4", "jazz", "ltw",
    "mtl_1", "gt_3", "st_se", "st2_se", "finsh2", "finsh3", "retire", "win_se",
    "fail", "ranking", "w_cha_se", "gold", "silver", "bronze", "license", "m_menu",
    "q_menu", "goodies",
};
#endif

int music_track_index();

int music_track_from_id(int track_id)
{
    return music_track_index(k_gtos_bgm_track_names[track_id]);
}
