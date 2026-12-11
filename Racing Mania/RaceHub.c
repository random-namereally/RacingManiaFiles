#include "GameHeaders.h"

#define STAMINA_SCALE            60.0f

#define ACCEL_SCALE              0.0025f

#define ANGLE_SCALE              0.0025f

#define EARLY_EFFICIENCY         0.006f
#define EARLY_ACCEL              0.0003f
#define EARLY_ANGLE              0.0005f

#define SPURT_EFFICIENCY         0.0010f
#define SPURT_VELOCITY           0.005f
#define SPURT_TARGET_VELOCITY    0.015f
#define SPURT_MAX_ACCEL          0.0005f

#define CHALLENGE_VELOCITY       0.015f
#define CHALLENGE_ACCEL          0.0005f

#define EFFICIENT_VELOCITY_SCALE 1.0f
#define LATE_ROLL_SCALE          0.10f
#define SEGMENT_ROLL_SCALE       0.10f
#define CHALLENGE_ROLL_SCALE     0.10f
#define RUSHED_ROLL_SCALE        0.10f

#define LATE_CURE_SUCCESS        500
#define RUSHED_CURE_SUCCESS      500
#define SEGMENT_AWARE_SUCCESS    500
#define CHALLENGE_AWARE_SUCCESS  500

#define EXHAUSTION_POINT         15.0f
#define EXHAUSTED_MULT           0.5f

#define BASE_VELOCITY            0.80f

#define BASE_STAMINA_COST        0.05f

#define SEGMENT_EARLY            1
#define SEGMENT_MIDDLE           2
#define SEGMENT_SPURT            3

#define EARLY_PROGRESS_MAX       0.15f
#define MIDDLE_PROGRESS_MAX      0.65f

#define EARLY_FR_MULT            1.20f
#define MIDDLE_FR_MULT           1.00f
#define SPURT_FR_MULT            0.90f

#define EARLY_PC_MULT            1.05f
#define MIDDLE_PC_MULT           1.05f
#define SPURT_PC_MULT            0.90f

#define EARLY_LS_MULT            0.85f
#define MIDDLE_LS_MULT           0.95f
#define SPURT_LS_MULT            1.15f

#define EARLY_EC_MULT            0.65f
#define MIDDLE_EC_MULT           0.95f
#define SPURT_EC_MULT            1.25f

#define G1MULT    0.50f
#define G2MULT    0.40f
#define G3MULT    0.30f
#define OPENMULT  0.20f
#define MAIDMULT  0.10f

#define G1RACE        5
#define G2RACE        4
#define G3RACE        3
#define OPENRACE      2
#define MAIDEN        1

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

typedef enum
{
    RaceSelect,
    RaceGoBack,
    RaceOverview,
    RaceConfigure,
    RaceRender,
    RaceSimulate,
    RaceAftermath,
    RaceActual,
    RaceTurnDone
} RaceHubState;

typedef enum
{
    ZEROSTRAT,
    FRSTRAT,
    PCSTRAT,
    LSSTRAT,
    ECSTRAT,
} STRAT;

static void draw_race_select(int turn, int viewable, GameData *gamedata, MenuInputs *input);
static int execute_race_select(MenuInputs *input, GameData *gamedata, int viewable, int turn, int *slot);
static int race_select(GameData *gamedata, int turn, int *slot);
static void draw_race_overview(int turn, int slot, GameData *gamedata, MenuInputs *input);
static int execute_race_overview(MenuInputs *input, GameData *gamedata,int turn,int slot);
static int race_overview(GameData *gamedata, int turn, int slot);
static int race_configure(GameData *gamedata, RaceSimData *racesimdata, int turn, int slot);
static void load_racesimdata(GameData *gamedata, RaceSimData *racesimdata, int turn, int slot);
static void load_racersimdata(GameData *gamedata, RaceSimData *racesimdata, int turn, int slot);
static void map_to_sim(int input[MAX_TRACK_CHANGES][2], float output[MAX_TRACK_LENGTH], int track_length);
static int  roll_affinity(GameData *gamedata, int n);
static void assign_base_stats(int strat, float *speed, float *stamina, float *power, float *guts, float *wit);
static void assign_stat_ground_mults(int ground, float *speed_ground_mult, float *stamina_ground_mult, float *power_ground_mult, float *guts_ground_mult, float *wit_ground_mult);
static void assign_stat_mults(GameData *gamedata, float *speed_mult, float *stamina_mult, float *power_mult, float *guts_mult, float *wit_mult, int n);
static void assign_prestige_mults(int prestige, float *prestige_mult);
static void load_race_racerdata(Racer *racer, TrackMetaData *meta, RaceRacerData *racerdata, int strat);
static void draw_bet_overview(int max_choices, int slot, GameData *gamedata, MenuInputs *input);
static int  execute_bet_overview(MenuInputs *input, GameData *gamedata, int max_choice);
static char *strat_name(int strat);
static void draw_choose_strategy(int min, int max, GameData *gamedata, MenuInputs *input);
static int  execute_choose_strategy(MenuInputs *input, GameData *gamedata);
static int race_actual(GameData *gamedata);
static int race_simulate(RaceSimData *sim, TrackMetaData *meta, int *chosen_racer);
static void race_render(GameData *gamedata, TrackMetaData *meta, int *chosen_racer);
static int race_aftermath(GameData *gamedata);

