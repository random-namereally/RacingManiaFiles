#ifndef DATAMANAGER_H
#define DATAMANAGER_H

// Game version for flair
#define GAME_VERSION "v0.3"
#define NAMESIZE 51
#define MAX_ENERGY 1000
#define MAX_MULT 10
#define MAX_RIVALS 20

#define MAX_TRACKS 25 // should be 12 but currently 10
#define DEBUG_MODE 1 // set to 0 if you don't want debug prints

#define LOAD_SUCCESS        0

#define G1MULT    0.50f
#define G2MULT    0.40f
#define G3MULT    0.30f
#define OPENMULT  0.20f

#define G1RACE        1
#define G2RACE        2
#define G3RACE        3
#define OPENRACE      0

#define LOAD_ERR_NULL       11
#define LOAD_ERR_MISSING    12

#define MAX_TRACK_LENGTH 2500
#define MAX_TRACK_CHANGES 30

#define GAMELENGTH 72
#define RACES_PER_TURN 3
#define RACERS_PER_RACE 10
#define RIVALS_PER_RACE (RACERS_PER_RACE-1)

#define BASE_FR_SPEED    850.0f
#define BASE_FR_STAMINA  600.0f
#define BASE_FR_POWER    400.0f
#define BASE_FR_GUTS     300.0f
#define BASE_FR_WIT      400.0f

#define BASE_PC_SPEED    750.0f
#define BASE_PC_STAMINA  500.0f
#define BASE_PC_POWER    600.0f
#define BASE_PC_GUTS     300.0f
#define BASE_PC_WIT      400.0f

#define BASE_LS_SPEED    750.0f
#define BASE_LS_STAMINA  500.0f
#define BASE_LS_POWER    700.0f
#define BASE_LS_GUTS     300.0f
#define BASE_LS_WIT      400.0f

#define BASE_EC_SPEED    750.0f
#define BASE_EC_STAMINA  500.0f
#define BASE_EC_POWER    800.0f
#define BASE_EC_GUTS     300.0f
#define BASE_EC_WIT      400.0f

#define TURF_SPEED_MULT    0.95f
#define TURF_STAMINA_MULT  1.05f
#define TURF_POWER_MULT    0.95f
#define TURF_GUTS_MULT     1.00f
#define TURF_WIT_MULT      1.00f

#define DIRT_SPEED_MULT    1.05f
#define DIRT_STAMINA_MULT  0.95f
#define DIRT_POWER_MULT    1.05f
#define DIRT_GUTS_MULT     1.00f
#define DIRT_WIT_MULT      1.00f


#define UNSET -1

typedef enum { //This essentially is an enum for ease of understanding in how the goto_scene works.
    SceneStartMenu,
    SceneStartCareer,
    SceneLoadCareer,
    SceneViewLeaderboard,
    SceneDebug,
    SceneBlackjack,
    SceneActionHub,
    SceneTrainingHub,
    SceneRaceHub,
    SceneEnding,
    SceneError,
    SceneExitGame,
    SceneTemplate,
} GameState;

typedef enum
{
  NotMandatory,
  Mandatory,
} RaceEligibilityStatus;

typedef enum
{
    IsCharacter,
    IsInteger,
} IsWhat;

// When pulling or pushing data you should use this so it's easier to read, rather than numbers which can work but may me illegible.
typedef enum
{
    NumCurrentEnergy,
    NumMaxEnergy,
    NumMood,

    NumSpeed,
    NumStamina,
    NumPower,
    NumGuts,
    NumWit,

    NumSpeedMult,
    NumStaminaMult,
    NumPowerMult,
    NumGutsMult,
    NumWitMult,

    NumFrontrunnerAffinity,
    NumPacechaserAffinity,
    NumLatesurgerAffinity,
    NumEndcloserAffinity,

    NumDirtAffinity,
    NumTurfAffinity,

    NumSprintAffinity,
    NumMileAffinity,
    NumMediumAffinity,
    NumLongAffinity,

    NumPopularity,
    NumFans,

    NumHasNightOwl,
    NumHasSlacker,
    NumHasSlowMetabolism,
    NumHasMigraine,
    NumHasDrySkin,
    NumHasPracticePoor,


    // Trainer stats
    NumCash,
    NumDebt,
    NumDebtLimit,
    NumCreditScore,
    NumRaceTurnID,
    NumRaceSlotID,
}Pass;

