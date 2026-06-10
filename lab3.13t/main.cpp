#include "tree.h"
#include <iostream>
#include <string>

using namespace std;

int main() {
  TrieNode *root = new TrieNode('\0');
  int choice;
  string filename;

  do {
    showMenu();
    choice = getValidatedInt("Ваш вибір: ");

    switch (choice) {
    case 1:
      insertNote(root, inputNote());
      break;
    case 2: {
      string ln, fn;
      cout << "Введіть прізвище: ";
      cin >> ln;
      cout << "Введіть ім'я: ";
      cin >> fn;
      deleteNote(root, ln, fn);
      break;
    }
    case 3:
      printAll(root);
      break;
    case 4: {
      int m = getValidatedInt("Введіть номер місяця (1-12): ");
      findByMonth(root, m);
      break;
    }
    case 5:
      cout << "Ім'я файлу для збереження: ";
      cin >> filename;
      saveToFile(root, filename);
      break;
    case 6:
      cout << "Ім'я файлу для завантаження: ";
      cin >> filename;
      loadFromFile(root, filename);
      break;
    case 0:
      destroyTrie(root);
      root = nullptr;
      cout << "Вихід...\n";
      break;
    default:
      cout << "Помилка: невірний пункт меню.\n";
    }
  } while (choice != 0);

  return 0;
}