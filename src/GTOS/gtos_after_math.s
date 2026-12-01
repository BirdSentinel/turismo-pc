; GTOS memory-card event handler table and key-repeat defaults after g_gtos_mc_event_mask (100 B, shared JP/US/EU).
	opt	c+
	xref	mc_event_sw_ioe
	xref	mc_event_sw_err
	xref	mc_event_sw_timeout
	xref	mc_event_sw_new
	xref	mc_event_hw_ioe
	xref	mc_event_hw_err
	xref	mc_event_hw_timeout
	xref	mc_event_hw_new
	xdef	k_gtos_mc_event_specs
	xdef	g_gtos_key_repeat_default
	xdef	g_gtos_pad_repeat_delay_us
	xdef	g_gtos_pad_repeat_delay_eu
	xdef	g_gtos_key_repeat_interval
	xdef	g_gtos_pad_repeat_interval_us
	xdef	g_gtos_pad_repeat_interval_eu
	section	.data
k_gtos_mc_event_specs:
	dw	$f0000011,$00000004,mc_event_sw_ioe
	dw	$f0000011,$00008000,mc_event_sw_err
	dw	$f0000011,$00000100,mc_event_sw_timeout
	dw	$f0000011,$00002000,mc_event_sw_new
	dw	$f4000001,$00000004,mc_event_hw_ioe
	dw	$f4000001,$00008000,mc_event_hw_err
	dw	$f4000001,$00000100,mc_event_hw_timeout
	dw	$f4000001,$00002000,mc_event_hw_new
g_gtos_key_repeat_default:
g_gtos_pad_repeat_delay_us:
g_gtos_pad_repeat_delay_eu:
	db	$1e
g_gtos_key_repeat_interval:
g_gtos_pad_repeat_interval_us:
g_gtos_pad_repeat_interval_eu:
	db	$0a,$00,$00
