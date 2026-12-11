#include "GameHeaders.h"
#include "DataManager.h"
#include "Events.h"
#include "GenericFunctions.h"

//Stub for events
void winter_events(GameData *gamedata){
    Racer *trainee = &gamedata->trainee;
    Trainer *trainer = &gamedata->trainer;
    if(gamedata->date.season == WINTER){
    int eventroll = {rand() % 8 + 1};
    clear_screen();
    std_header("Seasonal Event");
    switch(eventroll){
    case 1:
        printf("Low temperatures causes your trainee to catch a cold \n");
        update_racer_stat(trainee, NumPower, -LOSE_STAT_SMALL);
        update_racer_stat(trainee, NumStamina, -LOSE_STAT_SMALL);
        printf("-%d Power, -%d Stamina \n", LOSE_MOOD_SMALL, LOSE_STAT_SMALL);
        break;
    case 2:
        printf("Your trainee makes a snowman \n");
        update_racer_stat(trainee, NumMood, GAIN_MOOD_SMALL);
        printf("+%d Mood \n", GAIN_MOOD_SMALL);
        break;
    case 3:
        if(trainer->cash >= LOSE_CASH_BIG){
        printf("You buy your trainee new winter clothes \n");
        update_racer_stat(trainee, NumMood, GAIN_MOOD_BIG);
        update_trainer_stat(trainer, NumCash, -LOSE_CASH_BIG);
        printf("+%d Mood, -%d Cash \n", GAIN_MOOD_BIG, LOSE_CASH_BIG);
        }else{
        printf("You try to buy your trainee new winter clothes but don't have enough cash\n");
        update_racer_stat(trainee, NumMood, -LOSE_MOOD_SMALL);
        printf("-%d Mood \n", LOSE_MOOD_SMALL);
        }
        break;
    case 4:
        printf("Your Trainee suffers from frostbite \n");
        update_racer_stat(trainee, NumMood, -LOSE_MOOD_BIG);
        update_racer_stat(trainee, NumSpeed, -LOSE_STAT_BIG);
        printf("-%d Power, -%d Speed\n", LOSE_STAT_BIG, LOSE_STAT_BIG);
        break;
    case 5:
        printf("The Trainee feels motivated to train harder to hit their goals \n");
        update_racer_stat(trainee, NumSpeed, GAIN_STAT_SMALL);
        update_racer_stat(trainee, NumGuts, GAIN_STAT_SMALL);
        update_racer_stat(trainee, NumWit, GAIN_STAT_SMALL);
        update_racer_stat(trainee, NumPower, GAIN_STAT_SMALL);
        printf("+%d Speed, +%d Guts, +%d Wits, +%d Power \n", GAIN_STAT_SMALL, GAIN_STAT_SMALL, GAIN_STAT_SMALL, GAIN_STAT_SMALL);
        break;
    case 6:
        printf("The Trainee reads a book about racing \n");
        update_racer_stat(trainee, NumWit, GAIN_STAT_SMALL);
        update_racer_stat(trainee, NumSpeed, GAIN_STAT_SMALL);
        printf("+%d Wits +%d Speed\n", GAIN_STAT_SMALL, GAIN_STAT_SMALL);
        break;
    case 7:
        printf("The Trainee finds extra cash on their pocket \n");
        update_trainer_stat(trainer, NumCash, GAIN_CASH_SMALL);
        printf("+%d Cash \n", GAIN_CASH_SMALL);
        break;
    case 8:
        printf("The Trainee gets a good rest");
        update_racer_stat(trainee, NumCurrentEnergy, GAIN_ENERGY_SMALL);
        printf("+%d Energy \n", GAIN_ENERGY_SMALL);
        break;
    }
}
}