int main_race_hub(GameData *gamedata)
{

    int turn = gamedata->date.turn-1;
    int slot = 0;
    int current_scene = RaceSelect;

    while (1)
    {
        switch (current_scene)
        {

            case RaceSelect:    current_scene = race_select(gamedata, turn, &slot);   break;
            case RaceOverview:  current_scene = race_overview(gamedata, turn, slot);           break;

            case RaceConfigure: current_scene = race_configure(gamedata, &gamedata->racesimdata, turn, slot);                               break;
            case RaceActual:    current_scene = race_actual(gamedata); break;

            case RaceAftermath: current_scene = race_aftermath(gamedata);                               break;
            case RaceTurnDone:  return 0;
            case RaceGoBack:    return 1;

            default:
                exit(1);
        }
    }
}

static int race_select(GameData *gamedata, int turn, int *slot)
{

    MenuInputs input;
    reset_inputs(&input);

    int viewable = 1;

    gamedata->trainer.raceslotid = UNSET;

    for (int slot = 0; slot < RACES_PER_TURN; slot++)
    {
        TrackMetaData *track = gamedata->sorted_metadata[turn][slot];

        if (track == NULL || track->id == 0) continue;

        if (track->entered==Mandatory)
        {
            gamedata->trainer.raceslotid = slot;
        }
        viewable++;
    }


    draw_race_select(1, viewable, gamedata, &input);
    std_get_int(1, viewable, &input, gamedata, draw_race_select, std_status_msg);
    return execute_race_select(&input, gamedata, viewable, turn, slot);

}

static int race_actual(GameData *gamedata)
{
    int turn = gamedata->date.turn - 1;
    int slot = gamedata->racesimdata.slot;
    TrackMetaData *meta = gamedata->sorted_metadata[turn][slot];
    RaceSimData *sim = &gamedata->racesimdata;
    int total_racers = RACERS_PER_RACE;
    int has_passed = 0;
    int ticks = 0;
    int i = 0;
    int chosen_racer = 0;
    clear_screen();



    // Wit check to see if they start LATE
    while (i < total_racers)
    {
        // 0 to 15% chance of starting late and you need 1000 wit to not be late EVER
        int late_chance = 150 - ((sim->racer[i].racewit * 150) / 1000);

        if (((rand() % 1000) + 1) <= late_chance) // Roll between 0 and 1000
        {
            sim->racer[i].is_late = 1;
        }
        i++;
    }

    std_header(gamedata->sorted_metadata[turn][slot]->name);

    // Actual race simulation loop
    while (has_passed < total_racers && ticks < 12000)
    {
        has_passed += race_simulate(sim, meta, &chosen_racer);
        race_render(gamedata, meta, &chosen_racer);
        Sleep(1);
        ticks++;
    }

    clear_screen();

    // Race result and rankings
    std_header("Race Finished!");
    for (int rank = 1; rank <= RACERS_PER_RACE; rank++)
    {
        for (int i = 0; i < RACERS_PER_RACE; i++)
        {
            if (sim->racer[i].final_rank == rank)
            {
                printf("%-3d. %s\n", rank, sim->racer[i].name);
                break;
            }
        }
    }

    std_prompt("to continue", 0, 0);
    getflush();

    return RaceAftermath;

}

