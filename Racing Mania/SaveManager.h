#ifndef SAVESYSTEM_H
#define SAVESYSTEM_H

#include "DataManager.h"

/* Slot 0 is the autosave, slots 1..SAVE_SLOT_COUNT are manual slots. */
#define SAVE_SLOT_AUTO      0
#define SAVE_SLOT_COUNT     3
#define SAVE_FORMAT_VERSION 1
#define SAVE_DIR            "saves"

#ifndef NAMESIZE
#define NAMESIZE            MAX_NAME_LEN
#endif

#ifndef MAX_ENERGY
#define MAX_ENERGY          300
#endif

#ifndef MAX_MULT
#define MAX_MULT            10.0f
#endif

#ifndef UNSET
#define UNSET               (-1)
#endif

#ifndef RACES_PER_TURN
#define RACES_PER_TURN      8
#endif

#ifndef GAMELENGTH
#define GAMELENGTH          MAX_TURNS
#endif

#ifndef GAME_VERSION
#define GAME_VERSION        "1.0.0"
#endif

#ifndef DEBUG_MODE
#define DEBUG_MODE          0
#endif

typedef enum {
    SAVE_OK          = 0,
    SAVE_ERR_ARGS    = 31,
    SAVE_ERR_IO      = 32,
    SAVE_ERR_MISSING = 33,
    SAVE_ERR_CORRUPT = 34,
    SAVE_ERR_VERSION = 35
} SaveResult;

typedef struct {
    int  exists;
    int  valid;
    Date date;
    char trainee_name[NAMESIZE];
    char trainer_name[NAMESIZE];
    int  cash;
    int  fans;
} SaveSummary;

int save_game(const GameData *gamedata, int slot);
int load_game(GameData *gamedata, int slot);
int get_save_summary(int slot, SaveSummary *out);
int delete_save(int slot);
const char *save_error_text(int code);

#endif /* SAVESYSTEM_H */
