#include"GameHeaders.h"

static void sort_metadata(GameData *gamedata);
static void match_data_id(GameData *gamedata);

// Initializes all values needed for game startup (WIP)
void initialize_game(GameData *gamedata, RaceSimData *racesimdata)
{
    memset(gamedata, 0, sizeof(GameData));
    memset(racesimdata, 0, sizeof(RaceSimData));

    gamedata->trainee = (Racer) // My hands bled without complex literals or whatever the tutorial said, this looks cleaner too
    {
        .name = "Error: No name",
        .is_trainee_named = 0,

        .current_energy = 100,
        .max_energy = 100,
        .mood = 6,

        .speed = 50,
        .stamina = 50,
        .power = 50,
        .guts = 50,
        .wit = 50,

        .speed_multiplier = 1,
        .stamina_multiplier = 1,
        .power_multiplier = 1,
        .guts_multiplier = 1,
        .wit_multiplier = 1,

        .frontrunner_affinity = 3,
        .pacechaser_affinity = 3,
        .latesurger_affinity = 3,
        .endcloser_affinity = 3,

        .dirt_affinity = 3,
        .turf_affinity = 3,

        .sprint_affinity = 3,
        .mile_affinity = 3,
        .medium_affinity = 3,
        .long_affinity = 3,

        .popularity = 0,
        .fans = 0,

        // Debuffs
        .has_night_owl= 0,
        .has_slacker = 0,
        .has_slow_metabolism = 0,
        .has_migraine = 0,
        .has_dry_skin = 0,
        .has_practice_poor = 0,
    };

    gamedata->trainer = (Trainer)
    {
        .name = "Error: No name",
        .is_trainer_named = 0,
        .cash = 0,
        .debt = 0,
        .debt_limit = 0,
        .credit_score = 0,
        .raceslotid = UNSET,
    };

    gamedata->date = (Date)
    {
        .turn = 1,
        .biweek = 1,
        .month = 1,
        .season = 1,
        .year = 1,
    };


    strncpy(gamedata->date.char_biweek, "Early", NAMESIZE - 1);
    gamedata->date.char_biweek[NAMESIZE - 1] = '\0';

    strncpy(gamedata->date.char_month, "Jan", NAMESIZE - 1);
    gamedata->date.char_month[NAMESIZE - 1] = '\0';

    strncpy(gamedata->date.char_season, "Winter", NAMESIZE - 1);
    gamedata->date.char_season[NAMESIZE - 1] = '\0';

    strncpy(gamedata->date.char_year, "Junior", NAMESIZE - 1);
    gamedata->date.char_season[NAMESIZE - 1] = '\0';

    metadata_compiler(gamedata);
    sort_metadata(gamedata);
    mapdata_compiler(gamedata);
    rival_compiler(gamedata);
}


void increment_turn(Date *date)
{
    date->turn++;

    int t = date->turn;

    date->biweek = ((t - 1) % 2) + 1; // 1 to 2

    date->month  = (((t - 1) % 24) / 2) + 1; // 1 to 12

    int m = date->month;

    date->season = (( m - 1) / 3) + 1; // 1 to 4

    date->year   = ((t - 1) / 24) + 1; // 1 to 3


    // String initialization
    const char *biweeks[] = {"ERROR", "Early", "Late", "     "};
    const char *months[] = {"ERROR", "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec", "   "};
    const char *seasons[] = {"ERROR ", "Winter", "Spring", "Summer", "Fall  ", "      "};
    const char *year[] = {"ERROR  ", "Junior ", "Classic", "Senior ", "     "};

    // Update date displays
    strncpy(date->char_biweek, biweeks[date->biweek], NAMESIZE - 1);
    date->char_biweek[NAMESIZE - 1] = '\0';

    strncpy(date->char_month, months[date->month], NAMESIZE - 1);
    date->char_month[NAMESIZE - 1] = '\0';

    strncpy(date->char_season, seasons[date->season], NAMESIZE - 1);
    date->char_season[NAMESIZE - 1] = '\0';

    strncpy(date->char_year, year[date->year], NAMESIZE - 1);
    date->char_year[NAMESIZE - 1] = '\0';
}

int clamp(int value, int low, int high)
    { return value < low ? // Is value less than low?
            low : value > high ? // If true return lowerbound, if not check if value higher than high
                high : value;  // If true return high, if not return initial value
    }

