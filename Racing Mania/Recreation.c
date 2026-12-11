#include "recreation.h"
#include "GameHeaders.h"
#include "GenericFunctions.h"

int main_recreation(GameData *gamedata){
    int choice = make_recreation_choice(&gamedata->trainee, &gamedata->trainer);
    return choice;
}

int recreation_racer(Racer *trainee, Trainer *trainer, Pass stat_type){
    if (trainer->cash > RECREATION_COST_CASH){
        update_racer_stat(trainee, stat_type, RECREATION_GAIN_MOOD);
        update_racer_stat(trainee, NumCurrentEnergy, RECREATION_GAIN_ENERGY);
        update_trainer_stat(trainer, NumCash, -RECREATION_COST_CASH);
        return 1;
    }else{
        return 0;
    }
}

void print_recreation_choice(void){
    clear_screen();
    std_header("Recreation Activities");
    printf("1. Go to the Spa\n");
    printf("2. Visit a museum\n");
    printf("3. Play in an arcade\n");
    printf("4. Watch a movie on the cinema\n");
    printf("5. Party on a club \n");
    printf("6. Stop Recreation \n");
    printf("\n%s\n", LINE70);
}

void print_no_cash_energy(void){
    printf("\033[1A\033[2K");
    printf("[Not Enough Cash]: ");
    getflush();
}

int make_recreation_choice(Racer *trainee, Trainer *trainer)
{

    char playerchoice = '0';




    while(1)
        {
        clear_screen();
        print_recreation_choice();
        std_prompt("Input", 1, 6);
        scanf(" %1c", &playerchoice);
        getflush();
        if(playerchoice == '1'){
            if(recreation_racer(trainee, trainer, NumMood)){
                printf("+%d Mood, +%d Energy, -%d Cash\n", RECREATION_GAIN_MOOD, RECREATION_GAIN_ENERGY, RECREATION_COST_CASH);
            }else{
                print_no_cash_energy(); continue;
            }
        }else if(playerchoice == '2'){
            if(recreation_racer(trainee, trainer, NumMood)){
                printf("+%d Mood, +%d Energy, -%d Cash\n", RECREATION_GAIN_MOOD, RECREATION_GAIN_ENERGY, RECREATION_COST_CASH);
            }else{
                print_no_cash_energy(); continue;
            }
        }else if(playerchoice == '3'){
            if(recreation_racer(trainee, trainer, NumMood)){
                printf("+%d Mood, +%d Energy, -%d Cash\n", RECREATION_GAIN_MOOD, RECREATION_GAIN_ENERGY, RECREATION_COST_CASH);
            }else{
                print_no_cash_energy(); continue;
            }
        }else if(playerchoice == '4'){
            if(recreation_racer(trainee, trainer, NumMood)){
                printf("+%d Mood, +%d Energy, -%d Cash\n", RECREATION_GAIN_MOOD, RECREATION_GAIN_ENERGY, RECREATION_COST_CASH);
            }else{
                print_no_cash_energy(); continue;
            }
        }else if(playerchoice == '5'){
            if(recreation_racer(trainee, trainer, NumMood)){
                printf("+%d Mood, +%d Energy, -%d Cash\n", RECREATION_GAIN_MOOD, RECREATION_GAIN_ENERGY, RECREATION_COST_CASH);
            }else{
                print_no_cash_energy(); continue;
            }
        }else if(playerchoice == '6'){
            return 1;
        }else{
            printf("\nPlease enter a valid input \n"); continue;

        }
        getflush();
            return 0;
       }

}