static int race_simulate(RaceSimData *sim, TrackMetaData *meta, int *chosen_racer)
{
    // 1. check if race is over
    int finished = 0;
    for (int i = 0; i < RACERS_PER_RACE; i++)
    {   if (sim->racer[i].final_rank > 0) finished++; } // A final rank of over 0 means they've been ranked and are done

    if (finished >= RACERS_PER_RACE) return 0;

    // 2. find a racer
    int pick = rand() % RACERS_PER_RACE;
    while (sim->racer[pick].final_rank > 0)
    {   pick = (pick + 1) % RACERS_PER_RACE; }// Pick a racer that is not done with the race

    // 3. load racer to use
    RaceRacerData *racer = &sim->racer[pick]; // load said unfinished racer
    *chosen_racer = pick;

    // 4. load relevant values

    // minimum viable requirement to check if is_late is cured
    float racewit                   = (float)racer->racewit;
    float is_late                   = racer->is_late;
    float is_rushed                 = racer->is_rushed;

    if (is_late) {if((rand()%1000)+(racewit*LATE_ROLL_SCALE)>=LATE_CURE_SUCCESS) is_late = 0; else return 0;}
    if (is_late) {if((rand()%1000)+(racewit*RUSHED_ROLL_SCALE)>=RUSHED_CURE_SUCCESS) is_late = 0; else return 0;}

    float current_velocity              = racer->current_velocity;
    float target_velocity               = racer->target_velocity;
    float current_stamina               = racer->current_stamina;
    float current_acceleration          = racer->current_acceleration;
    float max_acc_change                = racer->max_acc_change;
    float current_angle                 = racer->current_angle;
    float max_angle_change              = racer->max_angle_change;
    float efficient_velocity            = racer->efficient_velocity;
    float early_efficiency_boost        = racer->early_efficiency_boost;
    float early_max_acc_boost           = racer->early_max_acc_boost;
    float early_max_angle_boost         = racer->early_max_angle_boost;
    float spurt_penalty_reduction       = racer->spurt_penalty_reduction;
    float spurt_velocity_boost          = racer->spurt_velocity_boost;
    float spurt_target_velocity_boost   = racer->spurt_target_velocity_boost;
    float spurt_max_acc_boost           = racer->spurt_max_acc_boost;
    float challenge_velocity_boost      = racer->challenge_velocity_boost;
    float challenge_acc_boost           = racer->challenge_acc_boost;
    float exhaustion_penalty            = EXHAUSTED_MULT;

    float inefficiency                  = 1.0f;
    float stamina_cost                  = 0.0f;



    // 5.Check position and roll if racer is aware of their position

    float progress = racer->meters_ran / (float)meta->length;
    float segment_mult = 1.0f;
    int track_segment = 0;

    // Check where the racer is in the track, which segment
    if      (progress <= EARLY_PROGRESS_MAX)    {   track_segment = SEGMENT_EARLY;  }
    else if (progress <= MIDDLE_PROGRESS_MAX)   {   track_segment = SEGMENT_MIDDLE; }
    else                                        {   track_segment = SEGMENT_SPURT;  }

    int segment_aware = (rand()%1000)+(racewit*SEGMENT_ROLL_SCALE);
    if (segment_aware>=SEGMENT_AWARE_SUCCESS)
    {

        // if aware then change segment mult depending on segment location
        switch (racer->strategy)
        {
        case FRSTRAT:
            if (track_segment == SEGMENT_EARLY)  segment_mult = EARLY_FR_MULT;
            if (track_segment == SEGMENT_MIDDLE) segment_mult = MIDDLE_FR_MULT;
            if (track_segment == SEGMENT_SPURT)  segment_mult = SPURT_FR_MULT;
            break;

        case PCSTRAT:
            if (track_segment == SEGMENT_EARLY)  segment_mult = EARLY_PC_MULT;
            if (track_segment == SEGMENT_MIDDLE) segment_mult = MIDDLE_PC_MULT;
            if (track_segment == SEGMENT_SPURT)  segment_mult = SPURT_PC_MULT;
            break;

        case LSSTRAT:
            if (track_segment == SEGMENT_EARLY)  segment_mult = EARLY_LS_MULT;
            if (track_segment == SEGMENT_MIDDLE) segment_mult = MIDDLE_LS_MULT;
            if (track_segment == SEGMENT_SPURT)  segment_mult = SPURT_LS_MULT;
            break;

        case ECSTRAT:
            if (track_segment == SEGMENT_EARLY)  segment_mult = EARLY_EC_MULT;
            if (track_segment == SEGMENT_MIDDLE) segment_mult = MIDDLE_EC_MULT;
            if (track_segment == SEGMENT_SPURT)  segment_mult = SPURT_EC_MULT;
            break;
        }

        // update target_velocity for aware racer
        target_velocity = efficient_velocity * segment_mult;
    }

    // 6. Roll if racer is aware of their rivals
    int j = 0, rivals_seen = 0;
    int challenge_aware = (rand()%1000)+(racewit*CHALLENGE_ROLL_SCALE);

    if (challenge_aware>=CHALLENGE_AWARE_SUCCESS)
    {
        // Check if in challenge mode by looking at all racers and determining gap
        while (rivals_seen < RACERS_PER_RACE)
        {
            j = (j + 1) % RACERS_PER_RACE;
            rivals_seen++;
            if (j == pick) continue;

            float gap = racer->meters_ran - sim->racer[j].meters_ran;

            // If close
            if (gap > -10.0f && gap < 10.0f)
            {
                // Challenge boosts
                current_velocity += racer->challenge_velocity_boost;
                max_acc_change  += racer->challenge_acc_boost;

                // Roll for rushed
                is_rushed = ((rand() % 1000) < (5 - ((racewit * 5) / 1000)));

                // Get out to prevent multiple boosts
                rivals_seen = RACERS_PER_RACE;
            }
        }

    }


    // 7. apply segment bonuses

    if (track_segment == SEGMENT_EARLY)    {   stamina_cost    -= racer->early_efficiency_boost;   }
    if (track_segment == SEGMENT_SPURT)
    {
        target_velocity += racer->spurt_target_velocity_boost;
        max_acc_change  += racer->spurt_max_acc_boost;
        if (current_stamina < EXHAUSTION_POINT) {   exhaustion_penalty += racer->spurt_penalty_reduction;  }
    }


    if (current_stamina <= EXHAUSTION_POINT) {target_velocity *= exhaustion_penalty;}

    // phase 3
    // fake stats such that low wit racers make mistakes in judgement
    float angle_spread      = 0.40f * (1.0f         - fclamp(racewit/1000.0f, 0.0f, 1.0f));
    float fake_angle        = current_angle         * (1.0f + ((((rand() % 1000) / 1000.0f) - 0.5f) * angle_spread));
    float velocity_spread   = 0.40f * (1.0f         - fclamp(racewit/1000.0f, 0.0f, 1.0f));
    float fake_velocity     = current_velocity  * (1.0f + ((((rand() % 1000) / 1000.0f) - 0.5f) * velocity_spread));

    // Check angle and act accordingly to keep it near 0
    if (fake_angle < 0)
    {current_angle += fclamp(max_angle_change, 0, fabsf(fake_angle));}
    if (fake_angle > 0)
    {current_angle -= fclamp(max_angle_change, 0, fabsf(fake_angle));}

    current_angle = fclamp(current_angle, -90, 90);

    float angle_efficiency = (90.0f - fabsf(current_angle)) / 90.0f; // running parallel to the track is the most efficient

    // Check velocity and act accordingly to keep it near target velocity
    float error = target_velocity - fake_velocity;

    if (error > target_velocity * 0.02f)
    current_acceleration += max_acc_change;
    else if (error < -target_velocity * 0.02f)
    current_acceleration -= max_acc_change;

    current_velocity += current_acceleration;
    current_acceleration *= 0.90f;

    if (current_velocity<=(target_velocity*0.10f)) current_velocity=(target_velocity*0.10f);
    if (current_velocity < 5) current_velocity = 5;

    if (efficient_velocity==0.0f) efficient_velocity += 1.0f;
    inefficiency = (current_velocity/efficient_velocity);
    stamina_cost = BASE_STAMINA_COST*current_velocity*inefficiency;

    float meter_change = current_velocity * angle_efficiency / 100;
    if (meter_change<0.0f) meter_change = 0.0f;

    current_stamina -= stamina_cost;
    if (current_stamina < 0) current_stamina = 0;

    racer->meters_ran  += meter_change;
    racer->meters_left  = meta->length - racer->meters_ran;


    // phase 4
    racer->current_velocity     = current_velocity;
    racer->current_stamina      = current_stamina;
    racer->current_acceleration = current_acceleration;
    racer->current_angle        = current_angle;
    racer->target_velocity      = target_velocity;
    racer->track_segment        = track_segment;
    racer->is_late              = is_late;
    racer->is_rushed            = is_rushed;

    // phase 5
    if (racer->meters_ran >= meta->length) {racer->final_rank = finished + 1;  racer->meters_ran += 1000.0f*(10-racer->final_rank); return 1;   }

    return 0;
}

