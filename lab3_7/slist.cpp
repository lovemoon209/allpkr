#include "slist.h"

#include <fstream>
#include <iostream>

using namespace std;

Node *createNode(int value) {
  Node *newNode = new Node;
  newNode->data = value;
  newNode->next = nullptr;
  return newNode;
}

void append(Node *&head, int value) {
  Node *newNode = createNode(value);
  if (head == nullptr) {
    head = newNode;
    return;
  }

  Node *current = head;
  while (current->next != nullptr) {
    current = current->next;
  }
  current->next = newNode;
}

bool contains(Node *head, int value) {
  Node *current = head;
  while (current != nullptr) {
    if (current->data == value) {
      return true;
    }
    current = current->next;
  }
  return false;
}

void printList(const string &title, Node *head) {
  cout << title;
  if (head == nullptr) {
    cout << "(empty)" << endl;
    return;
  }

  Node *current = head;
  while (current != nullptr) {
    cout << current->data;
    if (current->next != nullptr) {
      cout << "  -  ";
    }
    current = current->next;
  }
  cout << endl;
}

void clearList(Node *&head) {
  Node *current = head;
  while (current != nullptr) {
    Node *nextNode = current->next;
    delete current;
    current = nextNode;
  }
  head = nullptr;
}

bool readListFromStream(istream &input, Node *&head) {
  int count;
  if (!(input >> count) || count < 0) {
    return false;
  }

  clearList(head);

  for (int i = 0; i < count; ++i) {
    int value;
    if (!(input >> value)) {
      clearList(head);
      return false;
    }
    append(head, value);
  }
  return true;
}

bool readListFromKeyboard(Node *&head) {
  cout << "Enter number of elements and then the elements themselves:" << endl;
  return readListFromStream(cin, head);
}

bool readListsFromFile(const string &fileName, Node *&first, Node *&second) {
  ifstream input(fileName);
  if (!input.is_open()) {
    return false;
  }

  if (!readListFromStream(input, first)) {
    return false;
  }

  if (!readListFromStream(input, second)) {
    clearList(first);
    return false;
  }

  return true;
}

Node *buildUnion(Node *first, Node *second) {
  Node *result = nullptr;

  Node *current = first;
  while (current != nullptr) {
    if (!contains(result, current->data)) {
      append(result, current->data);
    }
    current = current->next;
  }

  current = second;
  while (current != nullptr) {
    if (!contains(result, current->data)) {
      append(result, current->data);
    }
    current = current->next;
  }

  return result;
}

Node *buildIntersection(Node *first, Node *second) {
  Node *result = nullptr;
  Node *current = first;

  while (current != nullptr) {
    if (contains(second, current->data) && !contains(result, current->data)) {
      append(result, current->data);
    }
    current = current->next;
  }

  return result;
}

Node *buildDifference(Node *first, Node *second) {
  Node *result = nullptr;
  Node *current = first;

  while (current != nullptr) {
    if (!contains(second, current->data) && !contains(result, current->data)) {
      append(result, current->data);
    }
    current = current->next;
  }

  return result;
}
