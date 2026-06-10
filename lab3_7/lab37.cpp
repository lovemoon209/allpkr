#include "slist.h"

#include <iostream>

using namespace std;

int main() {
  Node *first = nullptr;
  Node *second = nullptr;
  Node *unionList = nullptr;
  Node *intersectionList = nullptr;
  Node *differenceFirstSecond = nullptr;
  Node *differenceSecondFirst = nullptr;

  int inputMode;
  cout << "Choose input method:" << endl;
  cout << "1 - keyboard" << endl;
  cout << "2 - file (input.txt)" << endl;
  cout << "Your choice: ";
  cin >> inputMode;

  bool isReadSuccessful = false;

  if (inputMode == 1) {
    cout << "First list" << endl;
    isReadSuccessful = readListFromKeyboard(first);
    if (isReadSuccessful) {
      cout << "Second list" << endl;
      isReadSuccessful = readListFromKeyboard(second);
      if (!isReadSuccessful) {
        clearList(first);
      }
    }
  } else if (inputMode == 2) {
    isReadSuccessful = readListsFromFile("input.txt", first, second);
  }

  if (!isReadSuccessful) {
    cout << "Input error." << endl;
    return 1;
  }

  printList("First list: ", first);
  printList("Second list: ", second);

  unionList = buildUnion(first, second);
  intersectionList = buildIntersection(first, second);
  differenceFirstSecond = buildDifference(first, second);
  differenceSecondFirst = buildDifference(second, first);

  printList("Union: ", unionList);
  printList("Intersection: ", intersectionList);
  printList("Difference A \\ B: ", differenceFirstSecond);
  printList("Difference B \\ A: ", differenceSecondFirst);

  clearList(first);
  clearList(second);
  clearList(unionList);
  clearList(intersectionList);
  clearList(differenceFirstSecond);
  clearList(differenceSecondFirst);
  return 0;
}
