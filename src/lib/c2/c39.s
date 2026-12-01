; LIBC C39
	opt	c+,at-,m-
	include	"kernel.inc"

	xdef	bcopy

	section	.text

bcopy:
	bios	$a0,$27
