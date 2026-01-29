#include "GameSystem.h"
#include "BattleSystem.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

void Adventure(Npc* hero) {
    cout << "\n==========================================" << endl;
    cout << "    ОТПРАВЛЯЕМСЯ В ПУТЬ ПО ЭЛАРИИ!       " << endl;
    cout << "==========================================" << endl;

    vector<string> locations = {
        "Лес Теней",
        "Заброшенные руины",
        "Пещеры Гоблинов",
        "Лагерь Орков",
        "Замок Мортануса"
    };

    vector<string> enemies = {
        "Гоблин-разведчик",
        "Орк-воин",
        "Скелет-воин",
        "Тёмный волк",
        "Приспешник Мортануса",
        "Дракон тьмы"
        "Слайм"
        "МОРТАНУС"

    string randomLocation = locations[rand() % locations.size()];
    string randomEnemy = enemies[rand() % enemies.size()];

    cout << "Вы прибыли в: " << randomLocation << endl;
    cout << "На вас нападает: " << randomEnemy << endl;

    Enemy enemy(randomEnemy);
    Battle(hero, enemy);
}

void ShowTitle() {
    cout << "==========================================" << endl;
    cout << "   КОРОЛЕВСТВО ЭЛАРИЯ: БИТВА С МОРТАНУСОМ" << endl;
    cout << " Привет, путник!Присядь и расскажи о себе." << endl; 
    cout << "==========================================";
}

void ShowMainMenu() {
    cout << "\n============ ГЛАВНОЕ МЕНЮ ============" << endl;
    cout << "1. Создать нового героя" << endl;
    cout << "2. Загрузить игру" << endl;
    cout << "3. Показать статус героя" << endl;
    cout << "4. Отправиться в путешествие" << endl;
    cout << "5. Посмотреть инвентарь" << endl;
    cout << "6. Сохранить игру" << endl;
    cout << "7. Выход" << endl;
    cout << "====================================" << endl;
    cout << "Выберите действие: ";
}

int GetChoice(int min, int max) {
    int choice;
    while (true) {
        cin >> choice;
        if (cin.fail() || choice < min || choice > max) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Неверный ввод. Введите число от " << min << " до " << max << ": ";
        }
        else {
            return choice;
        }
    }
}