void spring_events(GameData *gamedata)
{
    Racer *trainee = &gamedata->trainee;
    Trainer *trainer = &gamedata->trainer;
    if(gamedata->date.season == SPRING)
    {
        int eventroll = {rand() % 8 + 1};
        clear_screen();
        std_header("Seasonal Event");
        switch(eventroll)
        {
        case 1:
            printf("The Trainee studies racing tactics on their spare time\n");
            update_racer_stat(trainee, NumWit, GAIN_STAT_BIG);
            printf("+%d Wit \n", GAIN_STAT_BIG);
            break;
        case 2:
            printf("Your trainee gives up on their new year's resolution \n");
            update_racer_stat(trainee, NumMood, -LOSE_MOOD_SMALL);
            printf("-%d Mood \n", LOSE_MOOD_SMALL);
            break;
        case 3:
            if(trainer->cash >= LOSE_CASH_BIG){
            printf("You buy your trainee new spring clothes \n");
            update_racer_stat(trainee, NumMood, GAIN_MOOD_BIG);
            update_trainer_stat(trainer, NumCash, -LOSE_CASH_BIG);
            printf("+%d Mood, -%d Cash \n", GAIN_MOOD_BIG, LOSE_CASH_BIG);
            }else{
            printf("You try to buy your trainee new spring clothes but don't have enough cash\n");
            update_racer_stat(trainee, NumMood, -LOSE_MOOD_BIG);
            printf("-%d Mood \n", LOSE_MOOD_BIG);
            }
            break;
        case 4:
            if(trainer->cash >= LOSE_CASH_BIG){
            printf("Your Trainee Loses a Bet in a Casino\n");
            update_racer_stat(trainee, NumMood, -LOSE_MOOD_SMALL);
            update_trainer_stat(trainer, NumCash, -LOSE_CASH_BIG);
            printf("-%d Mood, -%d Cash\n", LOSE_MOOD_SMALL, LOSE_CASH_BIG);
            }else{
            printf("Your Trainee goes to a casino but lacks cash to bet\n");
            update_racer_stat(trainee, NumMood, -LOSE_MOOD_SMALL);
            printf("-%d Mood \n", LOSE_MOOD_SMALL);
            }
            break;
        case 5:
            printf("The Trainee sleeps in instead of training");
            update_racer_stat(trainee, NumMood, GAIN_MOOD_SMALL);
            update_racer_stat(trainee, NumCurrentEnergy, GAIN_ENERGY_SMALL);
            update_racer_stat(trainee, NumGuts, -LOSE_STAT_SMALL);
            printf("+%d Mood, +%d Energy, -%d Guts \n", GAIN_MOOD_SMALL, GAIN_ENERGY_SMALL, LOSE_STAT_SMALL);
            break;
        case 6:
            if(trainer->cash >= LOSE_CASH_BIG){
            printf("Your Trainee Wins a Bet in a Casino\n");
            update_racer_stat(trainee, NumMood, GAIN_MOOD_BIG);
            update_trainer_stat(trainer, NumCash, GAIN_CASH_BIG);
            printf("+%d Mood, +%d Cash\n", GAIN_MOOD_BIG, GAIN_CASH_BIG);
            }else{
            printf("Your Trainee goes to a casino but lacks cash to bet\n");
            update_racer_stat(trainee, NumMood, -LOSE_MOOD_SMALL);
            printf("-%d Mood \n", LOSE_MOOD_SMALL);
            }
            break;
        case 7:
            printf("The trainee goes for a long jog\n");
            update_racer_stat(trainee, NumStamina, GAIN_STAT_SMALL);
            printf("+%d Stamina\n", GAIN_STAT_BIG);
            break;
        case 8:
            printf("The trainee participates on a marathon \n");
            update_racer_stat(trainee, NumStamina, GAIN_STAT_BIG);
            printf("+%d Stamina\n", GAIN_STAT_BIG);
            break;
        }
    }
}


