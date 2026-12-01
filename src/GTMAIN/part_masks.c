extern unsigned char k_gtmain_tune_suspension_cat_ids[];
extern unsigned char k_gtmain_tune_engine_cat_ids[];
extern unsigned char k_gtmain_tune_drivetrain_cat_ids[];
extern unsigned char k_gtmain_tune_aspiration_cat_ids[];
extern unsigned char g_gtmain_tune_group0_mask;
extern unsigned char g_gtmain_tune_group1_mask;
extern unsigned char g_gtmain_tune_group2_mask;
extern unsigned char g_gtmain_tune_group3_mask;
int part_mask(unsigned char *categories, int count);

void set_part_masks(void)
{
    g_gtmain_tune_group0_mask = part_mask(k_gtmain_tune_suspension_cat_ids, 6);
    g_gtmain_tune_group1_mask = part_mask(k_gtmain_tune_engine_cat_ids, 3);
    g_gtmain_tune_group2_mask = part_mask(k_gtmain_tune_drivetrain_cat_ids, 4);
    g_gtmain_tune_group3_mask = part_mask(k_gtmain_tune_aspiration_cat_ids, 2);
}
