#ifndef SAVESYSTEM_H
#define SAVESYSTEM_H

#include "DataManager.h"

// Slot 0 is the autosave, slots 1..SAVE_SLOT_COUNT are manual slots.
#define SAVE_SLOT_AUTO      0
#define SAVE_SLOT_COUNT     3
#define SAVE_FORMAT_VERSION 1
#define SAVE_DIR            "saves"   // relative to the working directory, same as "tracks/"

// Return codes (kept away from LOAD_ERR_* = 11, 12)
typedef enum
{
    SAVE_OK          = 0,
    SAVE_ERR_ARGS    = 31, // bad slot, NULL pointer, or game data that is out of range
    SAVE_ERR_IO      = 32, // could not create folder / write / rename
    SAVE_ERR_MISSING = 33, // no save in that slot
    SAVE_ERR_CORRUPT = 34, // checksum mismatch, truncated, missing or invalid field
    SAVE_ERR_VERSION = 35, // save was made by a newer game version
} SaveResult;

// What a "Load Career" menu needs to show one slot
typedef struct
{
    int  exists;                  // a file (or backup) is there
    int  valid;                   // and it loaded cleanly
    Date date;                    // fully filled in (strings included) when valid
    char trainee_name[NAMESIZE];
    char trainer_name[NAMESIZE];
    int  cash;
    int  fans;
} SaveSummary;

// Writes gamedata to a slot. Safe against crashes mid-write (temp file + backup).
int  save_game(const GameData *gamedata, int slot);

// Loads a slot into gamedata. gamedata is only touched if the whole file is valid.
// Internally calls initialize_game(), so tracks/pointers are rebuilt properly.
int  load_game(GameData *gamedata, int slot);

// Reads just enough of a slot to display it in a menu.
int  get_save_summary(int slot, SaveSummary *out);

// Deletes a slot (file, backup and temp file).
int  delete_save(int slot);

// Short human readable message for a SaveResult
const char *save_error_text(int code);

#endif
