#include "BaseClasses.h"
#include <iostream>
using namespace std;


void Npc::GetInfo() {
    cout << "==========================================" << endl;
    cout << "Имя: " << name << endl;
    cout << "Здоровье: " << health << endl;
    cout << "Урон: " << damage << endl;
    cout << "Уровень: " << lvl << endl;
    cout << "Опыт: " << experience << "/100" << endl;
    cout << "Золото: " << gold << endl;
}

void Npc::Attack(Npc* target) {
    cout << name << " атакует " << target->GetName() << "!" << endl;
    target->TakeDamage(static_cast<int>(damage));
}

void Npc::TakeDamage(int amount) {
    health = (amount > health) ? 0 : health - amount;
    cout << name << " получает " << amount << " урона!" << endl;
    if (health <= 0) {
        cout << name << " повержен!" << endl;
    }
}

void Npc::GainExperience(int exp) {
    experience += exp;
    cout << name << " получает " << exp << " опыта!" << endl;
    if (experience >= 100) {
        LevelUp();
    }
}

void Npc::LevelUp() {
    lvl++;
    experience = 0;
    health += 20;
    damage += 5;
    cout << "==========================================" << endl;
    cout << name << " достиг уровня " << lvl << "!" << endl;
    cout << "Здоровье +20, Урон +5" << endl;
    cout << "==========================================" << endl;
}

void Npc::AddGold(int amount) {
    gold += amount;
    cout << "Получено золота: " << amount << endl;
}

void Npc::AddItem(const string& item) {
    inventory.push_back(item);
    cout << "Получен предмет: " << item << endl;
}

void Npc::ShowInventory() {
    cout << "========== ИНВЕНТАРЬ ==========" << endl;
    if (inventory.empty()) {
        cout << "Инвентарь пуст" << endl;
    }
    else {
        for (size_t i = 0; i < inventory.size(); i++) {
            cout << i + 1 << ". " << inventory[i] << endl;
        }
    }
    cout << "Золото: " << gold << endl;
    cout << "================================" << endl;
}

bool Npc::Save() {
    ofstream file("save.txt");
    if (file.is_open()) {
        file << name << endl;
        file << health << endl;
        file << damage << endl;
        file << lvl << endl;
        file << experience << endl;
        file << gold << endl;

        file << inventory.size() << endl;
        for (const auto& item : inventory) {
            file << item << endl;
        }

        file.close();
        return true;
    }
    return false;
}

bool Npc::Load() {
    ifstream file("save.txt");
    if (file.is_open()) {
        file >> name;
        file >> health;
        file >> damage;
        file >> lvl;
        file >> experience;
        file >> gold;

        size_t inventorySize;
        file >> inventorySize;
        inventory.clear();

        string item;
        for (size_t i = 0; i < inventorySize; i++) {
            file >> ws;
            getline(file, item);
            if (!item.empty()) {
                inventory.push_back(item);
            }
        }

        file.close();
        return true;
    }
    return false;
}