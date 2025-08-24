#include "../s21_list.h"

#include <gtest/gtest.h>

#include <list>
#include <string>

TEST(S21ListTest, DefaultConstructor) {
  std::list<int> std_empty;
  s21::list<int> s21_empty;

  EXPECT_EQ(std_empty.size(), s21_empty.size());
  EXPECT_EQ(std_empty.empty(), s21_empty.empty());
}

TEST(S21ListTest, SizeConstructor) {
  std::list<int> std_list(5);
  s21::list<int> s21_list(5);

  EXPECT_EQ(std_list.size(), s21_list.size());
  EXPECT_FALSE(s21_list.empty());
}

TEST(S21ListTest, InitializerListConstructor) {
  std::list<int> std_list = {1, 2, 3, 4, 5};
  s21::list<int> s21_list = {1, 2, 3, 4, 5};

  EXPECT_EQ(std_list.size(), s21_list.size());

  auto std_it = std_list.begin();
  auto s21_it = s21_list.begin();
  while (std_it != std_list.end() && s21_it != s21_list.end()) {
    EXPECT_EQ(*std_it, *s21_it);
    ++std_it;
    ++s21_it;
  }
}

TEST(S21ListTest, CopyConstructor) {
  s21::list<int> original = {1, 2, 3, 4, 5};
  s21::list<int> copy(original);

  EXPECT_EQ(original.size(), copy.size());

  auto orig_it = original.begin();
  auto copy_it = copy.begin();
  while (orig_it != original.end() && copy_it != copy.end()) {
    EXPECT_EQ(*orig_it, *copy_it);
    ++orig_it;
    ++copy_it;
  }
}

TEST(S21ListTest, MoveConstructor) {
  s21::list<int> original = {1, 2, 3, 4, 5};
  size_t original_size = original.size();

  s21::list<int> moved(std::move(original));

  EXPECT_EQ(moved.size(), original_size);
  EXPECT_EQ(original.size(), 0);
  EXPECT_TRUE(original.empty());
}

TEST(S21ListTest, MoveAssignment) {
  s21::list<int> original = {1, 2, 3, 4, 5};
  s21::list<int> target;

  target = std::move(original);

  EXPECT_EQ(target.size(), 5);
  EXPECT_EQ(original.size(), 0);
  EXPECT_TRUE(original.empty());
}

TEST(S21ListTest, FrontBackAccess) {
  s21::list<int> s21_list = {1, 2, 3, 4, 5};
  std::list<int> std_list = {1, 2, 3, 4, 5};

  EXPECT_EQ(std_list.front(), s21_list.front());
  EXPECT_EQ(std_list.back(), s21_list.back());
}

TEST(S21ListTest, Iterators) {
  s21::list<int> s21_list = {1, 2, 3, 4, 5};
  std::list<int> std_list = {1, 2, 3, 4, 5};

  auto std_it = std_list.begin();
  auto s21_it = s21_list.begin();

  while (std_it != std_list.end() && s21_it != s21_list.end()) {
    EXPECT_EQ(*std_it, *s21_it);
    ++std_it;
    ++s21_it;
  }

  EXPECT_EQ(s21_it, s21_list.end());
}

TEST(S21ListTest, Empty) {
  std::list<int> std_empty;
  s21::list<int> s21_empty;
  s21::list<int> s21_non_empty = {1, 2, 3};

  EXPECT_TRUE(std_empty.empty());
  EXPECT_TRUE(s21_empty.empty());
  EXPECT_FALSE(s21_non_empty.empty());
}

TEST(S21ListTest, Size) {
  std::list<int> std_empty;
  s21::list<int> s21_empty;
  s21::list<int> s21_list = {1, 2, 3, 4, 5};

  EXPECT_EQ(std_empty.size(), s21_empty.size());
  EXPECT_EQ(5, s21_list.size());
}

TEST(S21ListTest, MaxSize) {
  s21::list<int> s21_list;
  std::list<int> std_list;

  EXPECT_GE(s21_list.max_size(), std_list.max_size());
}

