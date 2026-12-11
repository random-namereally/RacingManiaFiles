#ifndef RECREATION_H
#define RECREATION_H

#include "GameHeaders.h"

#define RECREATION_COST_CASH 50

#define RECREATION_GAIN_ENERGY 1

#define RECREATION_GAIN_MOOD 1

void print_no_cash_energy(void);

int main_recreation(GameData *gamedata);

int recreation_racer(Racer *trainee, Trainer *trainer, Pass stat_type);

int make_recreation_choice(GameData *gamedata, Racer *trainee, Trainer *trainer);

#endif
