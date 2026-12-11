#include "GameHeaders.h"

void DoAction(GameData *gamedata, Actions action)
{
    int invalid = 0; // Used by infirmary and train to not increment

    switch (action)
    {
        case DoTrain:
            invalid = main_training_hub(gamedata);
            break;


        case DoRest:
            main_rest(gamedata);
            break;

        case DoRecreation:
            invalid = main_recreation(gamedata);
            break;

        case DoDebtHouse:
            invalid = main_debthouse(gamedata);
            break;

        case DoInfirmary:
            invalid = main_infirmary(gamedata);
            break;

        case DoRace:
            invalid = main_race_hub(gamedata);
            break;

        default:
            break;
    }
    if (invalid) return;
    TurnTransition(gamedata);
    return;
}

