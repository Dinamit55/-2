#pragma once
#include "BaseClasses.h"
#include <vector>

class Knight : virtual public Npc {
protected:
    unsigned short strength{ 31 };
    int armor{ 15 };
    vector<string> weapons{ "кинжал","јрбалет","јлебарда","боевой молот", "клинок", "меч"};

public:
    Knight();
    void GetWeapons();
    void GetInfo() override;
    void Create() override;
    void TakeDamage(int amount) override;
    void LevelUp() override;
    ~Knight() override;
};

class Wizard : virtual public Npc {
protected:
    unsigned short intellect{ 27 };
    int mana{ 100 };
    vector<string> spells{ "вспышка", "магическа€ стрела", "огненный шар", "метеоритный дождь" };

public:
    Wizard();
    void GetInfo() override;
    void CastSpell();
    void Create() override;
    void Attack(Npc* target) override;
    void LevelUp() override;
    ~Wizard() override;
};

class Rogue : virtual public Npc {
protected:
    unsigned short agility{ 29 };
    int dodge{ 25 };
    vector<string> tricks{ "скрытный удар", "отравленный клинок", "дымна€ завеса", "двойной выпад" };

public:
    Rogue();
    void GetTricks();
    void GetInfo() override;
    void Create() override;
    void Attack(Npc* target) override;
    void TakeDamage(int amount) override;
    void LevelUp() override;
    ~Rogue() override;
};