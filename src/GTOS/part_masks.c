extern unsigned char k_gtmain_tune_suspension_cat_ids[];
extern unsigned char k_gtmain_tune_engine_cat_ids[];
extern unsigned char k_gtmain_tune_drivetrain_cat_ids[];
extern unsigned char k_gtmain_tune_aspiration_cat_ids[];
extern unsigned char g_gtos_default_part_mask_0;
extern unsigned char g_gtos_default_part_mask_1;
extern unsigned char g_gtos_default_part_mask_2;
extern unsigned char g_gtos_default_part_mask_3;
int part_mask(unsigned char *categories, int count);

static void update_part_masks(void)
{
    g_gtos_default_part_mask_0 = part_mask(k_gtmain_tune_suspension_cat_ids, 6);
    g_gtos_default_part_mask_1 = part_mask(k_gtmain_tune_engine_cat_ids, 3);
    g_gtos_default_part_mask_2 = part_mask(k_gtmain_tune_drivetrain_cat_ids, 4);
    g_gtos_default_part_mask_3 = part_mask(k_gtmain_tune_aspiration_cat_ids, 2);
}
