#include "Enemies.h"
#include <iostream>
using namespace std;

Enemy::Enemy(string enemyType) {
    type = enemyType;

    if (enemyType == "Гоблин-разведчик") {
        name = "Гоблин-разведчик";
        health = 40;
        damage = 8;
        rewardExp = 25;
    }
    else if (enemyType == "Орк-воин") {
        name = "Орк-воин";
        health = 80;
        damage = 15;
        rewardExp = 40;
    }
    else if (enemyType == "Скелет-воин") {
        name = "Скелет-воин";
        health = 50;
        damage = 10;
        rewardExp = 30;
    }
    else if (enemyType == "Тёмный волк") {
        name = "Тёмный волк";
        health = 35;
        damage = 12;
        rewardExp = 20;
    }
    else if (enemyType == "Приспешник Мортануса") {
        name = "Приспешник Мортануса";
        health = 100;
        damage = 18;
        rewardExp = 50;
    }
    else if (enemyType == "Дракон тьмы") {
        name = "Дракон тьмы";
        health = 200;
        damage = 25;
        rewardExp = 100;
    }
    else if (enemyType == "МОРТАНУС") {
        name = "МОРТАНУС";
        health = 250;
        damage = 15;
        rewardExp = 500;
    }
    else
        name = "Слайм";
        health = 20;
        damage = 5;
        rewardExp = 15;
    
}

void Enemy::Create() {
    name = type;
}

int Enemy::GetRewardExp() const {
    return rewardExp;
}

void Enemy::GetInfo() {
    cout << "==========================================" << endl;
    cout << "ВРАГ: " << name << endl;
    cout << "Тип: " << type << endl;
    cout << "Здоровье: " << health << endl;
    cout << "Урон: " << damage << endl;
    cout << "==========================================" << endl;
}

void Enemy::Attack(Npc* target) {
    cout << name << " — слуга Мортануса атакует!" << endl;
    Npc::Attack(target);
}