void update_racer_stat(Racer *racer, Pass stat_type, float modifier)
{
    int rounded = round_up(modifier);

    switch (stat_type)
    {
        // Racer well-being
        case NumCurrentEnergy:          racer->current_energy       = clamp(racer->current_energy + rounded, 0, racer->max_energy); break;
        case NumMaxEnergy:              racer->max_energy           = clamp(racer->max_energy + rounded, 1, MAX_ENERGY);            break;

        case NumMood:                   racer->mood                 = clamp(racer->mood + rounded, 0, 7);                           break;

        // Racing stats
        case NumSpeed:                  racer->speed                = clamp(racer->speed + rounded, 0, 1200);                       break;
        case NumStamina:                racer->stamina              = clamp(racer->stamina + rounded, 0, 1200);                     break;
        case NumPower:                  racer->power                = clamp(racer->power + rounded, 0, 1200);                       break;
        case NumGuts:                   racer->guts                 = clamp(racer->guts + rounded, 0, 1200);                        break;
        case NumWit:                    racer->wit                  = clamp(racer->wit + rounded, 0, 1200);                         break;

        // Multipliers
        case NumSpeedMult:              racer->speed_multiplier     = clamp(racer->speed_multiplier + rounded, 0, MAX_MULT);        break;
        case NumStaminaMult:            racer->stamina_multiplier   = clamp(racer->stamina_multiplier + rounded, 0, MAX_MULT);      break;
        case NumPowerMult:              racer->power_multiplier     = clamp(racer->power_multiplier + rounded, 0, MAX_MULT);        break;
        case NumGutsMult:               racer->guts_multiplier      = clamp(racer->guts_multiplier + rounded, 0, MAX_MULT);         break;
        case NumWitMult:                racer->wit_multiplier       = clamp(racer->wit_multiplier + rounded, 0, MAX_MULT);          break;

        // Affinities
        case NumFrontrunnerAffinity:    racer->frontrunner_affinity = clamp(racer->frontrunner_affinity + rounded, 1, 7);           break;
        case NumPacechaserAffinity:     racer->pacechaser_affinity  = clamp(racer->pacechaser_affinity + rounded, 1, 7);            break;
        case NumLatesurgerAffinity:     racer->latesurger_affinity  = clamp(racer->latesurger_affinity + rounded, 1, 7);            break;
        case NumEndcloserAffinity:      racer->endcloser_affinity   = clamp(racer->endcloser_affinity + rounded, 1, 7);             break;

        case NumDirtAffinity:           racer->dirt_affinity        = clamp(racer->dirt_affinity + rounded, 1, 7);                  break;
        case NumTurfAffinity:           racer->turf_affinity        = clamp(racer->turf_affinity + rounded, 1, 7);                  break;

        case NumSprintAffinity:         racer->sprint_affinity      = clamp(racer->sprint_affinity + rounded, 1, 7);                break;
        case NumMileAffinity:           racer->mile_affinity        = clamp(racer->mile_affinity + rounded, 1, 7);                  break;
        case NumMediumAffinity:         racer->medium_affinity      = clamp(racer->medium_affinity + rounded, 1, 7);                break;
        case NumLongAffinity:           racer->long_affinity        = clamp(racer->long_affinity + rounded, 1, 7);                  break;

        // Miscellaneous
        case NumPopularity:             racer->popularity = clamp(racer->popularity + rounded, 0, 1000);                             break;
        case NumFans:                   racer->fans = clamp(racer->fans + rounded, 0, 999999999);                                   break;

        // Debuffs
        case NumHasNightOwl:            racer->has_night_owl         = clamp(racer->has_night_owl, 0, 1);                           break;
        case NumHasSlacker:             racer->has_slacker           = clamp(racer->has_slacker, 0, 1);                             break;
        case NumHasSlowMetabolism:      racer->has_slow_metabolism   = clamp(racer->has_slow_metabolism, 0, 1);                     break;
        case NumHasMigraine:            racer->has_migraine          = clamp(racer->has_migraine, 0, 1);                            break;
        case NumHasDrySkin:             racer->has_dry_skin          = clamp(racer->has_dry_skin, 0, 1);                            break;
        case NumHasPracticePoor:        racer->has_practice_poor     = clamp(racer->has_practice_poor, 0, 1);                       break;

        // Error
        default: break;
    }
}

