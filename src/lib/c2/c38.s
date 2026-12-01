; LIBC C38
	opt	c+,at-,m-
	include	"kernel.inc"

	xdef	tolower

	section	.text

tolower:
	bios	$a0,$26
