	.include "asm/macros.inc"
	.include "constants/constants.inc"

	.section script_data, "aw"

	.align 2
	ptr_align
gFieldEffectScriptPointers::
	ptr_word gFieldEffectScript_ExclamationMarkIcon1      /* FLDEFF_EXCLAMATION_MARK_ICON*/
	ptr_word gFieldEffectScript_UseCutOnTallGrass         /* FLDEFF_USE_CUT_ON_GRASS*/
	ptr_word gFieldEffectScript_UseCutOnTree              /* FLDEFF_USE_CUT_ON_TREE*/
	ptr_word gFieldEffectScript_Shadow                    /* FLDEFF_SHADOW*/
	ptr_word gFieldEffectScript_TallGrass                 /* FLDEFF_TALL_GRASS*/
	ptr_word gFieldEffectScript_Ripple                    /* FLDEFF_RIPPLE*/
	ptr_word gFieldEffectScript_FieldMoveShowMon          /* FLDEFF_FIELD_MOVE_SHOW_MON*/
	ptr_word gFieldEffectScript_Ash                       /* FLDEFF_ASH*/
	ptr_word gFieldEffectScript_SurfBlob                  /* FLDEFF_SURF_BLOB*/
	ptr_word gFieldEffectScript_UseSurf                   /* FLDEFF_USE_SURF*/
	ptr_word gFieldEffectScript_GroundImpactDust          /* FLDEFF_DUST*/
	ptr_word gFieldEffectScript_UseSecretPowerCave        /* FLDEFF_USE_SECRET_POWER_CAVE*/
	ptr_word gFieldEffectScript_JumpTallGrass             /* FLDEFF_JUMP_TALL_GRASS*/
	ptr_word gFieldEffectScript_SandFootprints            /* FLDEFF_SAND_FOOTPRINTS*/
	ptr_word gFieldEffectScript_JumpBigSplash             /* FLDEFF_JUMP_BIG_SPLASH*/
	ptr_word gFieldEffectScript_Splash                    /* FLDEFF_SPLASH*/
	ptr_word gFieldEffectScript_JumpSmallSplash           /* FLDEFF_JUMP_SMALL_SPLASH*/
	ptr_word gFieldEffectScript_LongGrass                 /* FLDEFF_LONG_GRASS*/
	ptr_word gFieldEffectScript_JumpLongGrass             /* FLDEFF_JUMP_LONG_GRASS*/
	ptr_word gFieldEffectScript_UnusedGrass               /* FLDEFF_UNUSED_GRASS*/
	ptr_word gFieldEffectScript_UnusedGrass2              /* FLDEFF_UNUSED_GRASS_2*/
	ptr_word gFieldEffectScript_UnusedSand                /* FLDEFF_UNUSED_SAND*/
	ptr_word gFieldEffectScript_WaterSurfacing            /* FLDEFF_WATER_SURFACING*/
	ptr_word gFieldEffectScript_BerryTreeGrowthSparkle    /* FLDEFF_BERRY_TREE_GROWTH_SPARKLE*/
	ptr_word gFieldEffectScript_DeepSandFootprints        /* FLDEFF_DEEP_SAND_FOOTPRINTS*/
	ptr_word gFieldEffectScript_PokeCenterHeal            /* FLDEFF_POKECENTER_HEAL*/
	ptr_word gFieldEffectScript_UseSecretPowerTree        /* FLDEFF_USE_SECRET_POWER_TREE*/
	ptr_word gFieldEffectScript_UseSecretPowerShrub       /* FLDEFF_USE_SECRET_POWER_SHRUB*/
	ptr_word gFieldEffectScript_TreeDisguise              /* FLDEFF_TREE_DISGUISE*/
	ptr_word gFieldEffectScript_MountainDisguise          /* FLDEFF_MOUNTAIN_DISGUISE*/
	ptr_word gFieldEffectScript_NPCUseFly                 /* FLDEFF_NPCFLY_OUT*/
	ptr_word gFieldEffectScript_UseFly                    /* FLDEFF_USE_FLY*/
	ptr_word gFieldEffectScript_FlyIn                     /* FLDEFF_FLY_IN*/
	ptr_word gFieldEffectScript_QuestionMarkIcon          /* FLDEFF_QUESTION_MARK_ICON*/
	ptr_word gFieldEffectScript_FeetInFlowingWater        /* FLDEFF_FEET_IN_FLOWING_WATER*/
	ptr_word gFieldEffectScript_BikeTireTracks            /* FLDEFF_BIKE_TIRE_TRACKS*/
	ptr_word gFieldEffectScript_SandDisguisePlaceholder   /* FLDEFF_SAND_DISGUISE*/
	ptr_word gFieldEffectScript_UseRockSmash              /* FLDEFF_USE_ROCK_SMASH*/
	ptr_word gFieldEffectScript_UseDig                    /* FLDEFF_USE_DIG*/
	ptr_word gFieldEffectScript_SandPile                  /* FLDEFF_SAND_PILE*/
	ptr_word gFieldEffectScript_UseStrength               /* FLDEFF_USE_STRENGTH*/
	ptr_word gFieldEffectScript_ShortGrass                /* FLDEFF_SHORT_GRASS*/
	ptr_word gFieldEffectScript_HotSpringsWater           /* FLDEFF_HOT_SPRINGS_WATER*/
	ptr_word gFieldEffectScript_UseWaterfall              /* FLDEFF_USE_WATERFALL*/
	ptr_word gFieldEffectScript_UseDive                   /* FLDEFF_USE_DIVE*/
	ptr_word gFieldEffectScript_PokeballTrail             /* FLDEFF_POKEBALL_TRAIL*/
	ptr_word gFieldEffectScript_HeartIcon                 /* FLDEFF_HEART_ICON*/
	ptr_word gFieldEffectScript_Nop47                     /* FLDEFF_NOP_47*/
	ptr_word gFieldEffectScript_Nop48                     /* FLDEFF_NOP_48*/
	ptr_word gFieldEffectScript_AshPuff                   /* FLDEFF_ASH_PUFF*/
	ptr_word gFieldEffectScript_AshLaunch                 /* FLDEFF_ASH_LAUNCH*/
	ptr_word gFieldEffectScript_SweetScent                /* FLDEFF_SWEET_SCENT*/
	ptr_word gFieldEffectScript_SandPillar                /* FLDEFF_SAND_PILLAR*/
	ptr_word gFieldEffectScript_Bubbles                   /* FLDEFF_BUBBLES*/
	ptr_word gFieldEffectScript_Sparkle                   /* FLDEFF_SPARKLE*/
	ptr_word gFieldEffectScript_ShowSecretPowerCave       /* FLDEFF_SECRET_POWER_CAVE*/
	ptr_word gFieldEffectScript_ShowSecretPowerTree       /* FLDEFF_SECRET_POWER_TREE*/
	ptr_word gFieldEffectScript_ShowSecretPowerShrub      /* FLDEFF_SECRET_POWER_SHRUB*/
	ptr_word gFieldEffectScript_ShowCutGrass              /* FLDEFF_CUT_GRASS*/
	ptr_word gFieldEffectScript_FieldMoveShowMonInit      /* FLDEFF_FIELD_MOVE_SHOW_MON_INIT*/
	ptr_word gFieldEffectScript_UsePuzzleEffect           /* FLDEFF_USE_TOMB_PUZZLE_EFFECT*/
	ptr_word gFieldEffectScript_SecretBaseBootPC          /* FLDEFF_PCTURN_ON*/
	ptr_word gFieldEffectScript_HallOfFameRecord          /* FLDEFF_HALL_OF_FAME_RECORD*/
	ptr_word gFieldEffectScript_UseTeleport               /* FLDEFF_USE_TELEPORT*/
	ptr_word gFieldEffectScript_RayquazaSpotlight         /* FLDEFF_RAYQUAZA_SPOTLIGHT*/
	ptr_word gFieldEffectScript_DestroyDeoxysRock         /* FLDEFF_DESTROY_DEOXYS_ROCK*/
	ptr_word gFieldEffectScript_MoveDeoxysRock            /* FLDEFF_MOVE_DEOXYS_ROCK*/

