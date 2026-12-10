#include "GameHeaders.h"
#include "SaveManager.h"
#include "Scoring.h"
#include <stdio.h>

static int simple_back_menu(const char *title) {
    MenuInputs inputs;
    reset_inputs(&inputs);

    while (1) {
        clear_screen();
        std_header(title);
        printf("  +----------------------------------------------------------------------------------+\n");
        printf("  |  [1] Back to Main Menu                                                             |\n");
        printf("  +----------------------------------------------------------------------------------+\n\n");

        int choice = std_get_int("Menu Selection", 1, 1, &inputs);
        if (inputs.status == IntEOF || choice == 1) {
            return SceneStartMenu;
        }
    }
}

int main_leaderboard_menu(GameData *gamedata) {
    if (!gamedata) {
        return simple_back_menu("HIGH SCORES");
    }

    MenuInputs inputs;
    reset_inputs(&inputs);
    int total_score = calculate_score(gamedata, 0);

    while (1) {
        clear_screen();
        std_header("HIGH SCORES & CAREER SCORE");
        std_overview(gamedata);

        printf("  +----------------------------------------------------------------------------------+\n");
        printf("  | Current Career Score : %-10d                                          |\n", total_score);
        printf("  | Trainee              : %-20s  Fans : %-10d       |\n",
               (gamedata->trainee.name[0] != '\0') ? gamedata->trainee.name : "[NONE]",
               gamedata->trainee.fans);
        printf("  | Trainer Cash / Debt  : $%-8d / $%-8d                      |\n",
               gamedata->trainer.cash, gamedata->trainer.debt);
        printf("  +----------------------------------------------------------------------------------+\n");
        printf("  [1] Back to Main Menu\n\n");

        int choice = std_get_int("Menu Selection", 1, 1, &inputs);
        if (inputs.status == IntEOF || choice == 1) {
            return SceneStartMenu;
        }
    }
}