void summer_events(GameData *gamedata){
    Racer *trainee = &gamedata->trainee;
    Trainer *trainer = &gamedata->trainer;
    if(gamedata->date.season == SUMMER){
    int eventroll = {rand() % 8 + 1};
    clear_screen();
    std_header("Seasonal Event");
    switch(eventroll){
    case 1:
        printf("The Trainee consumes cold treats\n");
        if(trainer->cash >= LOSE_CASH_SMALL){
        update_racer_stat(trainee, NumMood, GAIN_MOOD_SMALL);
        update_trainer_stat(trainer, NumCash, -LOSE_CASH_SMALL);
        printf("+%d Mood, -%d Cash\n", GAIN_MOOD_SMALL, LOSE_CASH_SMALL);
        }else{
        printf("The Trainee craved cold treats but the cash was not there\n");
        update_racer_stat(trainee, NumMood, -LOSE_MOOD_SMALL);
        printf("-%d Mood \n", LOSE_MOOD_SMALL);
        }
        break;
    case 2:
        printf("Your trainee gets sunburned \n");
        update_racer_stat(trainee, NumMood, -LOSE_STAT_SMALL);
        printf("-%d Guts \n", LOSE_STAT_SMALL);
        break;
    case 3:
        if(trainer->cash >= LOSE_CASH_BIG){
        printf("You buy your trainee new summer clothes \n");
        update_racer_stat(trainee, NumMood, GAIN_MOOD_BIG);
        update_trainer_stat(trainer, NumCash, -LOSE_CASH_BIG);
        printf("+%d Mood, -%d Cash \n", GAIN_MOOD_BIG, LOSE_CASH_BIG);
        }else{
        printf("You try to buy your trainee new summer clothes but don't have enough cash\n");
        update_racer_stat(trainee, NumMood, -LOSE_MOOD_SMALL);
        printf("-%d Mood \n", LOSE_MOOD_SMALL);
        }
        break;
    case 4:
        printf("Your Trainee goes to the Beach \n");
        if(trainer->cash >= LOSE_CASH_BIG){
        update_racer_stat(trainee, NumMood, GAIN_MOOD_BIG);
        update_trainer_stat(trainer, NumCash, -LOSE_CASH_BIG);
        printf("+%d Mood, -%d Cash\n", GAIN_MOOD_BIG, LOSE_CASH_BIG);
        }else{
        printf("The Trainee was midway through their beach get away planning but had to cancel due to lack of cash\n");
        update_racer_stat(trainee, NumMood, -LOSE_MOOD_SMALL);
        printf("-%d Mood \n", LOSE_MOOD_SMALL);
        }
        break;
    case 5:
        printf("The Trainee Overheats on the track \n");
        update_racer_stat(trainee, NumSpeed, -LOSE_STAT_SMALL);
        update_racer_stat(trainee, NumGuts, -LOSE_STAT_SMALL);
        printf("-%d Speed, -%d Guts \n", LOSE_STAT_SMALL, LOSE_STAT_SMALL);
        break;
    case 6:
        printf("The Trainee spends extra time working on their acceleration at the track \n");
        update_racer_stat(trainee, NumPower, GAIN_STAT_BIG);
        printf("+%d Power \n", GAIN_STAT_BIG);
        break;
    case 7:
        printf("The Trainee suffers severe leg cramps \n");
        update_racer_stat(trainee, NumPower, LOSE_STAT_SMALL);
        printf("-%d Power, -%d Speed \n", LOSE_STAT_SMALL, LOSE_STAT_SMALL);
    case 8:
        printf("The Trainee builds a large sand castle");
        update_racer_stat(trainee, NumMood, GAIN_MOOD_SMALL);
        printf("+%d Mood \n", GAIN_MOOD_SMALL);
    }
}
}


