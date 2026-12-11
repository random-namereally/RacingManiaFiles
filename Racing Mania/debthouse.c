#include "debthouse.h"
#include "GameHeaders.h"
#include "GenericFunctions.h"

int main_debthouse(GameData *gamedata){
    clear_screen();
    return make_debthouse_choice(&gamedata->trainer);
}

int debt_racer(Trainer *trainer, Pass stat_type, int loan){
    if (trainer->debt > 0){
        return 0;
    }switch(loan){
        case 1:
            update_trainer_stat(trainer, NumCash, MICRO_CASH_GAIN);
            update_trainer_stat(trainer, NumDebt, MICRO_DEBT_GAIN);
            return 1;
        case 2:
            update_trainer_stat(trainer, NumCash, SMALL_CASH_GAIN);
            update_trainer_stat(trainer, NumDebt, SMALL_DEBT_GAIN);
            return 2;
        case 3:
            update_trainer_stat(trainer, NumCash, MEDIUM_CASH_GAIN);
            update_trainer_stat(trainer, NumDebt, MEDIUM_DEBT_GAIN);
            return 3;
        case 4:
            update_trainer_stat(trainer, NumCash, LARGE_CASH_GAIN);
            update_trainer_stat(trainer, NumDebt, LARGE_DEBT_GAIN);
            return 4;
        case 5:
            update_trainer_stat(trainer, NumCash, MASSIVE_CASH_GAIN);
            update_trainer_stat(trainer, NumDebt, MASSIVE_DEBT_GAIN);
            return 5;
        default:
            return 0;
    }
}

int pay_off_debt(Trainer *trainer){
    if(trainer->debt <= 0){
        return 0;
    }
    if(trainer->cash < trainer->debt){
        return 0;
    }
    int amount = trainer->debt;
    update_trainer_stat(trainer, NumCash, -amount);
    update_trainer_stat(trainer, NumDebt, -amount);
        return 1;
}

void print_debthouse_choice(void){
    std_header("Debt House");
    printf("1. Take out a micro loan\n");
    printf("2. Take out a small loan\n");
    printf("3. Take out a medium loan\n");
    printf("4. Take out a big loan\n");
    printf("5. Take out a massive loan\n");
    printf("6. Pay Debt off fully\n");
    printf("7. Leave Debt House\n");
    printf("\n%s\n", LINE70);
}

void print_debt_not_paid_yet(void){
    printf("\033[1A\033[2K");
    printf("[Clear Debts first before taking out another loan] \n");
}

void print_debt_cannot_be_paid_yet(void){
    printf("\033[1A\033[2K");
    printf("[Cannot pay off debt because you either have no debt or don't have enough cash] \n");
}

int make_debthouse_choice(Trainer *trainer)
{

    char playerchoice = '0';



    while(1)
        {
        print_debthouse_choice();
        std_prompt("Input", 1, 7);
        scanf(" %1c", &playerchoice);
        getflush();
        if(playerchoice == '1'){
            if(debt_racer(trainer, NumDebt, 1)){
                printf("+%d Cash, +%d Debt\n", MICRO_CASH_GAIN, MICRO_DEBT_GAIN);
            }else{
                print_debt_not_paid_yet(); continue;
            }
        }else if(playerchoice == '2'){
            if(debt_racer(trainer, NumDebt, 2)){
                printf("+%d Cash, +%d Debt\n", SMALL_CASH_GAIN, SMALL_DEBT_GAIN);
            }else{
                print_debt_not_paid_yet(); continue;
            }
        }else if(playerchoice == '3'){
            if(debt_racer(trainer, NumDebt, 3)){
                printf("+%d Cash, +%d Debt\n", MEDIUM_CASH_GAIN, MEDIUM_DEBT_GAIN);
            }else{
                print_debt_not_paid_yet(); continue;
            }
        }else if(playerchoice == '4'){
            if(debt_racer(trainer, NumDebt, 4)){
                printf("+%d Cash, +%d Debt\n", LARGE_CASH_GAIN, LARGE_DEBT_GAIN);
            }else{
                print_debt_not_paid_yet(); continue;
            }
        }else if(playerchoice == '5'){
            if(debt_racer(trainer, NumDebt, 5)){
                printf("+%d Cash, +%d Debt\n", MASSIVE_CASH_GAIN, MASSIVE_DEBT_GAIN);
            }else{
                print_debt_not_paid_yet(); continue;
            }
        }else if(playerchoice == '6'){
            if(pay_off_debt(trainer)){
                printf("Debt paid off fully\n");
            }else{
                print_debt_cannot_be_paid_yet(); continue;
            }
        }else if(playerchoice == '7'){
            return 1;
        }else{
            printf("\nPlease enter a valid input \n"); continue;
        }
        return 0;
    }
}

void debt_events(GameData *gamedata){
    Trainer *trainer = &gamedata->trainer;
    if(trainer->debt > 0){
        int debt_interest = trainer->debt * DEBT_INTEREST_RATE;
        std_header("Debt Event");
        if(trainer->cash >= debt_interest){
            printf("You paid %d to the debthouse as interest on your debt \n", debt_interest);
            update_trainer_stat(trainer, NumCash, -debt_interest);
            printf("-%d Cash \n", debt_interest);
        }else if(trainer->cash < debt_interest){
            printf("You didnt have enough cash to pay the interest on your debt, your debt grows \n");
            update_trainer_stat(trainer, NumDebt, debt_interest);
            printf("+%d Debt \n", debt_interest);
        }
    }
}
