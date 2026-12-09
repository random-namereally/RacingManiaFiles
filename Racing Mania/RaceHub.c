#include "GameHeaders.h"

#define VELOCITY_SCALE         0.025f

#define STAMINA_SCALE          0.20f

#define ACCEL_SCALE            0.0005f

#define ANGLE_SCALE            0.0005f

#define EARLY_EFFICIENCY       0.10f
#define EARLY_POSITIONING      0.05f

#define SPURT_EFFIENCY         0.002f
#define SPURT_VELOCITY         0.0005f
#define SPURT_MAX_VELOCITY     0.0006f
#define SPURT_MAX_ACCEL        0.001f

#define CHALLENGE_VELOCITY     0.0003f
#define CHALLENGE_ACCEL        0.0008f

#define BASE_SPEED             20.0f
#define BASE_STAMINA_COST      0.0f

typedef enum
{
    RaceSelect,
    RaceOverview,
    RaceConfigure,
    RaceRender,
    RaceSimulate,
    RaceAftermath,
    RaceActual,
    RaceTurnDone,
    RaceGoBack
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
static int race_simulate(RaceSimData *sim, TrackMetaData *meta);
static void race_render(GameData *gamedata, TrackMetaData *meta);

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
            /*case RaceRender:    current_scene = race_render(gamedata);                                  break;
            case RaceSimulate:  current_scene = race_simulate(gamedata);                                break;

            case RaceAftermath: current_scene = race_aftermath(gamedata);                               break;*/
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


    while (has_passed < total_racers && ticks < 6969)
    {
        has_passed += race_simulate(sim, meta);
        race_render(gamedata, meta);
        ticks++;
    }

    clear_screen();
    std_header("Race Finished!");

    for (int rank = 1; rank <= RACERS_PER_RACE; rank++)
    {
        for (int i = 0; i < RACERS_PER_RACE; i++)
        {
            if (sim->racer[i].final_rank == rank)
            {
                printf("%d. %s\n", rank, sim->racer[i].name);
                break;
            }
        }
    }

    return RaceAftermath;

    std_prompt("to continue", 0, 0);

}

static int race_simulate(RaceSimData *sim, TrackMetaData *meta)
{
    // 1. check if race is over
    int finished = 0;
    for (int i = 0; i < RACERS_PER_RACE; i++) {
        if (sim->racer[i].final_rank > 0) finished++;
    }
    if (finished >= RACERS_PER_RACE) return 0;

    // 2. find a racer
    int pick = rand() % RACERS_PER_RACE;
    while (sim->racer[pick].final_rank > 0) {
        pick = (pick + 1) % RACERS_PER_RACE;
    }

    // 3. load racer to use
    RaceRacerData *racer = &sim->racer[pick];

    // 4. load relevant values
    float current_velocity = racer->current_velocity;
    float current_stamina  = racer->current_stamina;
    float current_acceleration = racer->current_acceleration;
    float max_velocity     = racer->max_velocity;
    float max_acc_change   = racer->max_acc_change;

    // 4. Find out which phase you are in and apply position mult
    float progress = racer->meters_ran / (float)meta->length;
    float position_mult = 1.00f;
    int track_position = 2;

    if (progress <= 0.15f) track_position = 1;
    if (progress >= 0.65f) track_position = 3;

    switch (racer->strategy)
    {
    case FRSTRAT:
        if (track_position == 1) position_mult = 1.20f;
        if (track_position == 2) position_mult = 1.00f;
        if (track_position == 3) position_mult = 0.90f;
        break;

    case PCSTRAT:
        if (track_position == 1) position_mult = 1.05f;
        if (track_position == 2) position_mult = 1.05f;
        if (track_position == 3) position_mult = 0.90f;
        break;

    case LSSTRAT:
        if (track_position == 1) position_mult = 0.85f;
        if (track_position == 2) position_mult = 0.95f;
        if (track_position == 3) position_mult = 1.15f;
        break;

    case ECSTRAT:
        if (track_position == 1) position_mult = 0.65f;
        if (track_position == 2) position_mult = 0.95f;
        if (track_position == 3) position_mult = 1.25f;
        break;

    default:
        position_mult = 1.00f;
        break;
    }

    // apply position bonuses
    float target_velocity = max_velocity * position_mult;
    float stamina_cost = 1.0f;

    if (track_position == 1) // Early
    {
        target_velocity += racer->early_power_boost;
        stamina_cost    -= racer->early_stamina_cost;
    }

    if (track_position == 3)  // Spurt
    {
        target_velocity += racer->spurt_max_velocity_boost;
        max_acc_change  += racer->spurt_max_acc_boost;
        if (current_stamina < 10.0f)
        {
            target_velocity += racer->spurt_penalty_reduction;
        }
    }

    // apply challenge boost
    for (int j = 0; j < RACERS_PER_RACE; j++)
    {
        if (j == pick) continue;

        float gap = racer->meters_ran - sim->racer[j].meters_ran;

        if (gap > -10.0f && gap < 10.0f)
        {
            target_velocity += racer->challenge_velocity_boost;
            max_acc_change  += racer->challenge_acc_boost;
            break;
        }
    }

    if (current_stamina <= 0) {target_velocity *= 0.5f;}

    if (current_velocity < target_velocity)
    {current_acceleration += max_acc_change; current_velocity += current_acceleration;}

    if (current_velocity > target_velocity)
    {current_acceleration -= max_acc_change; current_velocity += current_acceleration;}

    racer->meters_ran  += current_velocity * 0.1f;
    racer->meters_left  = meta->length - racer->meters_ran;

    current_stamina -= stamina_cost;
    if (current_stamina < 0) current_stamina = 0;

    racer->current_velocity = current_velocity;
    racer->current_stamina  = current_stamina;
    racer->current_acceleration  = current_acceleration;




    // check if won
    if (racer->meters_ran >= meta->length) {racer->final_rank = finished + 1;   return 1; }

    return 0;
}

