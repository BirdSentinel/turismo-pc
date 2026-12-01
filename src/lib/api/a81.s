; LIBAPI A81
	opt	c+,at-,m-
	include	"kernel.inc"

	xdef	Krom2RawAdd

	section	.text

Krom2RawAdd:
	bios	$b0,$51
