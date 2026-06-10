#include "tree.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

TrieNode::TrieNode(char c) : ch(c), isEnd(false) {
  for (int i = 0; i < 26; i++)
    children[i] = nullptr;
}

int charIndex(char c) {
  c = (char)tolower((unsigned char)c);
  if (c >= 'a' && c <= 'z')
    return c - 'a';
  return ((unsigned char)c) % 26;
}

void showMenu() {
  cout << "\n=== МЕНЮ (Префіксне дерево) ===\n"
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

void insertNote(TrieNode *root, const Note &note) {
  TrieNode *current = root;
  for (char c : note.lastName) {
    int idx = charIndex(c);
    if (!current->children[idx]) {
      current->children[idx] = new TrieNode(c);
    }
    current = current->children[idx];
  }
  current->isEnd = true;
  current->records.push_back(note);
  cout << "Запис додано.\n";
}

static bool deleteHelper(TrieNode *node, const string &key, int depth,
                         const string &firstName) {
  if (!node)
    return false;

  if (depth == (int)key.size()) {
    if (node->isEnd) {
      auto &recs = node->records;
      auto it = find_if(recs.begin(), recs.end(), [&](const Note &n) {
        return n.firstName == firstName;
      });
      if (it != recs.end()) {
        recs.erase(it);
        cout << "Запис видалено.\n";
      } else {
        cout << "Запис з таким ім'ям не знайдено.\n";
      }
      if (recs.empty())
        node->isEnd = false;
    }
    for (int i = 0; i < 26; i++)
      if (node->children[i])
        return false;
    return !node->isEnd;
  }

  int idx = charIndex(key[depth]);
  if (deleteHelper(node->children[idx], key, depth + 1, firstName)) {
    delete node->children[idx];
    node->children[idx] = nullptr;
    for (int i = 0; i < 26; i++)
      if (node->children[i])
        return false;
    return !node->isEnd;
  }
  return false;
}

bool deleteNote(TrieNode *root, const string &lastName,
                const string &firstName) {
  return deleteHelper(root, lastName, 0, firstName);
}

void collectAll(TrieNode *node, vector<Note> &out) {
  if (!node)
    return;
  if (node->isEnd) {
    for (const Note &n : node->records)
      out.push_back(n);
  }
  for (int i = 0; i < 26; i++)
    collectAll(node->children[i], out);
}

void printAll(TrieNode *root) {
  vector<Note> all;
  collectAll(root, all);
  if (all.empty()) {
    cout << "Список порожній.\n";
    return;
  }
  cout << "\n--- Всі записи ---\n";
  for (const Note &n : all) {
    cout << n.lastName << " " << n.firstName << " | Тел: " << n.phone
         << " | Дата: " << n.birthday.day << "." << n.birthday.month << "."
         << n.birthday.year << "\n";
  }
}

void findByMonth(TrieNode *root, int month) {
  vector<Note> all;
  collectAll(root, all);
  bool found = false;
  for (const Note &n : all) {
    if (n.birthday.month == month) {
      cout << n.lastName << " " << n.firstName << " | Тел: " << n.phone
           << " | Дата: " << n.birthday.day << "." << n.birthday.month << "."
           << n.birthday.year << "\n";
      found = true;
    }
  }
  if (!found)
    cout << "Людей, що народилися у місяці " << month << ", не знайдено.\n";
}

void destroyTrie(TrieNode *node) {
  if (!node)
    return;
  for (int i = 0; i < 26; i++)
    destroyTrie(node->children[i]);
  delete node;
}

void saveToFile(TrieNode *root, const string &filename) {
  vector<Note> all;
  collectAll(root, all);
  ofstream out(filename);
  if (!out) {
    cout << "Помилка відкриття файлу!\n";
    return;
  }
  for (const Note &n : all) {
    out << n.lastName << " " << n.firstName << " " << n.phone << " "
        << n.birthday.day << " " << n.birthday.month << " " << n.birthday.year
        << "\n";
  }
  out.close();
  cout << "Дані збережено у \"" << filename << "\".\n";
}

void loadFromFile(TrieNode *root, const string &filename) {
  for (int i = 0; i < 26; i++) {
    destroyTrie(root->children[i]);
    root->children[i] = nullptr;
  }
  ifstream in(filename);
  if (!in) {
    cout << "Файл не знайдено!\n";
    return;
  }
  Note n;
  while (in >> n.lastName >> n.firstName >> n.phone >> n.birthday.day >>
         n.birthday.month >> n.birthday.year) {
    insertNote(root, n);
  }
  in.close();
  cout << "Дані завантажено з \"" << filename << "\".\n";
}