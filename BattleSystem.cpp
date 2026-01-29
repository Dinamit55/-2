#include "BattleSystem.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
using namespace std;

void ShowBattleMenu() {
    cout << "\n============ ХОД ИГРОКА ============" << endl;
    cout << "1. Атаковать" << endl;
    cout << "2. Использовать предмет" << endl;
    cout << "3. Попытаться сбежать" << endl;
    cout << "4. Показать инвентарь" << endl;
    cout << "====================================" << endl;
    cout << "Выберите действие: ";
}

void Battle(Npc* hero, Enemy& enemy) {
    cout << "\n==========================================" << endl;
    cout << "    БИТВА ЗА ЭЛАРИЮ ПРОТИВ МОРТАНУСА!    " << endl;
    cout << "==========================================" << endl;

    enemy.GetInfo();
    cout << endl;

    int turn = 0;
    bool escaped = false;

    while (hero->IsAlive() && enemy.IsAlive() && !escaped) {
        turn++;
        cout << "\n--- Ход " << turn << " ---" << endl;

        cout << hero->GetName() << ": " << hero->GetHealth() << " HP" << endl;
        cout << enemy.GetName() << ": " << enemy.GetHealth() << " HP" << endl;

        ShowBattleMenu();

        int action;
        cin >> action;

        switch (action) {
        case 1:
            hero->Attack(&enemy);
            break;

        case 2: {
            hero->ShowInventory();
            cout << "Введите номер предмета для использования (0 - отмена): ";
            int itemChoice;
            cin >> itemChoice;

            if (itemChoice > 0) {
                cout << "Эта функция в разработке..." << endl;
            }
            break;
        }

        case 3:
            if (rand() % 100 < 40) {
                cout << "Вам удалось сбежать с поля боя!" << endl;
                escaped = true;
            }
            else {
                cout << "Не удалось сбежать! Враг блокирует путь!" << endl;
            }
            break;

        case 4:
            hero->ShowInventory();
            break;

        default:
            cout << "Неверное действие!" << endl;
            continue;
        }

        if (!escaped && enemy.IsAlive()) {
            cout << "\n--- Ход врага ---" << endl;
            enemy.Attack(hero);
        }
    }

    if (!escaped) {
        if (hero->IsAlive()) {
            cout << "\n==========================================" << endl;
            cout << "        ПОБЕДА НАД СЛУГОЙ ТЬМЫ!           " << endl;
            cout << "==========================================" << endl;

            hero->GainExperience(enemy.GetRewardExp());

            int goldReward = 15 + rand() % 35;
            hero->AddGold(goldReward);

            if (rand() % 100 < 50) {
                vector<string> possibleItems = {
                    "Эликсир здоровья Эларии",
                    "Серебряный меч",
                    "Кольчужная броня",
                    "Свиток магии",
                    "Самоцвет защиты",
                    "Яд паука-оборотня"
                };
                string randomItem = possibleItems[rand() % possibleItems.size()];
                hero->AddItem(randomItem);
            }
        }
        else {
            cout << "\n==========================================" << endl;
            cout << "        ВАШ ГЕРОЙ ПОВЕРЖЕН...             " << endl;
            cout << "==========================================" << endl;
        }
    }
}