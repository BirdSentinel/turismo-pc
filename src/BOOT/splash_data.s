; Extracted @(#)GT-ZIP boot splash images.
	opt	c+
	xdef	k_boot_splash_main_gtzip
	xdef	k_boot_splash_sub_gtzip
	opt	c-
	if	def(VERSION_US)
	opt	c+
	xdef	k_boot_splash_eu_warning_gtzip
	opt	c-
	elseif	def(VERSION_EU)
	opt	c+
	xdef	k_boot_splash_eu_warning_gtzip
	opt	c-
	endif
	opt	c+

	section	.data

	cnop	0,4
k_boot_splash_main_gtzip:
	include	"content/boot_splash_main.inc"

	opt	c-
	if	def(VERSION_US)
	opt	c+
	cnop	0,4
k_boot_splash_eu_warning_gtzip:
	include	"content/boot_splash_eu_warning.inc"
	opt	c-
	elseif	def(VERSION_EU)
	opt	c+
	cnop	0,4
k_boot_splash_eu_warning_gtzip:
	include	"content/boot_splash_eu_warning.inc"
	opt	c-
	endif
	opt	c+

	cnop	0,4
k_boot_splash_sub_gtzip:
	opt	c-
	if	def(VERSION_US)
	opt	c+
	include	"content/boot_splash_sub_us.inc"
	opt	c-
	elseif	def(VERSION_EU)
	opt	c+
	include	"content/boot_splash_sub_eu.inc"
	opt	c-
	else
	opt	c+
	include	"content/boot_splash_sub_jp.inc"
	opt	c-
	endif
	opt	c+
