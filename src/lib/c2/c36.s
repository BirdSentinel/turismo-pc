; LIBC C36
	opt	c+,at-,m-
	include	"kernel.inc"

	xdef	strstr

	section	.text

strstr:
	bios	$a0,$24
