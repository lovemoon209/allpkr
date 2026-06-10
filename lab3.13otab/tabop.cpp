#include "tabop.h"
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

OpenHashTable::OpenHashTable() : size(0) {
  for (int i = 0; i < CAPACITY; i++)
    buckets[i] = nullptr;
}

int hashFunction(const string &key, int capacity) {
  long long hash = 0;
  for (unsigned char c : key)
    hash = (hash * 31 + c) % capacity;
  return (int)hash;
}

void showMenu() {
  cout << "\n=== МЕНЮ (Відкрита хеш-таблиця / ланцюжки) ===\n"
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

void insertNote(OpenHashTable &table, const Note &note) {
  int idx = hashFunction(note.lastName, OpenHashTable::CAPACITY);
  ChainNode *newNode = new ChainNode(note);
  newNode->next = table.buckets[idx];
  table.buckets[idx] = newNode;
  table.size++;
  cout << "Запис додано (кошик " << idx << ").\n";
}

bool deleteNote(OpenHashTable &table, const string &lastName,
                const string &firstName) {
  int idx = hashFunction(lastName, OpenHashTable::CAPACITY);
  ChainNode *curr = table.buckets[idx];
  ChainNode *prev = nullptr;

  while (curr) {
    if (curr->data.lastName == lastName && curr->data.firstName == firstName) {
      if (prev)
        prev->next = curr->next;
      else
        table.buckets[idx] = curr->next;
      delete curr;
      table.size--;
      cout << "Запис видалено.\n";
      return true;
    }
    prev = curr;
    curr = curr->next;
  }
  cout << "Запис не знайдено.\n";
  return false;
}

void printAll(const OpenHashTable &table) {
  bool any = false;
  cout << "\n--- Всі записи ---\n";
  for (int i = 0; i < OpenHashTable::CAPACITY; i++) {
    ChainNode *curr = table.buckets[i];
    while (curr) {
      const Note &n = curr->data;
      cout << "[bucket " << i << "] " << n.lastName << " " << n.firstName
           << " | Тел: " << n.phone << " | Дата: " << n.birthday.day << "."
           << n.birthday.month << "." << n.birthday.year << "\n";
      curr = curr->next;
      any = true;
    }
  }
  if (!any)
    cout << "Список порожній.\n";
}

void findByMonth(const OpenHashTable &table, int month) {
  bool found = false;
  for (int i = 0; i < OpenHashTable::CAPACITY; i++) {
    ChainNode *curr = table.buckets[i];
    while (curr) {
      if (curr->data.birthday.month == month) {
        const Note &n = curr->data;
        cout << n.lastName << " " << n.firstName << " | Тел: " << n.phone
             << " | Дата: " << n.birthday.day << "." << n.birthday.month << "."
             << n.birthday.year << "\n";
        found = true;
      }
      curr = curr->next;
    }
  }
  if (!found)
    cout << "Людей, що народилися у місяці " << month << ", не знайдено.\n";
}

void clearTable(OpenHashTable &table) {
  for (int i = 0; i < OpenHashTable::CAPACITY; i++) {
    ChainNode *curr = table.buckets[i];
    while (curr) {
      ChainNode *tmp = curr;
      curr = curr->next;
      delete tmp;
    }
    table.buckets[i] = nullptr;
  }
  table.size = 0;
}

void saveToFile(const OpenHashTable &table, const string &filename) {
  ofstream out(filename);
  if (!out) {
    cout << "Помилка відкриття файлу!\n";
    return;
  }
  for (int i = 0; i < OpenHashTable::CAPACITY; i++) {
    ChainNode *curr = table.buckets[i];
    while (curr) {
      const Note &n = curr->data;
      out << n.lastName << " " << n.firstName << " " << n.phone << " "
          << n.birthday.day << " " << n.birthday.month << " " << n.birthday.year
          << "\n";
      curr = curr->next;
    }
  }
  out.close();
  cout << "Дані збережено у \"" << filename << "\".\n";
}

void loadFromFile(OpenHashTable &table, const string &filename) {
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