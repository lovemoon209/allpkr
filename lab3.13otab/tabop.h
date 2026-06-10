#ifndef NOTE_OPEN_HASH_H
#define NOTE_OPEN_HASH_H

#include <string>

struct Date {
  int day;
  int month;
  int year;
};

struct Note {
  std::string lastName;
  std::string firstName;
  std::string phone;
  Date birthday;
};

struct ChainNode {
  Note data;
  ChainNode *next;

  ChainNode(const Note &n) : data(n), next(nullptr) {}
};

struct OpenHashTable {
  static const int CAPACITY = 53; // просте число
  ChainNode *buckets[CAPACITY];
  int size;

  OpenHashTable();
};

void showMenu();
int getValidatedInt(const std::string &message);
Note inputNote();

int hashFunction(const std::string &key, int capacity);

void insertNote(OpenHashTable &table, const Note &note);
bool deleteNote(OpenHashTable &table, const std::string &lastName,
                const std::string &firstName);
void printAll(const OpenHashTable &table);
void findByMonth(const OpenHashTable &table, int month);

// Файл
void saveToFile(const OpenHashTable &table, const std::string &filename);
void loadFromFile(OpenHashTable &table, const std::string &filename);
void clearTable(OpenHashTable &table);

#endif // NOTE_OPEN_HASH_H