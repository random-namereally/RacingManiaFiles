#include "GameHeaders.h"

// Load Career menu (from the Start Menu) and Save Game menu (from the Action Hub).
// Menu numbers: 1..SAVE_SLOT_COUNT = manual slots, SAVE_SLOT_COUNT + 1 = autosave (load menu only), 0 = back.

static void wait_for_enter(void)
{
    printf("\nPress Enter to continue...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Keeps asking until the player types a number in range. EOF counts as "min" (= back).
static int read_choice(int min, int max)
{
    int choice = min;
    while (1)
    {
        printf("> ");
        int status = input_integer(min, max, &choice);
        if (status == IntValid) return choice;
        if (status == IntEOF)   return min;
        printf("Please enter a number from %d to %d.\n", min, max);
    }
}

static int option_to_slot(int option)
{
    return option == SAVE_SLOT_COUNT + 1 ? SAVE_SLOT_AUTO : option;
}

static void print_slot(int option, int slot)
{
    SaveSummary s;
    get_save_summary(slot, &s);
    const char *label = (slot == SAVE_SLOT_AUTO) ? "Autosave" : "Slot";

    if (s.valid)
    {
        printf("%d. %-8s %s (Trainer: %s) - %s %s, %s | Cash: %d | Fans: %d\n",
               option, label, s.trainee_name, s.trainer_name,
               s.date.char_biweek, s.date.char_month, s.date.char_year, s.cash, s.fans);
    }
    else if (s.exists)
    {
        printf("%d. %-8s [damaged]\n", option, label);
    }
    else
    {
        printf("%d. %-8s [empty]\n", option, label);
    }
}

int main_load_career_menu(GameData *gamedata)
{
    clear_screen();
    printf("=== Load Career ===\n\n");
    for (int option = 1; option <= SAVE_SLOT_COUNT + 1; option++)
        print_slot(option, option_to_slot(option));
    printf("0. Back\n\n");

    int choice = read_choice(0, SAVE_SLOT_COUNT + 1);
    if (choice == 0) return SceneStartMenu;

    int rc = load_game(gamedata, option_to_slot(choice));
    if (rc != SAVE_OK)
    {
        printf("\nCould not load: %s\n", save_error_text(rc));
        wait_for_enter();
        return SceneLoadCareer; // show the menu again
    }

    printf("\nCareer loaded!\n");
    wait_for_enter();
    return SceneActionHub;
}

int main_save_game_menu(GameData *gamedata)
{
    clear_screen();
    printf("=== Save Game ===\n\n");
    for (int slot = 1; slot <= SAVE_SLOT_COUNT; slot++)
        print_slot(slot, slot);
    printf("0. Back\n\n");

    int slot = read_choice(0, SAVE_SLOT_COUNT);
    if (slot == 0) return SceneActionHub;

    SaveSummary s;
    get_save_summary(slot, &s);
    if (s.exists)
    {
        char answer[NAMESIZE];
        printf("\nThat slot is already used. Overwrite? (y/n): ");
        int status = input_character(answer);
        if (status == CharEOF || (answer[0] != 'y' && answer[0] != 'Y'))
        {
            printf("Cancelled.\n");
            wait_for_enter();
            return SceneActionHub;
        }
    }

    int rc = save_game(gamedata, slot);
    if (rc == SAVE_OK) printf("\nGame saved to slot %d.\n", slot);
    else               printf("\nCould not save: %s\n", save_error_text(rc));
    wait_for_enter();
    return SceneActionHub;
}
