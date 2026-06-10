#ifndef NOTE_CLOSED_HASH_H
#define NOTE_CLOSED_HASH_H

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

enum class CellState { EMPTY, OCCUPIED, DELETED };

struct HashCell {
  Note data;
  CellState state;

  HashCell() : state(CellState::EMPTY) {}
};

struct ClosedHashTable {
  static const int CAPACITY = 101;
  HashCell cells[CAPACITY];
  int size;

  ClosedHashTable() : size(0) {}
};

void showMenu();
int getValidatedInt(const std::string &message);
Note inputNote();

int hashFunction(const std::string &key, int capacity);

bool insertNote(ClosedHashTable &table, const Note &note);
bool deleteNote(ClosedHashTable &table, const std::string &lastName,
                const std::string &firstName);
void printAll(const ClosedHashTable &table);
void findByMonth(const ClosedHashTable &table, int month);

void saveToFile(const ClosedHashTable &table, const std::string &filename);
void loadFromFile(ClosedHashTable &table, const std::string &filename);
void clearTable(ClosedHashTable &table);

#endif // NOTE_CLOSED_HASH_H