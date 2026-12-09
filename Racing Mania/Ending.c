#include "GameHeaders.h"

// Shown when the last turn is over (main() sends us here once date.turn > GAMELENGTH).
// Resets the game afterwards, otherwise the turn counter would send us straight back here.
int ending_screen(GameData *gamedata)
{
    clear_screen();
    printf("=== Career Complete ===\n\n");
    printf("Trainee: %s\n", gamedata->trainee.name);
    printf("Trainer: %s\n", gamedata->trainer.name);
    printf("Fans:    %d\n", gamedata->trainee.fans);
    printf("Cash:    %d\n", gamedata->trainer.cash);
    printf("Speed %d | Stamina %d | Power %d | Guts %d | Wit %d\n",
           gamedata->trainee.speed, gamedata->trainee.stamina, gamedata->trainee.power,
           gamedata->trainee.guts, gamedata->trainee.wit);
    printf("\nPress Enter to return to the main menu...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    initialize_game(gamedata); // fresh state for the next career
    return SceneStartMenu;
}
