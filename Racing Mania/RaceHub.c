#include "GameHeaders.h"

typedef enum
{
    RaceSelect,
    RaceOverview,
    RaceConfigure,
    RaceRender,
    RaceSimulate,
    RaceAftermath,
    RaceTurnDone,
    RaceGoBack
} RaceHubState;

static void draw_race_select(int turn, int viewable, GameData *gamedata, MenuInputs *input);
static int execute_race_select(MenuInputs *input, GameData *gamedata, int viewable, int turn, int *slot);
static int race_select(GameData *gamedata, int turn, int *slot);
static void draw_race_overview(int turn, int slot, GameData *gamedata, MenuInputs *input);
static int execute_race_overview(MenuInputs *input, GameData *gamedata,int turn,int slot);
static int race_overview(GameData *gamedata, int turn, int slot);
static int race_configure(GameData *gamedata, int turn, int slot);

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

            case RaceConfigure: current_scene = race_configure(gamedata, turn, slot);                               break;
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

    int viewable = 0;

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

    draw_race_select(turn, viewable, gamedata, &input);
    std_get_int(1, viewable + 1, &input, gamedata, draw_race_select, std_status_msg);
    return execute_race_select(&input, gamedata, viewable, turn, slot);

}

static void draw_race_select(int turn, int viewable, GameData *gamedata, MenuInputs *input)
{
    int GoBack = viewable + 1;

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

static int race_configure(GameData *gamedata, int turn, int slot)
{
    MenuInputs input;
    reset_inputs(&input);

    //update_rivals
    //load_racesimdata
    //load_racersimdata

    draw_race_overview(turn, slot, gamedata, &input);
    std_get_int(1, 2, &input, gamedata, draw_race_overview, std_status_msg);
    return execute_race_overview(&input, gamedata, turn, slot);
}

