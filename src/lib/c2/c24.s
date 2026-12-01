; LIBC C24
	opt	c+,at-,m-
	include	"kernel.inc"

	xdef	strncmp

	section	.text

strncmp:
	bios	$a0,$18
