	.include "asm/macros/ptr.inc"

	.section script_data, "aw"

	.align 2
	ptr_align
gMysteryEventScriptCmdTable::
	ptr_word MEScrCmd_nop                 /* 0x00*/
	ptr_word MEScrCmd_checkcompat         /* 0x01*/
	ptr_word MEScrCmd_end                 /* 0x02*/
	ptr_word MEScrCmd_setmsg              /* 0x03*/
	ptr_word MEScrCmd_setstatus           /* 0x04*/
	ptr_word MEScrCmd_runscript           /* 0x05*/
	ptr_word MEScrCmd_initramscript       /* 0x06*/
	ptr_word MEScrCmd_setenigmaberry      /* 0x07*/
	ptr_word MEScrCmd_giveribbon          /* 0x08*/
	ptr_word MEScrCmd_givenationaldex     /* 0x09*/
	ptr_word MEScrCmd_addrareword         /* 0x0a*/
	ptr_word MEScrCmd_setrecordmixinggift /* 0x0b*/
	ptr_word MEScrCmd_givepokemon         /* 0x0c*/
	ptr_word MEScrCmd_addtrainer          /* 0x0d*/
	ptr_word MEScrCmd_enableresetrtc      /* 0x0e*/
	ptr_word MEScrCmd_checksum            /* 0x0f*/
	ptr_word MEScrCmd_crc                 /* 0x10*/
gMysteryEventScriptCmdTableEnd::