gFieldEffectScript_ExclamationMarkIcon1::
	field_eff_callnative FldEff_ExclamationMarkIcon
	field_eff_end

gFieldEffectScript_UseCutOnTallGrass::
	field_eff_callnative FldEff_UseCutOnGrass
	field_eff_end

gFieldEffectScript_UseCutOnTree::
	field_eff_callnative FldEff_UseCutOnTree
	field_eff_end

gFieldEffectScript_Shadow::
	field_eff_callnative FldEff_Shadow
	field_eff_end

gFieldEffectScript_TallGrass::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect1, FldEff_TallGrass
	field_eff_end

gFieldEffectScript_Ripple::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect1, FldEff_Ripple
	field_eff_end

gFieldEffectScript_FieldMoveShowMon::
	field_eff_callnative FldEff_FieldMoveShowMon
	field_eff_end

gFieldEffectScript_Ash::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect1, FldEff_Ash
	field_eff_end

gFieldEffectScript_SurfBlob::
	field_eff_callnative FldEff_SurfBlob
	field_eff_end

gFieldEffectScript_UseSurf::
	field_eff_callnative FldEff_UseSurf
	field_eff_end

gFieldEffectScript_GroundImpactDust::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect0, FldEff_Dust
	field_eff_end

gFieldEffectScript_UseSecretPowerCave::
	field_eff_callnative FldEff_UseSecretPowerCave
	field_eff_end