// Start of input structs and enums

    // Status of  input
    typedef enum
    {
        IntValid = 10,
        IntInvalidNotInteger = 11,
        IntInvalidTooLow = 12,
        IntInvalidTooHigh = 13,
        IntEOF = 19,
        CharValid = 20,
        CharTruncatedAndEmpty = 21,
        CharTruncated = 22,
        CharEmpty = 23,
        CharEOF = 29,
    }InputStatus;

    typedef enum
    {
        InputInt = 1,
        InputChar = 2,
    }InputType;

    typedef struct {
        int choice;
        char name[NAMESIZE];
        int confirm;
        int choices;
        InputType type;
        InputStatus status;
    } MenuInputs;

// End of input structs and enums

typedef struct
 {
    // Name of racer racer
    char name[NAMESIZE];
    int is_trainee_named;

    int current_energy;
    int max_energy;
    int mood;

    int speed;
    int stamina;
    int power;
    int guts;
    int wit;

    float speed_multiplier;
    float stamina_multiplier;
    float power_multiplier;
    float guts_multiplier;
    float wit_multiplier;

    int frontrunner_affinity;
    int pacechaser_affinity;
    int latesurger_affinity;
    int endcloser_affinity;

    int dirt_affinity;
    int turf_affinity;

    int sprint_affinity;
    int mile_affinity;
    int medium_affinity;
    int long_affinity;

    int popularity;
    int fans;

    int has_night_owl;
    int has_slacker;
    int has_slow_metabolism;
    int has_migraine;
    int has_dry_skin;
    int has_practice_poor;
} Racer;

typedef struct
 {
    char name[NAMESIZE];
    int is_trainer_named;

    int cash;
    int debt;
    int debt_limit;
    int credit_score;

    int raceslotid;
 } Trainer;

typedef struct {
    int turn;
    int biweek;
    int month;
    int season;
    int year;
    char char_biweek[NAMESIZE];
    char char_month[NAMESIZE];
    char char_season[NAMESIZE];
    char char_year[NAMESIZE];
} Date;

