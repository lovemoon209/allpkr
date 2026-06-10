#include "tabop.h"
#include <iostream>
#include <string>

using namespace std;

int main() {
  OpenHashTable table;
  int choice;
  string filename;

  do {
    showMenu();
    choice = getValidatedInt("Ваш вибір: ");

    switch (choice) {
    case 1:
      insertNote(table, inputNote());
      break;
    case 2: {
      string ln, fn;
      cout << "Введіть прізвище: ";
      cin >> ln;
      cout << "Введіть ім'я: ";
      cin >> fn;
      deleteNote(table, ln, fn);
      break;
    }
    case 3:
      printAll(table);
      break;
    case 4: {
      int m = getValidatedInt("Введіть номер місяця (1-12): ");
      findByMonth(table, m);
      break;
    }
    case 5:
      cout << "Ім'я файлу для збереження: ";
      cin >> filename;
      saveToFile(table, filename);
      break;
    case 6:
      cout << "Ім'я файлу для завантаження: ";
      cin >> filename;
      loadFromFile(table, filename);
      break;
    case 0:
      clearTable(table);
      cout << "Вихід...\n";
      break;
    default:
      cout << "Помилка: невірний пункт меню.\n";
    }
  } while (choice != 0);

  return 0;
}