#ifndef TRAINING_H
#define TRAINING_H

#include "GameHeaders.h"

#define TRAINING_COST_CASH 50

#define TRAINING_COST_ENERGY 1

#define TRAINING_GAIN_STAT 10

#define TRAINING_LOSE_STAT 10

#define TRAINING_lOSE_MOOD 1

int main_training(GameData *gamedata);

int train_racer(Racer *trainee, Trainer *trainer, Pass stat_type);

void training_choice(void);

void make_training_choice(Racer *trainee, Trainer *trainer);

#endif