// Start of Track and race data structs

    typedef struct { // These are the instructions for making the track
        int id;
        int elevation[MAX_TRACK_CHANGES][2]; // format for all of this is
        int curve[MAX_TRACK_CHANGES][2];
        int left_width[MAX_TRACK_CHANGES][2];
        int right_width[MAX_TRACK_CHANGES][2];
    } TrackMapData;

    typedef struct { // These are the data for each track which may be used outside of a race
        char name[NAMESIZE];
        int id;
        int length;
        int ground;
        int prestige; //Open<G3<G2<G1 from lowest to highest
        int stamina_check;//1-3 from bad to meh to fit
        int power_check;//1-3 from bad to meh to fit
        int guts_check;//1-3 from bad to meh to fit
        int fan_requirement;
        int fan_reward;
        int race_requirement; // Used to lookup if player has won a different race so 2 will go to the 2nd race in the special racelist
        int entered;          // If player is in the race (Entered, Not Entered, Mandatory, Blocked, Was Entered, Was mandatory)
        int scheduled_turn[3];   // turn it happens in (so we know where to place it)
    } TrackMetaData; // Lighter data that all a player needs to see

    typedef struct { // Data of each racer in a race

        char name[NAMESIZE];
        int popularity;
        int strategy;
        int racewit; // used in wit checks
        int track_segment;

        // display only
        int racespeed;
        int racestamina;
        int racepower;
        int raceguts;

        float meters_ran;
        float meters_left;
        int final_rank;
        int final_time; // final_time = tick * TICK_SCALE

        // Steering data

        float current_angle; // Angle best near 0 to be more efficient
        float max_angle_change; // Determined by power
        // while angle_change is determined by power, proccing change is determined by wit
        // low wit means racer will veer off and have their 'meter_change' go down
        // float meter_change = CurrVelocity*AngleEfficiency
        // float angle_efficiency = (90.0f - fabsf(current_angle)) / 90.0f; //fabsf is abs for floats that aren't doubles

        float current_velocity;
        float efficient_velocity; // EV = base_velocity * (speed* EFFICIENCT_VELOCITY_SCALE)
        float target_velocity; // target velocity = EF * Segment_mult
        // float base_veloctity = tracklength * BASE_VELOCITY_SCALE

        // position_mult
        // float inefficiency = (CV/EV + EEB)
        // float stamina_cost = CV/Eff
        // currentt_stamina - stamina_cost

        float current_acceleration;
        float max_acc_change; // determined by power
        // while it is determined by power, proccing is determined by wit

        float current_stamina;
        float max_stamina;

        // gut boosts
        float early_efficiency_boost;
        float early_max_acc_boost;
        float early_max_angle_boost;

        float spurt_penalty_reduction; // Reduces Exhaustion penalty if in spurt // float tired_penalty = 0.5f + spurt_penalty_reduction
        float spurt_velocity_boost; // added after all calculations to give minimum speed
        float spurt_target_velocity_boost; // allows them to be faster
        float spurt_max_acc_boost; // allows them to rapidly gain speed faster

        float challenge_velocity_boost; //
        float challenge_acc_boost;

        int is_late; // start of every race, depending on wit, every tacer is hit with a check
        int is_rushed; // if in challenge, depending on wit, racer is hit with a check
    } RaceRacerData;

    typedef struct { // This is the track itself once loaded
        int id;
        float elevation[MAX_TRACK_LENGTH]; // format for all of this is
        float curve[MAX_TRACK_LENGTH];
    } TrackSimData;

    typedef struct {
        RaceRacerData racer[20];
        TrackSimData tracksimdata;
        int slot;
    } RaceSimData;

// End of track and race data structs

// GAMEDATA an important struct holding all the most important data of the game

typedef struct {
    Racer trainee;
    Trainer trainer;
    Date date;
    Racer rival[MAX_RIVALS];
    TrackMetaData trackmetadata[MAX_TRACKS];
    TrackMetaData *sorted_metadata[GAMELENGTH][RACES_PER_TURN];
    TrackMapData trackmapdata[MAX_TRACKS];
    RaceSimData racesimdata;
    int rain_chance;
} GameData; //All data that needs to be funneled out of the game.

// DIAGNOSTICS empty rn, probably holds diagnostic data, implement lest

typedef struct {
    int addmemberlater;
} Diagnostics;

// Function declarations

// Game functions
void initialize_game(GameData *gamedata, RaceSimData *racesimdata); // God-initialize struct for anything needed to be initialized at the start of the game
void increment_turn(Date *date); // Increments turn by 1 and updates all date data

// Stat updaters
void update_racer_stat(Racer *racer, Pass stat_type, float modifier); //update_racer_stat(&racer, stat_type, modifier);
void update_trainer_stat(Trainer *trainer, Pass stat_type, int modifier); //update_trainer_stat(&trainer, stat_type, modifier);
void update_racer_name(Racer *racer, const char* input); //update_racer_name(&racer, input);
void update_trainer_name(Trainer *trainer, const char* input);

// Inpit handlers
void reset_inputs(MenuInputs *inputs);
int input_integer(int min, int max, int *input);
int input_character(char *input);
int clamp(int value, int low, int high);
float fclamp(float value, float low, float high);
int round_up(float input);

// Compilers and sorters for racedata
void metadata_compiler(GameData *gamedata);
void mapdata_compiler(GameData *gamedata);
void rival_compiler(GameData *gamedata);
int load_track_metadata(TrackMetaData *meta, int i);
int load_track_mapdata(TrackMapData *map, int i);
int load_racer_rival(Racer *map, int i);

#endif
