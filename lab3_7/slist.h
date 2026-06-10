#pragma once

#include <istream>
#include <string>

struct Node {
  int data;
  Node *next;
};

Node *createNode(int value);
void append(Node *&head, int value);
bool contains(Node *head, int value);
void printList(const std::string &title, Node *head);
void clearList(Node *&head);

bool readListFromKeyboard(Node *&head);
bool readListFromStream(std::istream &input, Node *&head);
bool readListsFromFile(const std::string &fileName, Node *&first, Node *&second);

Node *buildUnion(Node *first, Node *second);
Node *buildIntersection(Node *first, Node *second);
Node *buildDifference(Node *first, Node *second);
