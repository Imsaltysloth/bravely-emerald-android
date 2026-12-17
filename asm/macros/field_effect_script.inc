@ The first .byte argument of each macro below is an index into gFieldEffectScriptFuncs

	.macro field_eff_loadtiles address:req
	.byte 0
	ptr32 \address
	.endm

	.macro field_eff_loadfadedpal address:req
	.byte 1
	ptr32 \address
	.endm

	.macro field_eff_loadpal address:req
	.byte 2
	ptr32 \address
	.endm

	.macro field_eff_callnative address:req
	.byte 3
	ptr32 \address
	.endm

	.macro field_eff_end
	.byte 4
	.endm

	.macro field_eff_loadgfx_callnative tiles_address:req, palette_address:req, function_address:req
	.byte 5
	ptr32 \tiles_address
	ptr32 \palette_address
	ptr32 \function_address
	.endm

	.macro field_eff_loadtiles_callnative tiles_address:req, function_address:req
	.byte 6
	ptr32 \tiles_address
	ptr32 \function_address
	.endm

	.macro field_eff_loadfadedpal_callnative palette_address:req, function_address:req
	.byte 7
	ptr32 \palette_address
	ptr32 \function_address
	.endm
