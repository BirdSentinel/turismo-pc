; LIBAPI A68
	opt	c+,at-,m-
	include	"kernel.inc"

	xdef	rename

	section	.text

rename:
	bios	$b0,$44