gFieldEffectScript_JumpTallGrass::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect1, FldEff_JumpTallGrass
	field_eff_end

gFieldEffectScript_SandFootprints::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect0, FldEff_SandFootprints
	field_eff_end

gFieldEffectScript_JumpBigSplash::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect0, FldEff_JumpBigSplash
	field_eff_end

gFieldEffectScript_Splash::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect0, FldEff_Splash
	field_eff_end

gFieldEffectScript_JumpSmallSplash::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect0, FldEff_JumpSmallSplash
	field_eff_end

gFieldEffectScript_LongGrass::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect1, FldEff_LongGrass
	field_eff_end

gFieldEffectScript_JumpLongGrass::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect1, FldEff_JumpLongGrass
	field_eff_end

gFieldEffectScript_UnusedGrass::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect1, FldEff_UnusedGrass
	field_eff_end

gFieldEffectScript_UnusedGrass2::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect1, FldEff_UnusedGrass2
	field_eff_end

gFieldEffectScript_UnusedSand::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect0, FldEff_UnusedSand
	field_eff_end

gFieldEffectScript_WaterSurfacing::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect0, FldEff_WaterSurfacing
	field_eff_end

gFieldEffectScript_BerryTreeGrowthSparkle::
	field_eff_callnative FldEff_BerryTreeGrowthSparkle
	field_eff_end

gFieldEffectScript_DeepSandFootprints::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect0, FldEff_DeepSandFootprints
	field_eff_end

gFieldEffectScript_PokeCenterHeal::
	field_eff_loadfadedpal gSpritePalette_PokeballGlow
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect0, FldEff_PokecenterHeal
	field_eff_end

gFieldEffectScript_UseSecretPowerTree::
	field_eff_callnative FldEff_UseSecretPowerTree
	field_eff_end

gFieldEffectScript_UseSecretPowerShrub::
	field_eff_callnative FldEff_UseSecretPowerShrub
	field_eff_end

gFieldEffectScript_TreeDisguise::
	field_eff_callnative ShowTreeDisguiseFieldEffect
	field_eff_end

gFieldEffectScript_MountainDisguise::
	field_eff_callnative ShowMountainDisguiseFieldEffect
	field_eff_end

gFieldEffectScript_NPCUseFly::
	field_eff_callnative FldEff_NPCFlyOut
	field_eff_end

gFieldEffectScript_UseFly::
	field_eff_callnative FldEff_UseFly
	field_eff_end

gFieldEffectScript_FlyIn::
	field_eff_callnative FldEff_FlyIn
	field_eff_end

gFieldEffectScript_QuestionMarkIcon::
	field_eff_callnative FldEff_QuestionMarkIcon
	field_eff_end

gFieldEffectScript_FeetInFlowingWater::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect0, FldEff_FeetInFlowingWater
	field_eff_end

gFieldEffectScript_BikeTireTracks::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect0, FldEff_BikeTireTracks
	field_eff_end

gFieldEffectScript_SandDisguisePlaceholder::
	field_eff_callnative ShowSandDisguiseFieldEffect
	field_eff_end

gFieldEffectScript_UseRockSmash::
	field_eff_callnative FldEff_UseRockSmash
	field_eff_end

