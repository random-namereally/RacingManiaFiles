#include "GameHeaders.h"

static void display_manual ();

int main_manual_menu(GameData *gamedata)
{
    clear_screen();
    display_manual ();
    getflush();
    return SceneStartMenu;
}

static void display_manual ()
{
    std_header("HOW TO PLAY");

    printf("This is a game with an sandbox mindset but here are the main things of note!\n");
    printf("Your goal in this game is obtain the highest stats possible\n");

    printf("You get to this goal through 4 main things!\n");
    printf("1. Training\n2. Racing\n3. Profiting\n4. Resting\n");

    printf("\nAll three of these are required for your trainee's growth so\n");
    printf("make sure to experiment and blance your trainee to glory!\n");

    printf("Tip: You gotta spend moeny to money~");

    printf("\n%s\n", LINE70);
    std_prompt("", 0, 0);
}