static void race_render(GameData *gamedata, TrackMetaData *meta, int *chosen_racer)
{
    RaceSimData *sim = &gamedata->racesimdata;

    // 1. Sort distance
    int order[RACERS_PER_RACE];
    for (int i = 0; i < RACERS_PER_RACE; i++)   {   order[i] = i;   }

    for (int i = 0; i < RACERS_PER_RACE; i++)
    {
        int position = i;
        float meters = sim->racer[i].meters_ran;

        while (position > 0 && sim->racer[order[position - 1]].meters_ran < meters)
        {
            order[position] = order[position - 1];
            position--;
        }
        order[position] = i;
    }

    // 2. Print

    printf("\033[4;1H");

    for (int rank = 0; rank < RACERS_PER_RACE; rank++)
    {
        RaceRacerData *racer = &sim->racer[order[rank]];

        printf("\033[2K");

        printf("%-2d. %-27s", rank + 1, racer->name);

                float stamina = racer->current_stamina / racer->max_stamina;

        if (racer->is_late)             { printf("[  LATE  ] ");    }
        else if (stamina <= 0.0f)       { printf("[  DOWN  ] ");    }
        else if (racer->is_rushed)      { printf("[ RUSHED ] ");    }
        else if (stamina >= 0.90f)      { printf("[  PEAK  ] ");    }
        else if (stamina >= 0.70f)      { printf("[  GOOD  ] ");    }
        else if (stamina >= 0.60f)      { printf("[  FINE  ] ");    }
        else if (stamina >= 0.40f)      { printf("[  OKAY  ] ");    }
        else                            { printf("[  WORN  ] ");    }

        if (racer->meters_ran >= meta->length)
        {
            printf("| %6sFINISHED  ", "");
            if (racer->final_rank == 1) printf("1st place|");
            if (racer->final_rank == 2) printf("2nd place|");
            if (racer->final_rank == 3) printf("3rd place|");
            if (racer->final_rank == 4) printf("4th place|");
            if (racer->final_rank == 5) printf("5th place|");
        }

        else
        {
            printf("|%4.0fm | Vel:%3.0f | Ang:%3.1f |", racer->meters_ran, racer->current_velocity, racer->current_angle);
        }




        printf("\n");
    }
}

static void draw_race_select(int min, int viewable, GameData *gamedata, MenuInputs *input)
{
    int GoBack = viewable;
    viewable--;
    int turn = gamedata->date.turn-1;

    clear_screen();
    std_header("Race Select");

    for (int slot = 0; slot < viewable; slot++)
    {
        TrackMetaData *track = gamedata->sorted_metadata[turn][slot];
        if (track == NULL || track->id == 0) continue;
        printf("%d. %s  %dm  %d reward  %d requirement\n",
               slot+1, track->name, track->length, track->fan_reward, track->fan_requirement);
    }

    if (viewable == 0)
    printf("No races scheduled for this turn.\n");

    printf("%d. Go back\n", GoBack);

    printf("\n%s\n", LINE70);

    std_prompt("Selection", 1, viewable + 1);
}

static int execute_race_select(MenuInputs *input, GameData *gamedata, int viewable, int turn, int *slot)
{
    int GoBack = viewable;

    if (input->choice < viewable)      {*slot = input->choice - 1;return RaceOverview;}
    if (input->choice == GoBack)        {return RaceGoBack;}

    printf("\n\n[Error: No code to execute. Check execute() or min and max?]");
    return SceneError;
}

static int race_overview(GameData *gamedata, int turn, int slot)
{
    MenuInputs input;
    reset_inputs(&input);

    draw_race_overview(turn, slot, gamedata, &input);
    std_get_int(1, 2, &input, gamedata, draw_race_overview, std_status_msg);
    return execute_race_overview(&input, gamedata, turn, slot);
}

static void draw_race_overview(int turn, int slot, GameData *gamedata, MenuInputs *input)
{
    TrackMetaData *track = gamedata->sorted_metadata[turn][slot];

    // Check if the trainer has mandatory race
    int scheduled_slot = gamedata->trainer.raceslotid;
    int has_mandatory = (scheduled_slot != UNSET);
    TrackMetaData *mandatory_track = NULL;
    if (has_mandatory) mandatory_track = gamedata->sorted_metadata[turn][scheduled_slot];
    int meets_fan_min = (gamedata->trainee.fans >= track->fan_requirement);

    clear_screen();

    std_header(track->name);

    // Race Oveview
    printf("Length: %dm   Ground: %d   Prestige: %d\n",     track->length, track->ground, 6-track->prestige);
    printf("Checks   Stamina: %d   Power: %d   Guts: %d\n", track->stamina_check, track->power_check, track->guts_check);
    printf("Fans: Need %d   Reward +%d (Current: %d)\n",    track->fan_requirement, track->fan_reward, gamedata->trainee.fans);

    //
    if (has_mandatory && track->entered != Mandatory)
    {
        printf("\nMandatory Race: %s\n", mandatory_track->name);
    }

    printf("\n");

    // Start or not
    if (has_mandatory && track->entered!=Mandatory){printf("1. Cannot Start [Mandatory race scheduled]");}

    else if (!meets_fan_min)
    {
        printf("1. Cannot Start [Need more fans: %d / %d]", gamedata->trainee.fans, track->fan_requirement);
    }

    else {printf("1. Start race");}

    printf("\n");
    printf("2. go back");

    printf("\n%s\n", LINE70);

    std_prompt("Selection", 1, 2);
}
static int execute_race_overview(MenuInputs *input, GameData *gamedata, int turn, int slot)
{
    if (input->choice == 2) return RaceSelect;

    TrackMetaData *track = gamedata->sorted_metadata[turn][slot];
    int meets_fan_min = (gamedata->trainee.fans >= track->fan_requirement);
    int has_mandatory = (gamedata->trainer.raceslotid != UNSET);

    // If a mandatory race exists this turn, only the mandatory race can start
    if (has_mandatory && track->entered != Mandatory) return RaceOverview;
    if (!meets_fan_min)                               return RaceOverview;

    return RaceConfigure;
}