TEST(S21ListTest, Clear) {
  s21::list<int> s21_list = {1, 2, 3, 4, 5};
  s21_list.clear();
  EXPECT_TRUE(s21_list.empty());
  EXPECT_EQ(s21_list.size(), 0);
}

TEST(S21ListTest, Insert) {
  s21::list<int> s21_list = {1, 2, 3, 4, 5};
  std::list<int> std_list = {1, 2, 3, 4, 5};

  auto std_pos = std_list.begin();
  ++std_pos;
  auto s21_pos = s21_list.begin();
  ++s21_pos;

  auto std_result = std_list.insert(std_pos, 99);
  auto s21_result = s21_list.insert(s21_pos, 99);

  EXPECT_EQ(*std_result, *s21_result);
  EXPECT_EQ(std_list.size(), s21_list.size());

  auto std_it = std_list.begin();
  auto s21_it = s21_list.begin();
  while (std_it != std_list.end() && s21_it != s21_list.end()) {
    EXPECT_EQ(*std_it, *s21_it);
    ++std_it;
    ++s21_it;
  }
}

TEST(S21ListTest, InsertAtEnd) {
  s21::list<int> s21_list = {1, 2, 3, 4, 5};
  std::list<int> std_list = {1, 2, 3, 4, 5};

  auto std_result = std_list.insert(std_list.end(), 99);
  auto s21_result = s21_list.insert(s21_list.end(), 99);

  EXPECT_EQ(*std_result, *s21_result);
  EXPECT_EQ(std_list.back(), s21_list.back());
}

TEST(S21ListTest, Erase) {
  s21::list<int> s21_list = {1, 2, 3, 4, 5};
  std::list<int> std_list = {1, 2, 3, 4, 5};

  auto std_pos = std_list.begin();
  ++std_pos;
  auto s21_pos = s21_list.begin();
  ++s21_pos;

  std_list.erase(std_pos);
  s21_list.erase(s21_pos);

  EXPECT_EQ(std_list.size(), s21_list.size());

  auto std_it = std_list.begin();
  auto s21_it = s21_list.begin();
  while (std_it != std_list.end() && s21_it != s21_list.end()) {
    EXPECT_EQ(*std_it, *s21_it);
    ++std_it;
    ++s21_it;
  }
}

