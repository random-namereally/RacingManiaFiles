#include "GameHeaders.h"

int main_race_hub(GameData *gamedata)
{

}


/*
typedef enum
{

}

static void draw_race_select(int turn, int viewable, GameData *Gamedata, MenuInputs *input);


int main_race_hub(GameData *gamedata)
{
    //Initialize variables used for the menu
    int viewable = 0, turn = gamedata->date.turn, state = -1;
    for(int races; races < RACES_PER_TURN; races++)
    {
        TrackMetaData *track = gamedata->sorted_metadata[turn][races];
        if (track->id == 0) continue;
        viewable++;
    }

    //Initializes variables used for input validation
    MenuInputs input;
    reset_inputs(&input);

    // 1st Menu
    while (state!=1 && state!=0)
    {
        draw_race_select(turn, viewable, gamedata, input);
        std_get_int(1, viewable, &input, gamedata, display_race_select, std_status_msg);
        state = execute_race_select(&input, gamedata, viewable);
        turn++;
    }
    return state;
}

static void draw_race_select(int turn, int viewable, GameData *Gamedata, MenuInputs *input)
{

    std("Race Select");


    for(int races; races < RACES_PER_TURN; i++)
    {
        TrackMetaData *track = gamedata->sorted_metadata[turn][races];
        if (track->id == 0) continue;
        printf("%s", track->name);
    }

    printf("%d. Go back", viewable+1);
    printf("%d. Check Future Races", viewable+2);
    printf("%d. Check Past Races", viewable+3);

    std_prompt("Selection", 1, viewable+3);
}
static void execute_race_select()
{
    int state = -1;
    switch (input->choice)
    {
        case 1:  state = main_race_overview(); return state;

        case viewable+1: return 3;

        default: printf("\n\n[Error: No code to execute. Check execute() or min and max?]"); return SceneError;
    }
}
static void main_race_overview()
{
    draw_race_overview();
    std_get_int();
}
*/
