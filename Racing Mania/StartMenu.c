#include "GameHeaders.h"

typedef enum
{
    TEMP,
    StartCareer,
    Manual,
    About,
    ExitGame,
    Error,
} CHOICES;

static int execute (int choice, GameData *gamedata);
static void display(int min, int max, GameData *gamedata, MenuInputs *input);

int main_start_menu(GameData *gamedata)
{
    int min = 1, max = 4;
    MenuInputs input;
    reset_inputs(&input);

    clear_screen();
    display(min, max, gamedata, &input);

    int status = std_get_int(min, max, &input, gamedata, display, std_status_msg);
    if (status == IntEOF) return SceneError;

    return execute(input.choice, gamedata);
}

static void display(int min, int max, GameData *gamedata, MenuInputs *input)
{
    std_header("RACING MANIA");



    printf("1. Start New Career\n");
    printf("2. How to Play\n");
    printf("3. About Page\n");
    printf("4. Quit Game                                   %s\n", GAME_VERSION);

    printf("\n%s\n", LINE70);

    std_prompt("selection", min, max);
}

static int execute (int choice, GameData *gamedata)
{
    switch (choice)
    {
        case StartCareer:                                                                       return SceneStartCareer;
        case Manual:                                                                            return SceneManual;
        case About:                                                                             return SceneAbout;
        case ExitGame:                                                                          return SceneExitGame;
        default: printf("\n\n[Error: No code to execute. Check execute() or min and max?]");    return SceneError;
    }
}
