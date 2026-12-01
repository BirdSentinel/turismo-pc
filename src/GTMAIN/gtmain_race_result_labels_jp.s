; JP race result captions and mutable label records.
	opt	c+
	section	.rdata
k_gtmain_soclip_overflow_fmt:
	db	"SOCLIPTMP(%d) >= 1024",10,0,0
	xdef	g_gtmain_ordinal_th
g_gtmain_ordinal_th:
	db	"th",0,0
	xdef	g_gtmain_ordinal_rd
g_gtmain_ordinal_rd:
	db	"rd",0,0
	xdef	g_gtmain_ordinal_nd
g_gtmain_ordinal_nd:
	db	"nd",0,0
	xdef	g_gtmain_ordinal_st
g_gtmain_ordinal_st:
	db	"st",0,0
k_gtmain_hud_go_label:
	db	"GO!",0
k_gtmain_hud_ready_label:
	db	"Ready...",0,0,0,0
k_gtmain_hud_full_throttle_label:
	db	"Full Throttle!",0,0
k_gtmain_hud_changing_tires_label:
	db	"Changing Tires",0,0
k_gtmain_hud_wrong_way_label:
	db	"Wrong Way",0,0,0
k_gtmain_hud_press_any_btn_label:
	db	"Press Any Button",0,0,0,0
k_gtmain_hud_test_result_label:
	db	"Test Result",0
k_gtmain_hud_playback_label:
	db	"Play Back",0,0,0
k_gtmain_hud_continue_label:
	db	"Continue",0,0,0,0
k_gtmain_hud_you_failed_label:
	db	"You failed",0,0
k_gtmain_hud_you_passed_label:
	db	"You passed",0,0
k_gtmain_hud_point_standing_label:
	db	"Point Standing",0,0
k_gtmain_hud_final_result_label:
	db	"Final Result",0,0,0,0
k_gtmain_hud_time_result_label:
	db	"Time Result",0
k_gtmain_hud_result_label:
	db	"Result",0,0
k_gtmain_hud_car_name_hdr:
	db	"CAR NAME  ----------------------",0,0,0,0
k_gtmain_hud_winner_label:
	db	"Winner",0,0
k_gtmain_hud_max_speed_label:
	db	"Max Speed",0,0,0
k_gtmain_hud_0_1000m_label:
	db	"0 - 1000m",0,0,0
k_gtmain_hud_0_400m_label:
	db	"0 - 400m",0,0,0,0
k_gtmain_hud_time_trial_label:
	db	"Time Trial",0,0
k_gtmain_hud_time_attack_label:
	db	"Time Attack",0
k_gtmain_hud_final_label:
	db	"Final",0,0,0
k_gtmain_hud_course_name_hdr:
	db	"COURSE NAME --------------------",0,0,0,0
k_gtmain_hud_session_hdr:
	db	"xxxxth Session",0,0
k_gtmain_hud_qualify_label:
	db	"Qualify",0
k_gtmain_hud_test_run_label:
	db	"Test Run",0,0,0,0
	xdef	g_gtmain_replay_label
g_gtmain_replay_label:
	db	"Replay",0,0
k_gtmain_hud_finish_label:
	db	"Finish",0,0
k_gtmain_hud_start_label:
	db	"START",0,0,0

	section	.data
	xdef	g_gtmain_result_heading_width
g_gtmain_result_heading_width:
	dw	36
	xdef	g_gtmain_ordinal_suffix_table
g_gtmain_ordinal_suffix_table:
	dw	g_gtmain_ordinal_st
	dw	g_gtmain_ordinal_nd
	dw	g_gtmain_ordinal_rd
	dw	g_gtmain_ordinal_th
	xdef	g_gtmain_track_banner_labels
g_gtmain_track_banner_labels:
	dw	0
	xdef	g_gtmain_track_banner_text_base
g_gtmain_track_banner_text_base:
	dw	k_gtmain_hud_continue_label
	dw	0
	dw	k_gtmain_hud_playback_label
	xdef	g_gtmain_license_test_result_label
g_gtmain_license_test_result_label:
	dw	0
	dw	k_gtmain_hud_test_result_label
	xdef	g_gtmain_press_any_button_label
g_gtmain_press_any_button_label:
	dw	0
	dw	k_gtmain_hud_press_any_btn_label
	dw	0
	dw	k_gtmain_hud_wrong_way_label
	dw	0
	dw	k_gtmain_hud_changing_tires_label
	dw	0
	dw	k_gtmain_hud_full_throttle_label
	dw	0
	dw	k_gtmain_hud_ready_label
	dw	0
	dw	k_gtmain_hud_go_label
	dw	0
	dw	0
	xdef	g_gtmain_race_caption_labels
g_gtmain_race_caption_labels:
	dw	0
	xdef	g_gtmain_race_caption_text_base
g_gtmain_race_caption_text_base:
	dw	k_gtmain_hud_start_label
	dw	0
	dw	k_gtmain_hud_finish_label
	xdef	g_gtmain_caption_replay_entry
g_gtmain_caption_replay_entry:
	dw	0
	dw	g_gtmain_replay_label
	xdef	g_gtmain_caption_test_run_entry
g_gtmain_caption_test_run_entry:
	dw	0
	dw	k_gtmain_hud_test_run_label
	xdef	g_gtmain_caption_qualify_entry
g_gtmain_caption_qualify_entry:
	dw	0
	dw	k_gtmain_hud_qualify_label
	dw	0
	xdef	g_gtmain_result_session_heading_ptr
g_gtmain_result_session_heading_ptr:
	dw	k_gtmain_hud_session_hdr
	xdef	g_gtmain_caption_course_name_entry
g_gtmain_caption_course_name_entry:
	dw	0
	xdef	g_gtmain_result_course_heading_ptr
g_gtmain_result_course_heading_ptr:
	dw	k_gtmain_hud_course_name_hdr
	dw	0
	dw	k_gtmain_hud_final_label
	dw	0
	dw	k_gtmain_hud_time_attack_label
	dw	0
	dw	k_gtmain_hud_time_trial_label
	dw	0
	dw	k_gtmain_hud_0_400m_label
	dw	0
	dw	k_gtmain_hud_0_1000m_label
	dw	0
	dw	k_gtmain_hud_max_speed_label
	dw	0
	dw	k_gtmain_hud_winner_label
	dw	0
	dw	k_gtmain_hud_car_name_hdr
	dw	0
	dw	k_gtmain_hud_result_label
	dw	0
	dw	k_gtmain_hud_time_result_label
	dw	0
	dw	k_gtmain_hud_final_result_label
	dw	0
	dw	k_gtmain_hud_point_standing_label
	xdef	g_gtmain_license_pass_fail_labels
g_gtmain_license_pass_fail_labels:
	dw	0
	dw	k_gtmain_hud_you_passed_label
	dw	0
	dw	k_gtmain_hud_you_failed_label
	dw	0
	dw	0
	xdef	g_gtmain_replay_blink_counter
g_gtmain_replay_blink_counter:
	dw	0
