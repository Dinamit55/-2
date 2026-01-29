#pragma once
#include "BaseClasses.h"
#include "Heroes.h"
#include "Enemies.h"

void Adventure(Npc* hero);
void ShowTitle();
void ShowMainMenu();
int GetChoice(int min, int max);