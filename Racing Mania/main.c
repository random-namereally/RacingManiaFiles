#include "GameHeaders.h"

int main ()
{
    GameData gamedata;
    RaceSimData racesimdata;
    rand_seed();
    initialize_game(&gamedata, &racesimdata);


  int current_scene = SceneStartMenu;
  while(1)
  {
    switch (current_scene)
    {
    case SceneStartMenu:            current_scene = main_start_menu         (&gamedata); break;
    case SceneStartCareer:          current_scene = main_start_career_menu  (&gamedata); break;
    case SceneManual:               current_scene = main_manual_menu   (&gamedata); break;
    case SceneAbout:                current_scene = main_about_us_menu   (&gamedata); break;
    case SceneBlackjack:            current_scene = main_blackjack          (&gamedata); break;
    case SceneError:                exit(1);                                             break;
    case SceneExitGame:             clear_screen(); printf("Thanks for playing!\n Press Enter to Quit\n"); getchar(); exit(0); break;
    case SceneActionHub:            current_scene = main_action_hub_menu    (&gamedata); break;
    case SceneTrainingHub:          current_scene = main_training_hub       (&gamedata); break;
    //case SceneEnding:             current_scene = ending_screen           (&gamedata); break;
    default:                        exit(1);                                             break;
    }
  }

}