void update_trainer_stat(Trainer *trainer, Pass stat_type, int modifier)
// update_trainer_stat(&trainer, NumCash, +1)
{
    int rounded = round_up(modifier);

    switch (stat_type)
    {

        // Trainer finance
        case NumCash:                   trainer->cash               = clamp(trainer->cash + rounded, 0, 100000); break;
        case NumDebt:                   trainer->debt               = clamp(trainer->debt + rounded, 0, 100000); break;
        case NumDebtLimit:              trainer->debt_limit         = clamp(trainer->debt_limit + rounded, 0, 100000); break;
        case NumCreditScore:            trainer->credit_score       = clamp(trainer->credit_score + rounded, 0, 100000); break;
        case NumRaceSlotID:             trainer->raceslotid           = modifier; break;

        //Error
        default: break;
    }
}

void update_racer_name(Racer *racer, const char *input)
{
    strncpy(racer->name, input, sizeof(racer->name) - 1);
    racer->name[sizeof(racer->name) - 1] = '\0';
}

void update_trainer_name(Trainer *trainer, const char *input)
{
    strncpy(trainer->name, input, sizeof(trainer->name) - 1);
    trainer->name[sizeof(trainer->name) - 1] = '\0';
}


// Technically not robust, but we will move to raylib anyway so who cares //floats crashes it but raylib vrochacho
int input_integer(int min, int max, int *input)
{
    int pass = scanf("%d", input);

    // Clear input
    int i;
    while ((i = getchar()) != '\n' && i != -1);

    // Classifies inputs
    if (pass == EOF) return IntEOF;
    if (pass == 0)   return IntInvalidNotInteger;
    if (*input < min) return IntInvalidTooLow;
    if (*input > max) return IntInvalidTooHigh;

    return IntValid;
}

int input_character(char *input)
{
    // 1. Initialization of function
    // Note: NAMESIZE is a DEFINED at 51
    char temp[NAMESIZE]={0}; // Temporary holder of input
    int truncated = 0, empty = 0; // Classifies inputs for custom confirm handling

    if (fgets(temp, sizeof(temp), stdin) == NULL) return CharEOF; // Gets input from user

    // 2. Alter input to standard. Ie no leading or trailing spaces
    // with a terminator at the very end of the string

    // a. Truncate check and flush if triggered
    if(strchr(temp, '\n')==0)
    {
        int c; while ((c = getchar()) != '\n' && c != EOF); // Flushes stdin of uncaptured data
        truncated++; // This like sets truncated to true
    }


    // b. Removes leading spaces

        // isspace handles most non-printing characters
        // Unsigned char is due to possible emoji use (Can our code even show it?)
        while(isspace((unsigned char)temp[0])||(unsigned char)temp[0] == 0xA0 )
        {
           memmove(temp, temp+1, strlen(temp));
        }

    // c. Replaces first trailing space with terminator

        int i = strlen(temp)-1;
        while (i>=0 && (isspace((unsigned char)temp[i])||(unsigned char)temp[i] == 0xA0)) //So like emojis kills stuff with no unsigned char, I was thinking since Ascii is defnitely not complete so there must be more and this is like whatchacallit beyond that so i wondered how c handles it and yeaah it sucks
        {i--;} temp[i+1]='\0'; // Same shtick as earlier, removes trailing spaces

    // d. if string is empty place warning
    if (strlen(temp)==0) empty++; //Sets empty to true


    strncpy(input, temp, NAMESIZE); // Places temp into input after cleaning and classification

    // Final Verdict
    if (truncated + empty == 2) {return CharTruncatedAndEmpty;} // If the string is truncated yet empty
    if (truncated == 1) {return CharTruncated;} // If the string is truncated but has character
    if (empty == 1) {return CharEmpty;} // If the string has nothing inside except for terminator
    return CharValid; // If no flags are triggered
}


void reset_inputs(MenuInputs *inputs)
{
    inputs->choice = 0;
    inputs->name[0] = '\0';
    inputs->type = -1;
    inputs->confirm = 0;
    inputs->status = 0;
}

int round_up(float input)
{
    if (input==0) return 0;
    return (input > 0) ? (int)ceilf(input) : (int)floorf(input);
}