TEST(S21ListTest, EraseBegin) {
  s21::list<int> s21_list = {1, 2, 3, 4, 5};
  std::list<int> std_list = {1, 2, 3, 4, 5};

  std_list.erase(std_list.begin());
  s21_list.erase(s21_list.begin());

  EXPECT_EQ(std_list.front(), s21_list.front());
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(S21ListTest, EraseEnd) {
  s21::list<int> s21_list = {1, 2, 3, 4, 5};
  std::list<int> std_list = {1, 2, 3, 4, 5};

  auto std_pos = --std_list.end();
  auto s21_pos = --s21_list.end();

  std_list.erase(std_pos);
  s21_list.erase(s21_pos);

  EXPECT_EQ(std_list.back(), s21_list.back());
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(S21ListTest, PushBack) {
  s21::list<int> s21_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  std_list.push_back(99);
  s21_list.push_back(99);

  EXPECT_EQ(std_list.back(), s21_list.back());
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(S21ListTest, PopBack) {
  s21::list<int> s21_list = {1, 2, 3, 4, 5};
  std::list<int> std_list = {1, 2, 3, 4, 5};

  std_list.pop_back();
  s21_list.pop_back();

  EXPECT_EQ(std_list.back(), s21_list.back());
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(S21ListTest, PushFront) {
  s21::list<int> s21_list = {1, 2, 3};
  std::list<int> std_list = {1, 2, 3};

  std_list.push_front(99);
  s21_list.push_front(99);

  EXPECT_EQ(std_list.front(), s21_list.front());
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(S21ListTest, PopFront) {
  s21::list<int> s21_list = {1, 2, 3, 4, 5};
  std::list<int> std_list = {1, 2, 3, 4, 5};

  std_list.pop_front();
  s21_list.pop_front();

  EXPECT_EQ(std_list.front(), s21_list.front());
  EXPECT_EQ(std_list.size(), s21_list.size());
}

TEST(S21ListTest, Swap) {
  s21::list<int> list1 = {1, 2, 3};
  s21::list<int> list2 = {4, 5, 6, 7};

  size_t size1 = list1.size();
  size_t size2 = list2.size();

  list1.swap(list2);

  EXPECT_EQ(list1.size(), size2);
  EXPECT_EQ(list2.size(), size1);
  EXPECT_EQ(list1.front(), 4);
  EXPECT_EQ(list2.front(), 1);
}

TEST(S21ListTest, Merge) {
  s21::list<int> list1 = {1, 3, 5};
  s21::list<int> list2 = {2, 4, 6};
  std::list<int> std_list1 = {1, 3, 5};
  std::list<int> std_list2 = {2, 4, 6};

  list1.merge(list2);
  std_list1.merge(std_list2);

  EXPECT_EQ(list1.size(), std_list1.size());
  EXPECT_TRUE(list2.empty());

  auto std_it = std_list1.begin();
  auto s21_it = list1.begin();
  while (std_it != std_list1.end() && s21_it != list1.end()) {
    EXPECT_EQ(*std_it, *s21_it);
    ++std_it;
    ++s21_it;
  }
}

TEST(S21ListTest, MergeEmpty) {
  s21::list<int> list1 = {1, 2, 3};
  s21::list<int> list2;

  size_t original_size = list1.size();
  list1.merge(list2);

  EXPECT_EQ(list1.size(), original_size);
  EXPECT_TRUE(list2.empty());
}

TEST(S21ListTest, Splice) {
  s21::list<int> list1 = {1, 2, 3};
  s21::list<int> list2 = {4, 5, 6};
  std::list<int> std_list1 = {1, 2, 3};
  std::list<int> std_list2 = {4, 5, 6};

  auto s21_pos = ++list1.begin();
  auto std_pos = ++std_list1.begin();

  list1.splice(s21_pos, list2);
  std_list1.splice(std_pos, std_list2);

  EXPECT_EQ(list1.size(), std_list1.size());
  EXPECT_TRUE(list2.empty());

  auto std_it = std_list1.begin();
  auto s21_it = list1.begin();
  while (std_it != std_list1.end() && s21_it != list1.end()) {
    EXPECT_EQ(*std_it, *s21_it);
    ++std_it;
    ++s21_it;
  }
}

TEST(S21ListTest, Reverse) {
  s21::list<int> s21_list = {1, 2, 3, 4, 5};
  std::list<int> std_list = {1, 2, 3, 4, 5};

  std_list.reverse();
  s21_list.reverse();

  EXPECT_EQ(std_list.size(), s21_list.size());

  auto std_it = std_list.begin();
  auto s21_it = s21_list.begin();
  while (std_it != std_list.end() && s21_it != s21_list.end()) {
    EXPECT_EQ(*std_it, *s21_it);
    ++std_it;
    ++s21_it;
  }
}

TEST(S21ListTest, ReverseEmpty) {
  s21::list<int> empty_list;
  empty_list.reverse();
  EXPECT_TRUE(empty_list.empty());
}

TEST(S21ListTest, Unique) {
  s21::list<int> list_with_duplicates = {1, 1, 2, 3, 3, 3, 4, 5, 5};
  std::list<int> std_list_with_duplicates = {1, 1, 2, 3, 3, 3, 4, 5, 5};

  list_with_duplicates.unique();
  std_list_with_duplicates.unique();

  EXPECT_EQ(list_with_duplicates.size(), std_list_with_duplicates.size());

  auto std_it = std_list_with_duplicates.begin();
  auto s21_it = list_with_duplicates.begin();
  while (std_it != std_list_with_duplicates.end() &&
         s21_it != list_with_duplicates.end()) {
    EXPECT_EQ(*std_it, *s21_it);
    ++std_it;
    ++s21_it;
  }
}

TEST(S21ListTest, Sort) {
  s21::list<int> unsorted = {5, 3, 1, 4, 2};
  std::list<int> std_unsorted = {5, 3, 1, 4, 2};

  unsorted.sort();
  std_unsorted.sort();

  EXPECT_EQ(unsorted.size(), std_unsorted.size());

  auto std_it = std_unsorted.begin();
  auto s21_it = unsorted.begin();
  while (std_it != std_unsorted.end() && s21_it != unsorted.end()) {
    EXPECT_EQ(*std_it, *s21_it);
    ++std_it;
    ++s21_it;
  }
}

TEST(S21ListTest, SortEmpty) {
  s21::list<int> empty_list;
  empty_list.sort();
  EXPECT_TRUE(empty_list.empty());
}

TEST(S21ListTest, SortSingleElement) {
  s21::list<int> single_list = {42};
  single_list.sort();

  EXPECT_EQ(single_list.size(), 1);
  EXPECT_EQ(single_list.front(), 42);
}

TEST(S21ListTest, InsertMany) {
  s21::list<int> list = {1, 2, 3};
  auto pos = ++list.begin();

  list.insert_many(pos, 4, 5, 6);

  EXPECT_EQ(list.size(), 6);

  auto it = list.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 4);
  ++it;
  EXPECT_EQ(*it, 5);
  ++it;
  EXPECT_EQ(*it, 6);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
}

TEST(S21ListTest, InsertManyBack) {
  s21::list<int> list = {1, 2, 3};

  list.insert_many_back(4, 5, 6);

  EXPECT_EQ(list.size(), 6);
  EXPECT_EQ(list.back(), 6);

  auto it = list.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 4);
  ++it;
  EXPECT_EQ(*it, 5);
  ++it;
  EXPECT_EQ(*it, 6);
}

TEST(S21ListTest, InsertManyFront) {
  s21::list<int> list = {4, 5, 6};

  list.insert_many_front(1, 2, 3);

  EXPECT_EQ(list.size(), 6);
  EXPECT_EQ(list.front(), 1);

  auto it = list.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 4);
  ++it;
  EXPECT_EQ(*it, 5);
  ++it;
  EXPECT_EQ(*it, 6);
}

TEST(S21ListTest, StringOperations) {
  s21::list<std::string> s21_list = {"hello", "world"};
  std::list<std::string> std_list = {"hello", "world"};

  s21_list.push_back("test");
  std_list.push_back("test");

  s21_list.push_front("first");
  std_list.push_front("first");

  EXPECT_EQ(s21_list.size(), std_list.size());
  EXPECT_EQ(s21_list.front(), std_list.front());
  EXPECT_EQ(s21_list.back(), std_list.back());
}

TEST(S21ListTest, LargeList) {
  const int size = 10000;
  s21::list<int> large_list;
  std::list<int> std_large_list;

  for (int i = 0; i < size; ++i) {
    large_list.push_back(i);
    std_large_list.push_back(i);
  }

  EXPECT_EQ(large_list.size(), std_large_list.size());
  EXPECT_EQ(large_list.front(), std_large_list.front());
  EXPECT_EQ(large_list.back(), std_large_list.back());
}

TEST(S21ListTest, MoveToEmpty) {
  s21::list<int> empty;
  s21::list<int> full = {1, 2, 3};

  empty = std::move(full);

  EXPECT_EQ(empty.size(), 3);
  EXPECT_TRUE(full.empty());
}

TEST(S21ListTest, IteratorIncrementDecrement) {
  s21::list<int> list = {1, 2, 3, 4, 5};
  auto it = list.begin();
  auto original = *it;

  ++it;
  --it;

  EXPECT_EQ(*it, original);
}

TEST(S21ListTest, EdgeCaseEmptyOperations) {
  s21::list<int> empty;

  EXPECT_NO_THROW(empty.pop_back());
  EXPECT_NO_THROW(empty.pop_front());
  EXPECT_NO_THROW(empty.erase(empty.begin()));

  empty.clear();
  EXPECT_TRUE(empty.empty());
}

TEST(S21ListTest, InsertAtInvalidPosition) {
  std::list<int> list = {1, 2, 3};
  std::list<int> empty;

  auto invalid_it = empty.begin();
  list.insert(invalid_it, 99);

  EXPECT_EQ(list.size(), 4);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
