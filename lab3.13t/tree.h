#ifndef NOTE_TRIE_H
#define NOTE_TRIE_H

#include <string>
#include <vector>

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

struct TrieNode {
  char ch;
  bool isEnd;
  std::vector<Note> records;
  TrieNode *children[26];

  TrieNode(char c = '\0');
};

void showMenu();
int getValidatedInt(const std::string &message);
Note inputNote();

void insertNote(TrieNode *root, const Note &note);
bool deleteNote(TrieNode *root, const std::string &lastName,
                const std::string &firstName);
void printAll(TrieNode *root);
void findByMonth(TrieNode *root, int month);

void collectAll(TrieNode *node, std::vector<Note> &out);
void destroyTrie(TrieNode *node);
int charIndex(char c);

void saveToFile(TrieNode *root, const std::string &filename);
void loadFromFile(TrieNode *root, const std::string &filename);

#endif // NOTE_TRIE_H