void fall_events(GameData *gamedata){
    Racer *trainee = &gamedata->trainee;
    Trainer *trainer = &gamedata->trainer;
    if(gamedata->date.season == FALL){
    int eventroll = {rand() % 8 + 1};
    clear_screen();
    std_header("Seasonal Event");
    switch(eventroll){
    case 1:
        if(trainer->cash >= LOSE_CASH_SMALL){
        printf("The Trainee consumes specialty fall treats\n");
        update_racer_stat(trainee, NumMood, GAIN_MOOD_SMALL);
        update_trainer_stat(trainer, NumCash, -LOSE_CASH_SMALL);
        printf("+%d Mood -%d Cash\n", GAIN_MOOD_SMALL, LOSE_CASH_SMALL);
        }else{
        printf("The Trainee tried buying fall treats but realized their wallet was empty\n");
        update_racer_stat(trainee, NumMood, -LOSE_MOOD_SMALL);
        printf("-%d Mood \n", LOSE_MOOD_SMALL);
        }
        break;
    case 2:
        if(trainer->cash >= LOSE_CASH_SMALL){
        printf("Your trainee attends a party \n");
        update_racer_stat(trainee, NumMood, GAIN_MOOD_SMALL);
        update_trainer_stat(trainer, NumCash, -LOSE_CASH_SMALL);
        printf("+%d Mood -%d\n", GAIN_MOOD_SMALL, LOSE_CASH_SMALL);
        }else{
        printf("The Trainee misses a party they were invited in due to lack of cash\n");
        update_racer_stat(trainee, NumMood, -LOSE_MOOD_SMALL);
        printf("-%d Mood \n", LOSE_MOOD_SMALL);
        }
        break;
    case 3:
        if(trainer->cash >= LOSE_CASH_BIG){
        printf("You buy your trainee new fall clothes \n");
        update_racer_stat(trainee, NumMood, GAIN_MOOD_BIG);
        update_trainer_stat(trainer, NumCash, -LOSE_CASH_BIG);
        printf("+%d Mood, -%d Cash \n", GAIN_MOOD_BIG, LOSE_CASH_BIG);
        }else{
        printf("You try to buy your trainee new fall clothes but don't have enough cash\n");
        update_racer_stat(trainee, NumMood, -LOSE_MOOD_SMALL);
        printf("-%d Mood \n", LOSE_MOOD_SMALL);
        }
        break;
    case 4:
        if(trainer->cash >= LOSE_CASH_BIG){
        printf("Your Trainee goes leaf peeping \n");
        update_racer_stat(trainee, NumMood, GAIN_MOOD_SMALL);
        update_racer_stat(trainee, NumGuts, GAIN_STAT_SMALL);
        update_trainer_stat(trainer, NumCash, -LOSE_CASH_BIG);
        printf("+%d Mood, +%d Guts -%d Cash\n", GAIN_MOOD_SMALL, GAIN_STAT_SMALL, LOSE_CASH_BIG);
        }else{
        printf("the Trainee wanted to go leaf peeping but don't have enough cash\n");
        update_racer_stat(trainee, NumMood, -LOSE_MOOD_SMALL);
        printf("-%d Mood \n", LOSE_MOOD_SMALL);
        }
        break;
    case 5:
        printf("The Trainee works hard for their goal \n");
        update_racer_stat(trainee, NumGuts, GAIN_STAT_BIG);
        update_racer_stat(trainee, NumPower, GAIN_STAT_SMALL);
        printf("+%d Guts, +%d Power \n", GAIN_STAT_BIG, GAIN_STAT_SMALL);
        break;
    case 6:
        printf("The Trainee pets a friendly dog \n");
        update_racer_stat(trainee, NumMood, GAIN_MOOD_SMALL);
        printf("+%d Mood \n", GAIN_MOOD_SMALL);
        break;
    case 7:
        printf("The Trainee feels overworked \n");
        update_racer_stat(trainee, NumGuts, -LOSE_STAT_BIG);
        update_racer_stat(trainee, NumSpeed, -LOSE_STAT_SMALL);
        update_racer_stat(trainee, NumWit, -LOSE_STAT_SMALL);
        printf("-%d Guts, -%d Speed, -%d Wit \n", LOSE_STAT_BIG, LOSE_STAT_SMALL, LOSE_STAT_SMALL);
        break;
    case 8:
        printf("The Trainee stays up playing games \n");
        update_racer_stat(trainee, NumMood, GAIN_STAT_SMALL);
        update_racer_stat(trainee, NumGuts, -LOSE_STAT_SMALL);
        update_racer_stat(trainee, NumWit, -LOSE_STAT_SMALL);
        update_racer_stat(trainee, NumCurrentEnergy, -LOSE_STAT_SMALL);
        printf("+%d Mood, -%d Guts, -%d Wit, -%d Energy \n", GAIN_STAT_SMALL, LOSE_STAT_SMALL, LOSE_STAT_SMALL, LOSE_STAT_SMALL);
        break;
    }
}
}