static int race_configure(GameData *gamedata, RaceSimData *racesimdata, int turn, int slot)
{
    MenuInputs input;
    reset_inputs(&input);
    racesimdata->slot = slot;

    // Compute how much they can afford to BET
    input.choices = 2;
    Trainer *trainer = &gamedata->trainer;
    if (trainer->cash >= 50)   input.choices++;
    if (trainer->cash >= 100)  input.choices++;
    if (trainer->cash >= 250)  input.choices++;
    if (trainer->cash >= 500)  input.choices++;
    if (trainer->cash >= 1000) input.choices++;
    if (trainer->cash >= 2000) input.choices++;

    draw_bet_overview(1, input.choices, gamedata, &input);
    std_get_int(1, input.choices, &input, gamedata, draw_bet_overview, std_status_msg);
    int choice = execute_bet_overview(&input, gamedata, input.choices);

    if (choice==RaceOverview) return RaceOverview;

    load_racesimdata(gamedata, racesimdata, turn, slot);
    load_racersimdata(gamedata, racesimdata, turn, slot);

    draw_choose_strategy(1, 4, gamedata, &input);
    std_get_int(1, 4, &input, gamedata, draw_bet_overview, std_status_msg);
    execute_race_overview(&input, gamedata, turn, slot);

    return RaceActual;

}

static char* strat_name(int strat)
{
    switch (strat) {
        case FRSTRAT: return "FR";
        case PCSTRAT: return "PC";
        case LSSTRAT: return "LS";
        case ECSTRAT: return "EC";
        default:      return "ERROR";
    }
}

static void draw_choose_strategy(int min, int max, GameData *gamedata, MenuInputs *input)
{
    int turn = gamedata->date.turn - 1;
    int slot = gamedata->racesimdata.slot;
    TrackMetaData *track = gamedata->sorted_metadata[turn][slot];
    RaceSimData *sim = &gamedata->racesimdata;

    clear_screen();
    std_header("Pre-Race Planning");

    printf("Race: %s  (%dm, ground %d, prestige %d)\n\n",
           track->name, track->length, track->ground, track->prestige);

    printf("TRAINEE:\n");
    printf("  %s\nSPD: %-4d STA: %-4d PWR: %-4d GUT: %-4d WIT: %d\n", sim->racer[RIVALS_PER_RACE].name, sim->racer[RIVALS_PER_RACE].racespeed, sim->racer[RIVALS_PER_RACE].racestamina,
           sim->racer[RIVALS_PER_RACE].racepower, sim->racer[RIVALS_PER_RACE].raceguts, sim->racer[RIVALS_PER_RACE].racewit);

    printf("\nRIVALS:\n");
    for (int c = 0; c < RIVALS_PER_RACE; c++)
    {
        printf("  %s\nSPD: %-4d STA:  %-4d PWR: %-4d GUT: %-4d WIT: %d  %s\n\n", sim->racer[c].name, sim->racer[c].racespeed, sim->racer[c].racestamina,
               sim->racer[c].racepower, sim->racer[c].raceguts, sim->racer[c].racewit, strat_name(sim->racer[c].strategy));
    }

    printf("\n%s\n", LINE70);
    printf("1. Front Runner\n");
    printf("2. Pace Chaser\n");
    printf("3. Late Surger\n");
    printf("4. End Closer\n");

    printf("\n%s\n", LINE70);

    std_prompt("Strategy", min, max);
}

static int execute_choose_strategy(MenuInputs *input, GameData *gamedata)
{
    int strat = 0;
    switch (input->choice) {
        case 1: strat = FRSTRAT; break;
        case 2: strat = PCSTRAT; break;
        case 3: strat = LSSTRAT; break;
        case 4: strat = ECSTRAT; break;
    }
    gamedata->racesimdata.racer[RACERS_PER_RACE].strategy = strat;
    return RaceActual;
}

static void draw_bet_overview(int min, int max_choices, GameData *gamedata, MenuInputs *input)
{
    int turn = gamedata->date.turn - 1;
    int slot = gamedata->racesimdata.slot;
    TrackMetaData *track = gamedata->sorted_metadata[turn][slot];
    Trainer *trainer = &gamedata->trainer;

    clear_screen();
    std_header(track->name);

    printf("Distance: %dm   Ground: %d   Prestige: %d\n", track->length, track->ground, track->prestige);
    printf("Fan requirement: %d   (You have: %d)\n\n", track->fan_requirement, gamedata->trainee.fans);

    printf("Cash: %d   Debt: %d\n", trainer->cash, trainer->debt);
    printf("%s\n", LINE70);

    printf("1. Go back\n");

    if (max_choices >= 3)   { printf("2. Bet 50\n"  ); }
    if (max_choices >= 4)   { printf("3. Bet 100\n" ); }
    if (max_choices >= 5)   { printf("4. Bet 250\n" ); }
    if (max_choices >= 6)   { printf("5. Bet 500\n" ); }
    if (max_choices >= 7)   { printf("6. Bet 1000\n"); }
    if (max_choices >= 8)   { printf("7. Bet 2500\n"); }

    if (max_choices == 2) {
        printf("\n[You're broke]\n");
    }

    printf("%d. No bet\n", max_choices);
    printf("%s\n", LINE70);
    std_prompt("Selection", 1, max_choices);
}

