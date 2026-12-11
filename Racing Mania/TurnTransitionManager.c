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
debt_events(gamedata);

getchar();
//run_events(GameData *gamedata) //TODO: make event structs

//check if goal met

int roll = (rand()%6+1);
if (roll==1) printf("Tip: Credit where credit is due, take credit!");
if (roll==2) printf("Tip: Racing is a better than training if you win!!!");
if (roll==3) printf("Tip: Rest when below 50 energy if you're a coward!");
if (roll==4) printf("Tip: The best stats are speed, stamina, and guts");
if (roll==5) printf("Tip: Racer is late? Make them read with wit training!");
if (roll==6) printf("Tip: Fortune favors the bold");

return;
}

