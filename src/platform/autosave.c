// Autosave for the overworld. Runs on the game's own thread (called from AgbMain's loop), never from the
// app thread, so it can't race with the game's state. It writes the same save as Start > Save, but only when
// the game is idle in the overworld, and never over a different save file.
#include "global.h"
#include "main.h"
#include "constants/characters.h"
#include "save.h"
#include "script.h"
#include "overworld.h"
#include "fieldmap.h"
#include "load_save.h"
#include "new_game.h"
#include "battle_pike.h"
#include "battle_pyramid.h"
#include "trainer_hill.h"
#include "field_player_avatar.h"
#include "platform/autosave.h"
#include "vita/vita_platform.h"
#include <stdio.h>
extern char *getenv(const char *);
extern int atoi(const char *);

extern struct PlayerAvatar gPlayerAvatar;
extern void Platform_StoreSaveFile(void);
extern void Platform_BackupSaveFile(void);

static volatile u32 sRequested;      // set from the app thread (going to background)
static volatile u32 sDoneCount;      // bumped when a requested save was attempted
static u32 sIntervalFrames;          // 0 = periodic saving off
static u32 sFramesSinceSave;
static bool8 sDirty;                 // the game has run since the last save

void Autosave_SetIntervalMinutes(int minutes)
{
    sIntervalFrames = minutes > 0 ? (u32)minutes * 60u * 60u : 0u;
}

void Autosave_Request(void)
{
    sRequested = 1;
}

unsigned int Autosave_DoneCount(void)
{
    return sDoneCount;
}

static int sLastReason;
static bool8 IsSafeToSave(void)
{
    sLastReason = 0;
    if (gFlashMemoryPresent != TRUE)
    {
        sLastReason = 1;
        return FALSE;
    }
    if (gMain.callback2 != CB2_Overworld || gMain.inBattle)
    {
        sLastReason = 2;
        return FALSE;
    }
    // A new game over an existing save: only a manual save may replace it. An empty file has nothing to lose.
    if (gDifferentSaveFile == TRUE && gSaveFileStatus != SAVE_STATUS_EMPTY)
    {
        sLastReason = 3;
        return FALSE;
    }
    if (gSaveBlock2Ptr->playerName[0] == EOS || gSaveBlock2Ptr->playerName[0] == 0)
    {
        sLastReason = 4;
        return FALSE;
    }                     // before the player has been named
    if (ArePlayerFieldControlsLocked() || ScriptContext_IsEnabled())
    {
        sLastReason = 5;
        return FALSE;
    }                     // menu, text box or script running
    if (gPlayerAvatar.tileTransitionState != T_NOT_MOVING)
    {
        sLastReason = 6;
        return FALSE;
    }                     // mid-step
    if (IsOverworldLinkActive() == TRUE)
    {
        sLastReason = 7;
        return FALSE;
    }
    if (InBattlePyramid_() || InBattlePike() || InTrainerHillChallenge())
    {
        sLastReason = 8;
        return FALSE;
    }                     // these modes save differently
    return TRUE;
}

static void DoAutosave(void)
{
    Platform_BackupSaveFile();            // keep the previous file as .bak
    SaveMapView();
    if (gDifferentSaveFile == TRUE)
    {
        HandleSavingData(SAVE_OVERWRITE_DIFFERENT_FILE); // first save into an empty file
        if (!gDamagedSaveSectors)
            gDifferentSaveFile = FALSE;
    }
    else
    {
        HandleSavingData(SAVE_NORMAL);
    }
    if (!gDamagedSaveSectors)
    {
        Platform_StoreSaveFile();
        fprintf(stderr, "autosave: saved\n");
    }
    else
    {
        fprintf(stderr, "autosave: write failed, nothing stored\n");
    }
    sFramesSinceSave = 0;
    sDirty = FALSE;
}

void Autosave_Frame(void)
{
    static bool8 sEnvChecked;

    if (!sEnvChecked)
    {
        const char *e = getenv("BE_AUTOSAVE_SECONDS"); // testing aid

        sEnvChecked = TRUE;
        if (e != NULL && atoi(e) > 0)
            sIntervalFrames = (u32)atoi(e) * 60u;
    }
    sDirty = TRUE;
    if (sFramesSinceSave < 0xFFFFFFF0u)
        sFramesSinceSave++;

    if (sRequested)
    {
        if (IsSafeToSave())
            DoAutosave();
        sRequested = 0;
        sDoneCount++;
        return;
    }
    if (sIntervalFrames != 0 && sFramesSinceSave >= sIntervalFrames)
    {
        if (IsSafeToSave())
            DoAutosave();
        else if ((sFramesSinceSave % 300) == 0)
            fprintf(stderr, "autosave: waiting (reason %d: 1 flash 2 not overworld 3 other save file 4 no name 5 locked/script 6 moving 7 link 8 special mode)\n", sLastReason);
    }
}
