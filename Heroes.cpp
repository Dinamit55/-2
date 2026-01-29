#include "Heroes.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>
using namespace std;

// Knight
Knight::Knight() {
    name = "рыцарь";
    health = 150;
    damage = 12;
    armor = 20;
}

void Knight::GetWeapons() {
    cout << name << " взял в руки " << weapons[lvl - 1] << endl;
}


void Knight::GetInfo() {
    Npc::GetInfo();
    cout << "Сила: " << strength << endl;
    cout << "Броня: " << armor << endl;
    cout << "Доступное оружие: ";
    for (size_t i = 0; i < min(static_cast<size_t>(lvl), weapons.size()); i++) {
        cout << weapons[i];
        if (i < min(static_cast<size_t>(lvl), weapons.size()) - 1) cout << ", ";
    }
    cout << endl << "==========================================" << endl;
}


void Knight::Create() {
    cout << "==========================================" << endl;
    cout << "Ты — рыцарь Серебряного Щита, защитник королевства Элария!" << endl;
    cout << "Особенности:" << endl;
    cout << "- Высокая защита и здоровье" << endl;
    cout << "- Мощные удары в ближнем бою" << endl;
    cout << "- Верный слуга королевства" << endl;
    cout << "==========================================" << endl;
    cout << "Введите имя рыцаря: ";
    cin >> name;
    GetInfo();
    GetWeapons();
}


void Knight::TakeDamage(int amount) {
    int actualDamage = max(1, amount - armor / 3);
    health = (actualDamage > health) ? 0 : health - actualDamage;
    cout << name << " блокирует часть урона доспехами!" << endl;
    cout << name << " получает " << actualDamage << " урона! (Броня: " << armor << ")" << endl;
    if (health <= 0) {
        cout << name << " пал смертью храбрых, защищая Эларию от тьмы Мортануса" << endl;
    }
}


void Knight::LevelUp() {
    Npc::LevelUp();
    strength += 5;
    armor += 3;
    cout << "Сила +5, Броня +3" << endl;
}

Knight::~Knight() {
    if (health <= 0) {
        cout << name << " пал смертью храбрых, защищая Эларию от тьмы Мортануса" << endl;
    }
}

// Wizard
Wizard::Wizard() {
    name = "маг";
    health = 80;
    damage = 18;
    mana = 100;
}


void Wizard::GetInfo() {
    Npc::GetInfo();
    cout << "Интеллект: " << intellect << endl;
    cout << "Мана: " << mana << endl;
    cout << "Доступные заклинания: ";
    for (size_t i = 0; i < min(static_cast<size_t>(lvl), spells.size()); i++) {
        cout << spells[i];
        if (i < min(static_cast<size_t>(lvl), spells.size()) - 1) cout << ", ";
    }
    cout << endl << "==========================================" << endl;
}

void Wizard::CastSpell() {
    cout << name << " применяет " << spells[lvl - 1] << endl;
}


void Wizard::Create() {
    cout << "==========================================" << endl;
    cout << "Ты — маг Звёздного Круга, хранитель светлой магии Эларии!" << endl;
    cout << "Особенности:" << endl;
    cout << "- Мощные магические атаки" << endl;
    cout << "- Большой запас маны" << endl;
    cout << "- Хранитель древних знаний" << endl;
    cout << "==========================================" << endl;
    cout << "Введите имя мага: ";
    cin >> name;
    GetInfo();
    CastSpell();
}


void Wizard::Attack(Npc* target) {
    if (mana >= 20) {
        mana -= 20;
        int spellDamage = static_cast<int>(damage) + intellect / 3;
        cout << name << " произносит заклинание!" << endl;
        cout << name << " атакует " << target->GetName() << " магией!" << endl;
        target->TakeDamage(spellDamage);
    }
    else {
        cout << "Недостаточно маны! Используется обычная атака." << endl;
        Npc::Attack(target);
    }
}


void Wizard::LevelUp() {
    Npc::LevelUp();
    intellect += 8;
    mana += 30;
    cout << "Интеллект +8, Мана +30" << endl;
}

Wizard::~Wizard() {
    if (health <= 0) {
        cout << name << " испустил последний вздох, пытаясь остановить Мортануса" << endl;
    }
}

// Rogue
Rogue::Rogue() {
    name = "разбойник";
    health = 100;
    damage = 15;
    dodge = 30;
}

void Rogue::GetTricks() {
    cout << name << " готовится использовать " << tricks[lvl - 1] << endl;
}


void Rogue::GetInfo() {
    Npc::GetInfo();
    cout << "Ловкость: " << agility << endl;
    cout << "Уворот: " << dodge << "%" << endl;
    cout << "Доступные приёмы: ";
    for (size_t i = 0; i < min(static_cast<size_t>(lvl), tricks.size()); i++) {
        cout << tricks[i];
        if (i < min(static_cast<size_t>(lvl), tricks.size()) - 1) cout << ", ";
    }
    cout << endl << "==========================================" << endl;
}


void Rogue::Create() {
    cout << "==========================================" << endl;
    cout << "Ты — разбойник Тени, мастер скрытных атак против слуг Мортануса!" << endl;
    cout << "Особенности:" << endl;
    cout << "- Высокий шанс уворота" << endl;
    cout << "- Критические удары" << endl;
    cout << "- Мастер скрытности" << endl;
    cout << "==========================================" << endl;
    cout << "Введите имя разбойника: ";
    cin >> name;
    GetInfo();
    GetTricks();
}


void Rogue::Attack(Npc* target) {
    cout << name << " использует " << tricks[lvl - 1] << "!" << endl;

    if (rand() % 100 < agility) {
        int critDamage = static_cast<int>(damage * 2);
        cout << "КРИТИЧЕСКИЙ УДАР!" << endl;
        target->TakeDamage(critDamage);
    }
    else {
        Npc::Attack(target);
    }
}

void Rogue::TakeDamage(int amount) {
    if (rand() % 100 < dodge) {
        cout << name << " уворачивается от атаки!" << endl;
        return;
    }
    Npc::TakeDamage(amount);
}

void Rogue::LevelUp() {
    Npc::LevelUp();
    agility += 6;
    dodge += 5;
    cout << "Ловкость +6, Уворот +5%" << endl;
}

Rogue::~Rogue() {
    if (health <= 0) {
        cout << name << " исчез в тени, выполнив свой долг перед Эларией" << endl;
    }
}