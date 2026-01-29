#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

class Npc {
protected:
    string name{ "персонаж" };
    unsigned int health{ 10 };
    float damage{ 5 };
    unsigned short lvl{ 1 };
    unsigned int experience{ 0 };
    int gold{ 100 };
    vector<string> inventory;

public:
    // Геттеры
    string GetName() const { return name; }
    unsigned int GetHealth() const { return health; }
    float GetDamage() const { return damage; }
    unsigned short GetLvl() const { return lvl; }
    unsigned int GetExperience() const { return experience; }
    int GetGold() const { return gold; }
    const vector<string>& GetInventory() const { return inventory; }

    // Виртуальные методы
    virtual void GetInfo();
    virtual void Create() = 0; // Чистый виртуальный метод
    virtual void Attack(Npc* target);
    virtual void TakeDamage(int amount);
    virtual void GainExperience(int exp);
    virtual void LevelUp();
    virtual bool IsAlive() const { return health > 0; }

    void AddGold(int amount);
    void AddItem(const string& item);
    void ShowInventory();

    virtual bool Save();
    virtual bool Load();

    virtual ~Npc() = default;
};