void metadata_compiler(GameData *gamedata)
{
    if (DEBUG_MODE)
    {
        char cwd[100];
        if (_getcwd(cwd, sizeof(cwd)) != NULL)
        {
        printf("Current working directory: %s\n", cwd);
        }
    }


    for (int i = 0; i < MAX_TRACKS; i++)
    {
        int result = load_track_metadata(gamedata->trackmetadata, i);

        if (DEBUG_MODE)
        {
        if (result == LOAD_ERR_NULL)      { printf("Error: TrackMetaData is NULL!\n"); }
        else if (result == LOAD_ERR_MISSING) { printf("Error: tracks/track.%d.meta : missing!\n", i); }
        else if (result == LOAD_SUCCESS)  { printf("Success: tracks/track.%d.meta loaded.\n", i); }
        }
    }
}

int load_track_metadata(TrackMetaData *meta, int i)
{
    if (meta == NULL || i < 0)  {   return LOAD_ERR_NULL;   }

    char path[64];
    snprintf(path, sizeof(path), "tracks/track.%d.meta", i);

    FILE *fp = fopen(path, "r");
    if (fp == NULL) {   return LOAD_ERR_MISSING;    }

    // 1. Line 1: Race name (supports spaces)
    fgets(meta[i].name, sizeof(meta[i].name), fp);

    meta[i].name[strcspn(meta[i].name, "\r\n")] = '\0';

    // 2. Next 10 integers before scheduled_turn[3] (includes entered)
    fscanf(fp, "%d %d %d %d %d %d %d %d %d %d %d",
                &meta[i].id,                &meta[i].length,            &meta[i].ground,
                &meta[i].prestige,          &meta[i].stamina_check,     &meta[i].power_check,
                &meta[i].guts_check,        &meta[i].fan_requirement,   &meta[i].fan_reward,
                &meta[i].race_requirement,  &meta[i].entered);

    // 3. Scheduled turn array of 3
    for (int t = 0; t < 3; t++)
    {   fscanf(fp, "%d", &meta[i].scheduled_turn[t]);   }

    fclose(fp);
    return LOAD_SUCCESS;
}


static void sort_metadata(GameData *gamedata)
{
    // So this checks all the tracks
    for (int i = 0; i < MAX_TRACKS; i++)
    {
        // Creates a local pointer of the metadata
        TrackMetaData *track = &gamedata->trackmetadata[i];

        // If there's no data then skip
        if (track->id == 0) continue;

        // Each track has up to 3 scheduled turns, one a year
        for (int s = 0; s < 3; s++)
        {



            // Data validation part


            int turn = track->scheduled_turn[s];

            // from index-1 to index-0 because c codes starts at 0
            int t = turn - 1;
            if (turn < 1 || turn > GAMELENGTH) continue; // If it's 0 or out of bounds, skips

            int duplicate = 0; // duplicate 0s or out of bounds don't trigger so it's alright
            for (int r = 0; r < RACES_PER_TURN; r++) {
                if (gamedata->sorted_metadata[t][r] == track) {
                    duplicate = 1;
                    break;
                }
            }
            if (duplicate) continue; // skips if duplicate schedule found

            // bruteforce find empty slot, it's only 10 slots done at startup so it's fine...
            // 10*120+ tracks... c is fast, optimization KILLS
            int sorted = 0; // Checker
            for (int e = 0; e < RACES_PER_TURN; e++)
            {
                if (gamedata->sorted_metadata[t][e] == NULL)
                {
                    gamedata->sorted_metadata[t][e] = track;
                    sorted = 1; // Says that they found an empty spot
                    break;
                }
            }
            // If the sort fails, it's probably full
            if (!sorted) {printf("ERROR: Turn %d is full! %s of track.%d.meta not sorted into sorted_metadata\n", turn, track->name, i);}
        }
    }
}

void mapdata_compiler(GameData *gamedata)
{

    for (int i = 0; i < MAX_TRACKS; i++)
    {
        int result = load_track_mapdata(gamedata->trackmapdata, i);

        if (DEBUG_MODE)
        {
        if (result == LOAD_ERR_NULL)      { printf("Error: TrackMapData is NULL!\n"); }
        else if (result == LOAD_ERR_MISSING) { printf("Error: tracks/track.%d.map : missing!\n", i); }
        else if (result == LOAD_SUCCESS)  { printf("Success: tracks/track.%d.map loaded.\n", i); }
        }
    }

    match_data_id(gamedata);
}