static int execute_bet_overview(MenuInputs *input, GameData *gamedata, int max_choices)
{
    Trainer *trainer = &gamedata->trainer;
    int bet = 0;

    if (input->choice == 1) return RaceOverview;   // Go back
    if(input->choice==2&&max_choices >= 3)   bet = -50  ;
    if(input->choice==3&&max_choices >= 4)   bet = -100 ;
    if(input->choice==4&&max_choices >= 5)   bet = -250 ;
    if(input->choice==5&&max_choices >= 6)   bet = -500 ;
    if(input->choice==6&&max_choices >= 7)   bet = -1000;
    if(input->choice==7&&max_choices >= 8)   bet = -2500;

    update_trainer_stat(trainer, NumCash, bet);
    gamedata->racesimdata.bet = bet;
    return RaceActual;
}


static void load_racesimdata(GameData *gamedata, RaceSimData *racesimdata, int turn, int slot)
{
    TrackMetaData *meta = gamedata->sorted_metadata[turn][slot];
    TrackMapData *map = &gamedata->trackmapdata[gamedata->sorted_metadata[turn][slot]->id-1];
    TrackSimData *sim = &racesimdata->tracksimdata;

    //1. load id
    sim->id = map->id;

    map_to_sim(map->elevation,  sim->elevation,  meta->length); //2. load elevation
    map_to_sim(map->curve,      sim->curve,      meta->length); //3. load curve
}

static void map_to_sim (int input[MAX_TRACK_CHANGES][2], float output[MAX_TRACK_LENGTH], int track_length)
{
    int x, y;
    int current_meter = 0;

    for(x = 0; x < MAX_TRACK_CHANGES; x++)
    {
        float total_change = (float)input[x][0];
        float duration = (float)input[x][1];


        if (duration <= 0) break;
        float change_increment = total_change/duration;

        for(y = current_meter; y < current_meter+duration; y++)
        {
            if(y>=track_length) break;
            output[y]=change_increment;

        }
        current_meter +=duration;
        if(current_meter>=track_length) break;
    }
}

static void load_racersimdata(GameData *gamedata, RaceSimData *racesimdata, int turn, int slot)
{
    memset(racesimdata->racer, 0, sizeof(racesimdata->racer));

    // 1. update rival data based on trainer data and place into racersimdata struct
    float year = (float)gamedata->date.year;
    float year_mult = 1.0f+year/10;
    TrackMetaData *meta = gamedata->sorted_metadata[turn][slot];
    int ground = meta->ground;

    int prestige = gamedata->sorted_metadata[turn][slot]->prestige;
    int strat [RIVALS_PER_RACE];

    // find a unchosen rival
    int line[MAX_RIVALS];

    for (int i = 0; i < MAX_RIVALS; i++) line[i] = i; //populate line 1-50;
    for (int i = MAX_RIVALS - 1; i > 0; i--) // shuffle line
    {
    int j = rand() % (i + 1); // Generates from 0 to (50-increment)
    int temp = line[i];
    line[i] = line[j];
    line[j] = temp;
    }
    float prestige_mult;
    float speed_ground_mult, stamina_ground_mult, power_ground_mult, guts_ground_mult, wit_ground_mult;
    assign_prestige_mults(prestige, &prestige_mult);
    assign_stat_ground_mults(ground, &speed_ground_mult, &stamina_ground_mult, &power_ground_mult, &guts_ground_mult, &wit_ground_mult);

    for(int c = 0; c < RIVALS_PER_RACE; c++)
    {
        int n = line[c];
        float speed, power, stamina, guts, wit;
        float speed_mult, stamina_mult, power_mult, guts_mult, wit_mult;


        float luck = ((float)(rand() % 60) + 70)/100; // Generates from 0.7 to 1.3
        strat[c] = roll_affinity(gamedata, n);
        assign_base_stats(strat[c], &speed, &stamina, &power, &guts, &wit);
        assign_stat_mults(gamedata, &speed_mult, &stamina_mult, &power_mult, &guts_mult, &wit_mult, n);


        gamedata->rival[n].mood = (rand() % 7) + 1; // Generates from 1 to 7
        update_racer_stat(&gamedata->rival[n], NumSpeed, -10000); // Set to zero
        update_racer_stat(&gamedata->rival[n], NumSpeed, (speed * speed_ground_mult * speed_mult * prestige_mult * luck * year_mult));

        update_racer_stat(&gamedata->rival[n], NumStamina, -10000); // Set to zero
        update_racer_stat(&gamedata->rival[n], NumStamina, (stamina * stamina_ground_mult * stamina_mult * prestige_mult * luck * year_mult));

        update_racer_stat(&gamedata->rival[n], NumPower, -10000); // Set to zero
        update_racer_stat(&gamedata->rival[n], NumPower, (power * power_ground_mult * power_mult * prestige_mult * luck * year_mult));

        update_racer_stat(&gamedata->rival[n], NumGuts, -10000); // Set to zero
        update_racer_stat(&gamedata->rival[n], NumGuts, (guts * guts_ground_mult * guts_mult * prestige_mult * luck * year_mult));

        update_racer_stat(&gamedata->rival[n], NumWit, -10000); // Set to zero
        update_racer_stat(&gamedata->rival[n], NumWit, (wit * wit_ground_mult * wit_mult * prestige_mult * luck * year_mult));

        load_race_racerdata(&gamedata->rival[n], meta, &racesimdata->racer[c], strat[c]);
    }

    // 2. place trainee into racersimdata struct

    load_race_racerdata(&gamedata->trainee, meta, &racesimdata->racer[RACERS_PER_RACE-1], 0);

    // 3. Get popularity
    int score = 0;
    for (int c = 0; c < RIVALS_PER_RACE; c++)
    {
        score = 0;
        int n = line[c];
        score += gamedata->rival[n].speed   * 2;
        score += gamedata->rival[n].wit     * 2;
        score += gamedata->rival[n].stamina * meta->stamina_check;
        score += gamedata->rival[n].power   * meta->power_check;
        score += gamedata->rival[n].guts    * meta->guts_check;
        gamedata->rival[n].popularity = score;
    }
        score = 0;
        score += gamedata->trainee.speed   * 2;
        score += gamedata->trainee.wit     * 2;
        score += gamedata->trainee.stamina * meta->stamina_check;
        score += gamedata->trainee.power   * meta->power_check;
        score += gamedata->trainee.guts    * meta->guts_check;
        gamedata->trainee.popularity = score;
}


