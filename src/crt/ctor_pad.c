/* Padding slots between __CTOR_LIST__ and __DTOR_LIST__ in Polyphony's mini-CRT. */

asm("	.comm	_ctor_pad0, 4\n");
