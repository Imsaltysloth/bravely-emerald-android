/* Pointer-width helpers for data that C reads as structures (see docs/PORT64.md). */
/* On the GBA (and the 32-bit builds) a pointer field is 4 bytes. With PORT64 defined (--defsym) it is */
/* 8 bytes and aligned to 8, exactly like the C compiler lays out the same struct on a 64-bit target. */
	.ifndef PTR_INC_INCLUDED
	.set PTR_INC_INCLUDED, 1

	.ifdef PORT64
	.equiv VOICE_SIZE, 24   /* sizeof(struct ToneData) */
	.else
	.equiv VOICE_SIZE, 12
	.endif

	/* Align the start of a table or struct that contains pointers. */
	.macro ptr_align
	.ifdef PORT64
	.balign 8
	.else
	.balign 4
	.endif
	.endm

	/* One pointer field: aligned to its own size, so the padding C inserts before it appears by itself. */
	.macro ptr_word value:req
	.ifdef PORT64
	.balign 8
	.quad \value
	.else
	.4byte \value
	.endif
	.endm

	/* Pad the end of a struct that contains pointers, so arrays of it have C's stride. */
	.macro ptr_struct_end
	.ifdef PORT64
	.balign 8
	.endif
	.endm

	/* A pointer embedded in a byte stream (song tracks): pointer wide, not aligned. */
	.macro ptr_raw value:req
	.ifdef PORT64
	.8byte \value
	.else
	.4byte \value
	.endif
	.endm

	/* Four bytes of padding where a pointer-sized field is only half used. */
	.macro ptr_pad4
	.ifdef PORT64
	.space 4
	.endif
	.endm

	/* A 4-byte word in a script stream that holds an address (or any 32-bit constant). */
	/* PORT64: the word is written at startup from the ptr32tab table (src/platform/port64_patch.c), */
	/* because the linker cannot put a 32-bit absolute address into a shared library. */
	.macro ptr32 value:req
	.ifdef PORT64
9998:	.4byte 0
	.pushsection ptr32tab,"aw"
	.balign 8
	.quad 9998b
	.quad \value
	.popsection
	.else
	.4byte \value
	.endif
	.endm

	.endif