static int roll_affinity(GameData *gamedata, int n)
{
    int frontrunner         = gamedata->rival[n].frontrunner_affinity   ;
    int pacechaser          = gamedata->rival[n].pacechaser_affinity    ;
    int latesurger          = gamedata->rival[n].latesurger_affinity    ;
    int endcloser           = gamedata->rival[n].endcloser_affinity     ;

    int frontrunner_roll    = (rand() % (frontrunner * frontrunner)) + 1;
    int pacechaser_roll     = (rand() % (pacechaser  * pacechaser )) + 1;
    int latesurger_roll     = (rand() % (latesurger  * latesurger )) + 1;
    int endcloser_roll      = (rand() % (endcloser   * endcloser  )) + 1;

    int total = frontrunner_roll + pacechaser_roll + latesurger_roll + endcloser_roll;

    int final_roll = (rand() % total) + 1;

    if      (final_roll <= frontrunner_roll)                                          return FRSTRAT;
    else if (final_roll <= frontrunner_roll + pacechaser_roll)                        return PCSTRAT;
    else if (final_roll <= frontrunner_roll + pacechaser_roll + latesurger_roll)      return LSSTRAT;
    else                                                                              return ECSTRAT;
}

static void assign_base_stats(int strat, float *speed, float *stamina, float *power, float *guts, float *wit)
{
    switch (strat)
    {
        case FRSTRAT:
            *speed   = BASE_FR_SPEED;
            *stamina = BASE_FR_STAMINA;
            *power   = BASE_FR_POWER;
            *guts    = BASE_FR_GUTS;
            *wit     = BASE_FR_WIT;
            break;

        case PCSTRAT:
            *speed   = BASE_PC_SPEED;
            *stamina = BASE_PC_STAMINA;
            *power   = BASE_PC_POWER;
            *guts    = BASE_PC_GUTS;
            *wit     = BASE_PC_WIT;
            break;

        case LSSTRAT:
            *speed   = BASE_LS_SPEED;
            *stamina = BASE_LS_STAMINA;
            *power   = BASE_LS_POWER;
            *guts    = BASE_LS_GUTS;
            *wit     = BASE_LS_WIT;
            break;

        case ECSTRAT:
            *speed   = BASE_EC_SPEED;
            *stamina = BASE_EC_STAMINA;
            *power   = BASE_EC_POWER;
            *guts    = BASE_EC_GUTS;
            *wit     = BASE_EC_WIT;
            break;

        default: printf("ERROR in RACEHUB ASSIGN_BASE_STATS");
    }
}

void assign_stat_ground_mults(int ground, float *speed_ground_mult, float *stamina_ground_mult, float *power_ground_mult, float *guts_ground_mult, float *wit_ground_mult)
{
    switch (ground)
    {
        case 0:
            *speed_ground_mult   = TURF_SPEED_MULT;
            *stamina_ground_mult = TURF_STAMINA_MULT;
            *power_ground_mult   = TURF_POWER_MULT;
            *guts_ground_mult    = TURF_GUTS_MULT;
            *wit_ground_mult     = TURF_WIT_MULT;
            break;

        case 1:
            *speed_ground_mult   = DIRT_SPEED_MULT;
            *stamina_ground_mult = DIRT_STAMINA_MULT;
            *power_ground_mult   = DIRT_POWER_MULT;
            *guts_ground_mult    = DIRT_GUTS_MULT;
            *wit_ground_mult     = DIRT_WIT_MULT;
            break;

        default:
            printf("ERROR in RACEHUB assign_stat_ground_mult\n");
            break;
    }
}

static void assign_stat_mults(GameData *gamedata, float *speed_mult, float *stamina_mult, float *power_mult, float *guts_mult, float *wit_mult, int n)
{
            *speed_mult   = gamedata->rival[n].speed_multiplier;
            *stamina_mult = gamedata->rival[n].stamina_multiplier;
            *power_mult   = gamedata->rival[n].power_multiplier;
            *guts_mult    = gamedata->rival[n].guts_multiplier;
            *wit_mult     = gamedata->rival[n].wit_multiplier;
}