int load_track_mapdata(TrackMapData *map, int i)
{

    if (map == NULL || i < 0)   {   return LOAD_ERR_NULL;   }

    char path[64];
    snprintf(path, sizeof(path), "tracks/track.%d.map", i);

    FILE *fp = fopen(path, "r");
    if (fp == NULL) {   return LOAD_ERR_MISSING;    }

    // 1. Scan the id!
    fscanf(fp, " %d", &map[i].id);

    // 2. all of these have the same format
    // the first element is the change relative to previous, the second is how many tracks it applies to.

    // a. elevation changes
    for (int x = 0; x < MAX_TRACK_CHANGES; x++)
    {   fscanf(fp, " %d %d",  &map[i].elevation[x][0], &map[i].elevation[x][1]);    }

    // b. curve changes
    for (int x = 0; x < MAX_TRACK_CHANGES; x++)
    {   fscanf(fp, " %d %d", &map[i].curve[x][0], &map[i].curve[x][1]);             }

    // c. width of track from center to left

    for (int x = 0; x < MAX_TRACK_CHANGES; x++)
    {   fscanf(fp, " %d %d", &map[i].left_width[x][0], &map[i].left_width[x][1]);   }

    // d. width of track from center to right

    for (int x = 0; x < MAX_TRACK_CHANGES; x++)
    {   fscanf(fp, " %d %d", &map[i].right_width[x][0], &map[i].right_width[x][1]); }

    fclose(fp);
    return LOAD_SUCCESS;

}

static void match_data_id(GameData *gamedata)
{
    for (int i = 0; i < MAX_TRACKS; i++)
    {
        //initialize both
        TrackMetaData *meta = &gamedata->trackmetadata[i];
        TrackMapData  *map  = &gamedata->trackmapdata[i];

        if (meta->id == 0 || map->id == 0) continue;  // skip empty ones

        if (meta->id != map->id)
        {printf("Warning: track.%d.meta id=%d, track.%d.map id=%d\n", i, meta->id, i, map->id);}

    }
}

void rival_compiler(GameData *gamedata)
{

    for (int i = 0; i < MAX_RIVALS; i++)
    {
        int result = load_racer_rival(gamedata->rival, i);

        if (DEBUG_MODE)
        {
        if (result == LOAD_ERR_NULL)            { printf("Error: Rival is NULL!\n"); }
        else if (result == LOAD_ERR_MISSING)    { printf("Error: rivals/rival.%d : missing!\n", i); }
        else if (result == LOAD_SUCCESS)        { printf("Success: rivals/rival.%d loaded.\n", i); }
        }
    }
}

int load_racer_rival(Racer *rival, int i)
{
    if (rival == NULL || i < 0)
    {
        return LOAD_ERR_NULL;
    }

    char path[64];
    snprintf(path, sizeof(path), "rivals/rival.%d", i);

    FILE *fp = fopen(path, "r");
    if (fp == NULL) {   return LOAD_ERR_MISSING;    }

    // 1. Line 1: Rival name (supports spaces)
    fgets(rival[i].name, sizeof(rival[i].name), fp);

    rival[i].name[strcspn(rival[i].name, "\r\n")] = '\0';

    // 2. Multipliers of the rivals
    fscanf(fp, "%f %f %f %f %f",
                &rival[i].speed_multiplier,
                &rival[i].stamina_multiplier,
                &rival[i].power_multiplier,
                &rival[i].guts_multiplier,
                &rival[i].wit_multiplier);

        // 3. Main 6 integers
    fscanf(fp, "%d %d %d %d %d %d %d %d %d %d",
                &rival[i].frontrunner_affinity,
                &rival[i].pacechaser_affinity,
                &rival[i].latesurger_affinity,
                &rival[i].endcloser_affinity,

                &rival[i].dirt_affinity,
                &rival[i].turf_affinity,

                &rival[i].sprint_affinity,
                &rival[i].mile_affinity,
                &rival[i].medium_affinity,
                &rival[i].long_affinity);

    fclose(fp);
    return LOAD_SUCCESS;
}