static void race_render(GameData *gamedata, TrackMetaData *meta)
{
    RaceSimData *sim = &gamedata->racesimdata;
    clear_screen();

    // 1. Sort distance
    int order[RACERS_PER_RACE];
    for (int i = 0; i < RACERS_PER_RACE; i++)
    {
        order[i] = i;
    }


    order[RACERS_PER_RACE];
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

    printf("\n\n");

    // 2. Print
    for (int rank = 0; rank < RACERS_PER_RACE; rank++)
    {
        RaceRacerData *r = &sim->racer[order[rank]];

        printf("%d.  %s\t\t", rank + 1, r->name);

        if (r->meters_ran >= meta->length)
        {
            printf("DONE\n\n");
        } else {
            printf("%.0fm\n\n", r->meters_ran);
        }
    }

        int trainee_rank = sim->racer[RACERS_PER_RACE - 1].final_rank;
    int fans = 0;

    if (trainee_rank == 1)
    {
        fans = meta->fan_reward;
        printf("\nYOU WON! +%d fans\n", fans);
    }

    else if (trainee_rank <= 5)
    {
        fans = meta->fan_reward / 2;
        printf("\nPlaced %d. +%d fans\n", trainee_rank, fans);
    }

    else
    {
        printf("\nPlaced %d. No fans.\n", trainee_rank);
    }

   if (gamedata->trainee, NumFans, fans) {printf("let's get stronger\n\n");}

    std_header(meta->name);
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

    std_prompt("Selection", 1, viewable + 1);
}

