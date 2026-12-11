#include "GameHeaders.h"

static void display_about ();

int main_about_us_menu(GameData *gamedata)
{
    clear_screen();
    display_about();
    getflush();
    return SceneStartMenu;
}

static void display_about ()
{
    std_header("About Us");

    printf("We are the CMSC-11 TheBestGoats for that TurnBasedGame\n\n");

    printf("Members:\n\n");
    printf("1. John Roel        -   with the best vibes of all\n");
    printf("2. Christian Ray    -   the GOAT\n");
    printf("3. Christian Aniano -   jack of all trades, master of all\n");

    printf("Have fun with the game!\n\n");

    printf("GITHUB LINK: https://github.com/random-namereally/RacingManiaFiles\n");

    printf("\n%s\n", LINE70);

    std_prompt("", 0, 0);
}