gFieldEffectScript_UseStrength::
	field_eff_callnative FldEff_UseStrength
	field_eff_end

gFieldEffectScript_UseDig::
	field_eff_callnative FldEff_UseDig
	field_eff_end

gFieldEffectScript_SandPile::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect0, FldEff_SandPile
	field_eff_end

gFieldEffectScript_ShortGrass::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect1, FldEff_ShortGrass
	field_eff_end

gFieldEffectScript_HotSpringsWater::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect1, FldEff_HotSpringsWater
	field_eff_end

gFieldEffectScript_UseWaterfall::
	field_eff_callnative FldEff_UseWaterfall
	field_eff_end

gFieldEffectScript_UseDive::
	field_eff_callnative FldEff_UseDive
	field_eff_end

gFieldEffectScript_PokeballTrail::
	field_eff_loadpal gSpritePalette_Pokeball
	field_eff_callnative FldEff_PokeballTrail
	field_eff_end

gFieldEffectScript_HeartIcon::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect0, FldEff_HeartIcon
	field_eff_end

gFieldEffectScript_Nop47::
	field_eff_callnative FldEff_Nop47
	field_eff_end

gFieldEffectScript_Nop48::
	field_eff_callnative FldEff_Nop48
	field_eff_end

gFieldEffectScript_AshPuff::
	field_eff_loadfadedpal_callnative gSpritePalette_Ash, FldEff_AshPuff
	field_eff_end

gFieldEffectScript_AshLaunch::
	field_eff_loadfadedpal_callnative gSpritePalette_Ash, FldEff_AshLaunch
	field_eff_end

gFieldEffectScript_SweetScent::
	field_eff_callnative FldEff_SweetScent
	field_eff_end

gFieldEffectScript_SandPillar::
	field_eff_loadfadedpal_callnative gSpritePalette_SandPillar, FldEff_SandPillar
	field_eff_end

gFieldEffectScript_Bubbles::
	field_eff_loadfadedpal_callnative gSpritePalette_GeneralFieldEffect0, FldEff_Bubbles
	field_eff_end

gFieldEffectScript_Sparkle::
	field_eff_loadfadedpal_callnative gSpritePalette_SmallSparkle, FldEff_Sparkle
	field_eff_end

gFieldEffectScript_ShowSecretPowerCave::
	field_eff_loadfadedpal_callnative gSpritePalette_SecretPower_Cave, FldEff_SecretPowerCave
	field_eff_end

gFieldEffectScript_ShowSecretPowerTree::
	field_eff_loadfadedpal_callnative gSpritePalette_SecretPower_Plant, FldEff_SecretPowerTree
	field_eff_end

gFieldEffectScript_ShowSecretPowerShrub::
	field_eff_loadfadedpal_callnative gSpritePalette_SecretPower_Plant, FldEff_SecretPowerShrub
	field_eff_end

gFieldEffectScript_ShowCutGrass::
	field_eff_loadfadedpal_callnative gSpritePalette_CutGrass, FldEff_CutGrass
	field_eff_end

gFieldEffectScript_FieldMoveShowMonInit::
	field_eff_callnative FldEff_FieldMoveShowMonInit
	field_eff_end

gFieldEffectScript_UsePuzzleEffect::
	field_eff_callnative FldEff_UsePuzzleEffect
	field_eff_end

gFieldEffectScript_SecretBaseBootPC::
	field_eff_callnative FldEff_SecretBasePCTurnOn
	field_eff_end

gFieldEffectScript_HallOfFameRecord::
	field_eff_loadfadedpal gSpritePalette_PokeballGlow
	field_eff_loadfadedpal_callnative gSpritePalette_HofMonitor, FldEff_HallOfFameRecord
	field_eff_end

gFieldEffectScript_UseTeleport::
	field_eff_callnative FldEff_UseTeleport
	field_eff_end

gFieldEffectScript_RayquazaSpotlight::
	field_eff_callnative FldEff_RayquazaSpotlight
	field_eff_end

gFieldEffectScript_DestroyDeoxysRock::
	field_eff_callnative FldEff_DestroyDeoxysRock
	field_eff_end

gFieldEffectScript_MoveDeoxysRock::
	field_eff_callnative FldEff_MoveDeoxysRock
	field_eff_end
