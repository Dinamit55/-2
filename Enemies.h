#pragma once
#include "BaseClasses.h"

class Enemy : public Npc {
private:
    string type;
    int rewardExp;

public:
    Enemy(string enemyType);
    void Create() override;           
    int GetRewardExp() const;
    void GetInfo() override;          
    void Attack(Npc* target) override; 
};