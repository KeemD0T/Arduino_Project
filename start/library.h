#pragma once 
#include "mode.h"
#include "invadersgame.h"
#include "flappygame.h"
#include "dinosaurgame.h"

InvadersGame invaders_game = InvadersGame();
FlappyGame flappy_game;
DinosaurGame dinosaur_game;

Mode* modes[NUM_MODES] = {nullptr};
modes[0] = &invaders_game;
modes[1] = &flappy_game;
modes[2] = &dinosaur_game;
