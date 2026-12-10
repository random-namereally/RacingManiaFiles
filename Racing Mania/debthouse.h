#ifndef DEBTHOUSE_H
#define DEBTHOUSE_H

#include "GameHeaders.h"

#define MICRO_DEBT_GAIN 50

#define MICRO_CASH_GAIN 50

#define SMALL_DEBT_GAIN 100

#define SMALL_CASH_GAIN 100

#define MEDIUM_DEBT_GAIN 200

#define MEDIUM_CASH_GAIN 200

#define LARGE_CASH_GAIN 400

#define LARGE_DEBT_GAIN 400

#define MASSIVE_CASH_GAIN 800

#define MASSIVE_DEBT_GAIN 800

#define DEBT_INTEREST_RATE 0.05

int main_debthouse(GameData *gamedata);

int debt_racer(Trainer *trainer, Pass stat_type, int loan);

void print_debthouse_choice(void);

void print_debt_not_paid_yet(void);

void make_debthouse_choice(Trainer *trainer);

int pay_off_debt(Trainer *trainer);

void print_debt_cannot_be_paid_yet(void);

void debt_events(GameData *gamedata);

#endif
