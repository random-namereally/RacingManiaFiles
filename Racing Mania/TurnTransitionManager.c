#include "GameHeaders.h"
#include "events.h"

void TurnTransition(GameData *gamedata)
{
increment_turn(&gamedata->date);

//checks if it is winter and makes a roll for winter events if it is
winter_events(gamedata);

//checks if it is spring and makes a roll for winter events if it is
spring_events(gamedata);

//checks if it is summer and makes a roll for winter events if it is
summer_events(gamedata);

//cheks if it is fall and makes a roll for fall events if it is
fall_events(gamedata);

//checks if you have debt abd if yes, makes you either pay interest or increases debt further depending on trainer cash
debt_events(GameData *gamedata);

getchar();
//run_events(GameData *gamedata) //TODO: make event structs

//check if goal met

return;
}