static void assign_prestige_mults(int prestige, float *prestige_mult)
{
    if      (prestige == G1RACE)   *prestige_mult = G1MULT;      // 1.00
    else if (prestige == G2RACE)   *prestige_mult = G2MULT;      // 0.60
    else if (prestige == G3RACE)   *prestige_mult = G3MULT;      // 0.40
    else if (prestige == OPENRACE) *prestige_mult = OPENMULT;    // 0.20
    else if (prestige == MAIDEN)    *prestige_mult = MAIDMULT;   // 0.10
    else {
    }
}

static void load_race_racerdata(Racer *racer, TrackMetaData *meta, RaceRacerData *racerdata, int strat)
{
    // 1. Copy name
    strncpy(racerdata->name, racer->name, NAMESIZE - 1);
    racerdata->name[NAMESIZE - 1] = '\0';
    racerdata->strategy = strat; // 0 means player to be set later, 1234 are strats.

    // 2. Copy racerstats to racestat versions

    racerdata->racewit   = racer->wit;

    // Display only
    racerdata->racespeed = racer->speed;
    racerdata->racestamina = racer->stamina;
    racerdata->racepower = racer->power;
    racerdata->raceguts   = racer->guts;

    // 3. track length and segment
    racerdata->meters_left = meta->length;
    racerdata->track_segment = 1;


    // 4. Velocity

    racerdata->efficient_velocity   = BASE_VELOCITY * racer->speed * EFFICIENT_VELOCITY_SCALE;
    racerdata->target_velocity      = racerdata->efficient_velocity;

    // 6. Stamina
    racerdata->max_stamina      = racer->stamina * STAMINA_SCALE;
    racerdata->current_stamina  = racerdata->max_stamina;

    // 7. Acceleration
    racerdata->max_acc_change   = racer->power * ACCEL_SCALE;
    racerdata->max_angle_change = racer->power * ANGLE_SCALE;

    // 8. Boosts
     //a. early boosts, boosts in the early part of the race
    racerdata->early_efficiency_boost   = racer->guts * EARLY_EFFICIENCY;
    racerdata->early_max_acc_boost      = racer->guts * EARLY_ACCEL;
    racerdata->early_max_angle_boost    = racer->guts * EARLY_ANGLE;

     //b. spurt boosts, boosts in the final leg of the race
    racerdata->spurt_penalty_reduction      = racer->guts * SPURT_EFFICIENCY;
    racerdata->spurt_velocity_boost         = racer->guts * SPURT_VELOCITY;
    racerdata->spurt_target_velocity_boost  = racer->guts * SPURT_TARGET_VELOCITY;
    racerdata->spurt_max_acc_boost          = racer->guts * SPURT_MAX_ACCEL;

     //c. challenge boosts, boosts to maintain or improve position
    racerdata->challenge_velocity_boost = racer->guts * CHALLENGE_VELOCITY;
    racerdata->challenge_acc_boost      = racer->guts * CHALLENGE_ACCEL;
}

static int race_aftermath(GameData *gamedata)
{
    // load race
    int turn = gamedata->date.turn - 1;
    int slot = gamedata->racesimdata.slot;
    TrackMetaData *meta = gamedata->sorted_metadata[turn][slot];

    // load inputs
    float rank = (float)gamedata->racesimdata.racer[RACERS_PER_RACE - 1].final_rank;
    float prestige = (float)meta->prestige;
    float mood = (float)gamedata->trainee.mood;
    float bet = (float)gamedata->racesimdata.bet;

    // calculate winnings
    float base_reward = (150.0f / rank) * (prestige / 5.0f);
    float stat_reward = base_reward * (mood / 4.0f);
    float fan_reward  = ((float)meta->fan_reward / rank) * (prestige / 5.0f);

    // bet payout
    float bet_reward = 0.0f;
    if (rank <= 5 && bet > 0) {
        bet_reward = bet * ((base_reward / 50.0f) - 0.1f);
    }

    // stat rewards
    update_racer_stat(&gamedata->trainee, NumSpeed, stat_reward);
    update_racer_stat(&gamedata->trainee, NumStamina, stat_reward);
    update_racer_stat(&gamedata->trainee, NumPower, stat_reward);
    update_racer_stat(&gamedata->trainee, NumGuts, stat_reward);
    update_racer_stat(&gamedata->trainee, NumWit, stat_reward);

    // prize, bets, and fan rewards
    update_racer_stat(&gamedata->trainee, NumFans, fan_reward);
    update_trainer_stat(&gamedata->trainer, NumCash, (int)bet_reward);
    if (rank <= 5) {    update_trainer_stat(&gamedata->trainer, NumCash, (int)stat_reward);     }

    // 5. Remove Practice Poor if Won
    int recover = 0;
    if (rank == 1 && gamedata->trainee.has_practice_poor)
    {
        gamedata->trainee.has_practice_poor = 0;
        recover = 1;
    }

    // 6. Print Results
    clear_screen();

    char header[64];
    snprintf(header, sizeof(header), "%s Rewards", meta->name);
    std_header(header);

    printf("Race Grade      : %.0f\n", prestige);
    printf("Rank            : %.0f\n\n", rank);

    printf("Fans Gained     :  +%.0f\n", fan_reward);
    printf("All Stats       :  +%.0f\n", stat_reward);
    printf("Prize           :  +%.0f Cash\n", stat_reward);

    if (bet_reward > 0)     {   printf("Bet Payout      :   +%.0f Cash\n", bet_reward);        }
    else if (bet > 0)       {   printf("Bet Payout      :   LOST BET (Placed %.0f)\n", rank);  }


    if (recover)    {   printf("\n[Recovered from PRACTICE POOR]\n");   }

    printf("\n%s\n", LINE70);
    std_prompt("to continue", 0, 0);
    getflush();

    // wipe
    memset(&gamedata->racesimdata, 0, sizeof(RaceSimData));

    return RaceTurnDone;
}
