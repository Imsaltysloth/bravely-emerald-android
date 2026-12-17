#ifndef GUARD_PLATFORM_AUTOSAVE_H
#define GUARD_PLATFORM_AUTOSAVE_H


void Autosave_Frame(void);                    // call once per game-loop pass, on the game thread
void Autosave_SetIntervalMinutes(int minutes); // 0 turns the periodic save off
void Autosave_Request(void);                  // ask for a save at the next safe moment (any thread)
unsigned int Autosave_DoneCount(void);                 // increments after each requested save was attempted

#endif
