#include "tablclo.h"
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

int hashFunction(const string &key, int capacity) {
  long long hash = 0;
  for (unsigned char c : key)
    hash = (hash * 31 + c) % capacity;
  return (int)hash;
}

void showMenu() {
  cout << "\n=== МЕНЮ (Закрита хеш-таблиця) ===\n"
       << "1. Додати запис\n"
       << "2. Видалити запис (за прізвищем та ім'ям)\n"
       << "3. Переглянути всі записи\n"
       << "4. Пошук за місяцем народження\n"
       << "5. Зберегти у файл\n"
       << "6. Завантажити з файлу\n"
       << "0. Вихід\n";
}

int getValidatedInt(const string &message) {
  int value;
  while (true) {
    cout << message;
    if (cin >> value)
      return value;
    cout << "Помилка! Введіть ціле число.\n";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
  }
}

Note inputNote() {
  Note n;
  cout << "Прізвище: ";
  cin >> n.lastName;
  cout << "Ім'я: ";
  cin >> n.firstName;
  cout << "Телефон: ";
  cin >> n.phone;
  n.birthday.day = getValidatedInt("День народження: ");
  n.birthday.month = getValidatedInt("Місяць народження (1-12): ");
  n.birthday.year = getValidatedInt("Рік народження: ");
  return n;
}

bool insertNote(ClosedHashTable &table, const Note &note) {
  if (table.size >= ClosedHashTable::CAPACITY) {
    cout << "Таблиця заповнена!\n";
    return false;
  }
  int idx = hashFunction(note.lastName, ClosedHashTable::CAPACITY);
  int start = idx;
  do {
    if (table.cells[idx].state != CellState::OCCUPIED) {
      table.cells[idx].data = note;
      table.cells[idx].state = CellState::OCCUPIED;
      table.size++;
      cout << "Запис додано (індекс " << idx << ").\n";
      return true;
    }
    idx = (idx + 1) % ClosedHashTable::CAPACITY;
  } while (idx != start);

  cout << "Таблиця заповнена!\n";
  return false;
}

bool deleteNote(ClosedHashTable &table, const string &lastName,
                const string &firstName) {
  int idx = hashFunction(lastName, ClosedHashTable::CAPACITY);
  int start = idx;
  do {
    if (table.cells[idx].state == CellState::EMPTY)
      break;
    if (table.cells[idx].state == CellState::OCCUPIED &&
        table.cells[idx].data.lastName == lastName &&
        table.cells[idx].data.firstName == firstName) {
      table.cells[idx].state = CellState::DELETED;
      table.size--;
      cout << "Запис видалено.\n";
      return true;
    }
    idx = (idx + 1) % ClosedHashTable::CAPACITY;
  } while (idx != start);

  cout << "Запис не знайдено.\n";
  return false;
}

void printAll(const ClosedHashTable &table) {
  bool any = false;
  cout << "\n--- Всі записи ---\n";
  for (int i = 0; i < ClosedHashTable::CAPACITY; i++) {
    if (table.cells[i].state == CellState::OCCUPIED) {
      const Note &n = table.cells[i].data;
      cout << "[" << i << "] " << n.lastName << " " << n.firstName
           << " | Тел: " << n.phone << " | Дата: " << n.birthday.day << "."
           << n.birthday.month << "." << n.birthday.year << "\n";
      any = true;
    }
  }
  if (!any)
    cout << "Список порожній.\n";
}

void findByMonth(const ClosedHashTable &table, int month) {
  bool found = false;
  for (int i = 0; i < ClosedHashTable::CAPACITY; i++) {
    if (table.cells[i].state == CellState::OCCUPIED &&
        table.cells[i].data.birthday.month == month) {
      const Note &n = table.cells[i].data;
      cout << n.lastName << " " << n.firstName << " | Тел: " << n.phone
           << " | Дата: " << n.birthday.day << "." << n.birthday.month << "."
           << n.birthday.year << "\n";
      found = true;
    }
  }
  if (!found)
    cout << "Людей, що народилися у місяці " << month << ", не знайдено.\n";
}

void clearTable(ClosedHashTable &table) {
  for (int i = 0; i < ClosedHashTable::CAPACITY; i++)
    table.cells[i].state = CellState::EMPTY;
  table.size = 0;
}

void saveToFile(const ClosedHashTable &table, const string &filename) {
  ofstream out(filename);
  if (!out) {
    cout << "Помилка відкриття файлу!\n";
    return;
  }
  for (int i = 0; i < ClosedHashTable::CAPACITY; i++) {
    if (table.cells[i].state == CellState::OCCUPIED) {
      const Note &n = table.cells[i].data;
      out << n.lastName << " " << n.firstName << " " << n.phone << " "
          << n.birthday.day << " " << n.birthday.month << " " << n.birthday.year
          << "\n";
    }
  }
  out.close();
  cout << "Дані збережено у \"" << filename << "\".\n";
}

void loadFromFile(ClosedHashTable &table, const string &filename) {
  clearTable(table);
  ifstream in(filename);
  if (!in) {
    cout << "Файл не знайдено!\n";
    return;
  }
  Note n;
  while (in >> n.lastName >> n.firstName >> n.phone >> n.birthday.day >>
         n.birthday.month >> n.birthday.year) {
    insertNote(table, n);
  }
  in.close();
  cout << "Дані завантажено з \"" << filename << "\".\n";
}