static int execute_race_select(MenuInputs *input, GameData *gamedata, int viewable, int turn, int *slot)
{
    int GoBack = viewable + 1;

    if (input->choice <= viewable)      {*slot = input->choice - 1;return RaceOverview;}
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
    printf("Length: %dm   Ground: %d   Prestige: %d\n",     track->length, track->ground, track->prestige);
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

    draw_choose_strategy(0, 0, gamedata, &input);
    std_get_int(1, 2, &input, gamedata, draw_bet_overview, std_status_msg);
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
    printf("  %s\nSPD:    %d STA:    %d PWR:    %d GUT:    %d WIT:    %d\n", sim->racer[RACERS_PER_RACE].name, (int)(sim->racer[RACERS_PER_RACE].max_velocity / VELOCITY_SCALE), (int)(sim->racer[RACERS_PER_RACE].max_stamina / STAMINA_SCALE),
           sim->racer[RACERS_PER_RACE].racepower, sim->racer[RACERS_PER_RACE].raceguts, sim->racer[RACERS_PER_RACE].racewit);

    printf("\nRIVALS:\n");
    for (int c = 0; c < RIVALS_PER_RACE; c++)
    {
        printf("  %s\nSPD:    %d STA:    %d PWR:    %d GUT:    %d WIT:    %d  %s\n", sim->racer[c].name, (int)(sim->racer[c].max_velocity / VELOCITY_SCALE), (int)(sim->racer[c].max_stamina / STAMINA_SCALE),
               sim->racer[c].racepower, sim->racer[c].raceguts, sim->racer[c].racewit, strat_name(sim->racer[c].strategy));
    }

    printf("\n--------------------------------------------------\n");
    printf("1. Front Runner\n");
    printf("2. Pace Chaser\n");
    printf("3. Late Surger\n");
    printf("4. End Closer\n");

    std_prompt("Strategy", 1, 4);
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
    printf("--------------------------------------------------\n");

    printf("1. Go back\n");

    if (max_choices >= 3)   { printf("2. Bet 50\n"  ); }
    if (max_choices >= 4)   { printf("3. Bet 100\n" ); }
    if (max_choices >= 5)   { printf("4. Bet 250\n" ); }
    if (max_choices >= 6)   { printf("5. Bet 500\n" ); }
    if (max_choices >= 7)   { printf("6. Bet 1000\n"); }
    if (max_choices >= 8)   { printf("7. Bet 2500\n"); }

    if (max_choices == 2) {
        printf("\n[You're broke. No bet available — race for free.]\n");
    }

    printf("%d. No bet\n", max_choices);
    printf("--------------------------------------------------\n");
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
    map_to_sim(map->left_width, sim->left_width, meta->length); //4. load left
    map_to_sim(map->right_width,sim->right_width,meta->length); //5. load right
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
    else if (prestige == G2RACE)   *prestige_mult = G2MULT;      // 0.80
    else if (prestige == G3RACE)   *prestige_mult = G3MULT;      // 0.60
    else if (prestige == OPENRACE) *prestige_mult = OPENMULT;    // 0.40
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

    racerdata->racepower = racer->power;
    racerdata->raceguts  = racer->guts;
    racerdata->racewit   = racer->wit;

    // 3. track length
    racerdata->meters_left = meta->length;


    // 4. Velocity
    racerdata->max_velocity     = racer->speed * VELOCITY_SCALE;
    racerdata->current_velocity = 0;

    // 6. Stamina
    racerdata->max_stamina      = racer->stamina * STAMINA_SCALE;
    racerdata->current_stamina  = racerdata->max_stamina;

    // 7. Acceleration
    racerdata->max_acc_change   = racer->power * ACCEL_SCALE;
    racerdata->max_angle_change = racer->power * ANGLE_SCALE;

    // 8. Boosts
     //a. early boosts, boosts in the early part of the race
    racerdata->early_stamina_cost = racer->guts * EARLY_EFFICIENCY;
    racerdata->early_power_boost  = racer->guts * EARLY_POSITIONING;

     //b. spurt boosts, boosts in the final leg of the race
    racerdata->spurt_penalty_reduction  = racer->guts * SPURT_EFFIENCY;
    racerdata->spurt_velocity_boost     = racer->guts * SPURT_VELOCITY;
    racerdata->spurt_max_velocity_boost = racer->guts * SPURT_MAX_VELOCITY;
    racerdata->spurt_max_acc_boost      = racer->guts * SPURT_MAX_ACCEL;

     //c. challenge boosts, boosts to maintain or improve position
    racerdata->challenge_velocity_boost = racer->guts * CHALLENGE_VELOCITY;
    racerdata->challenge_acc_boost      = racer->guts * CHALLENGE_ACCEL;
}
