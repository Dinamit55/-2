#include <iostream>
#include <windows.h>
#include <memory>
#include <cstdlib>
#include <ctime>
#include "BaseClasses.h"
#include "Heroes.h"
#include "GameSystem.h"
using namespace std;

int main() {
    setlocale(LC_ALL, "Rus");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    unsigned int seed = static_cast<unsigned int>(time(NULL));
    srand(seed);

    unique_ptr<Npc> hero = nullptr;
    bool gameRunning = true;
    bool characterCreated = false;

    ShowTitle();

    while (gameRunning) {
        ShowMainMenu();
        int choice = GetChoice(1, 7);

        switch (choice) {
        case 1: {
            cout << "\n======== ВЫБОР ГЕРОЯ ЭЛАРИИ ========" << endl;
            cout << "1. Рыцарь Серебряного Щита" << endl;
            cout << "2. Маг Звёздного Круга" << endl;
            cout << "3. Разбойник Тени" << endl;
            cout << "====================================" << endl;
            cout << "Выберите героя: ";

            int heroChoice = GetChoice(1, 3);

            switch (heroChoice) {
            case 1:
                hero = make_unique<Knight>();
                break;
            case 2:
                hero = make_unique<Wizard>();
                break;
            case 3:
                hero = make_unique<Rogue>();
                break;
            }

            hero->Create();
            characterCreated = true;
            break;
        }

        case 2:
            if (hero) {
                if (hero->Load()) {
                    cout << "Игра успешно загружена из королевских архивов!" << endl;
                    characterCreated = true;
                }
                else {
                    cout << "Не удалось загрузить сохранение. Архивы повреждены!" << endl;
                }
            }
            else {
                cout << "Сначала создайте героя!" << endl;
            }
            break;

        case 3:
            if (characterCreated) {
                hero->GetInfo();
            }
            else {
                cout << "Сначала создайте героя!" << endl;
            }
            break;

        case 4:
            if (characterCreated) {
                Adventure(hero.get());
            }
            else {
                cout << "Сначала создайте героя!" << endl;
            }
            break;

        case 5:
            if (characterCreated) {
                hero->ShowInventory();
            }
            else {
                cout << "Сначала создайте героя!" << endl;
            }
            break;

        case 6:
            if (characterCreated) {
                if (hero->Save()) {
                    cout << "Игра сохранена в королевских архивах!" << endl;
                }
                else {
                    cout << "Не удалось сохранить игру. Архивы заблокированы!" << endl;
                }
            }
            else {
                cout << "Сначала создайте героя!" << endl;
            }
            break;

        case 7:
            cout << "\n==========================================" << endl;
            cout << "   До новых встреч в королевстве Элария!  " << endl;
            cout << "==========================================" << endl;
            gameRunning = false;
            break;
        }

        if (gameRunning && characterCreated) {
            cout << "\nНажмите Enter чтобы продолжить...";
            cin.ignore();
            cin.get();
        }
        else {
            cin.ignore();
        }
    }

    return 0;
}