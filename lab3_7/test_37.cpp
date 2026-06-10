#include "slist.h"
#include <gtest/gtest.h>

// Допоміжна функція для створення списку з масиву
void setupList(Node *&head, const std::vector<int> &values) {
  clearList(head);
  for (int v : values) {
    append(head, v);
  }
}

// Тест функції buildUnion (Об'єднання)
TEST(SListLogic, UnionTest) {
  Node *list1 = nullptr, *list2 = nullptr;
  setupList(list1, {1, 2, 3});
  setupList(list2, {3, 4, 5});

  Node *result = buildUnion(list1, list2);

  // Очікуємо: 1, 2, 3, 4, 5 (без дублікатів)
  EXPECT_TRUE(contains(result, 1));
  EXPECT_TRUE(contains(result, 3));
  EXPECT_TRUE(contains(result, 5));

  clearList(list1);
  clearList(list2);
  clearList(result);
}

// Тест функції buildIntersection (Перетин)
TEST(SListLogic, IntersectionTest) {
  Node *list1 = nullptr, *list2 = nullptr;
  setupList(list1, {1, 2, 3, 4});
  setupList(list2, {3, 4, 5, 6});

  Node *result = buildIntersection(list1, list2);

  // Очікуємо лише спільні елементи: 3, 4
  EXPECT_TRUE(contains(result, 3));
  EXPECT_TRUE(contains(result, 4));
  EXPECT_FALSE(contains(result, 1));
  EXPECT_FALSE(contains(result, 5));

  clearList(list1);
  clearList(list2);
  clearList(result);
}

// Тест функції buildDifference (Різниця A \ B)
TEST(SListLogic, DifferenceTest) {
  Node *list1 = nullptr, *list2 = nullptr;
  setupList(list1, {1, 2, 3});
  setupList(list2, {2, 3, 4});

  Node *result = buildDifference(list1, list2);

  // Очікуємо елементи, що є в A, але немає в B: {1}
  EXPECT_TRUE(contains(result, 1));
  EXPECT_FALSE(contains(result, 2));
  EXPECT_FALSE(contains(result, 4));

  clearList(list1);
  clearList(list2);
  clearList(result);
}

// Тест на порожні списки
TEST(SListLogic, EmptyListTest) {
  Node *list1 = nullptr, *list2 = nullptr;
  setupList(list2, {1, 2});

  Node *result = buildIntersection(list1, list2);
  EXPECT_EQ(result, nullptr); // Перетин з порожнім списком має бути порожнім

  clearList(list2);
}
