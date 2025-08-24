#include "../s21_vector.h"

#include <gtest/gtest.h>

#include <vector>

class stdTestVector {
 public:
  std::vector<int> emptyVec;
  std::vector<int> vec{1, 2, 3, 4, 5, 6, 7};
  std::vector<int> vec2 = std::vector<int>(5);
};

class s21TestVector {
 public:
  s21::vector<int> emptyVec;
  s21::vector<int> vec{1, 2, 3, 4, 5, 6, 7};
  s21::vector<int> vec2 = s21::vector<int>(5);
};

stdTestVector stdVector;
s21TestVector s21Vector;

TEST(s21vectorTest, Test1) {
  int s21ErrorCodeEmpty = s21Vector.emptyVec.empty();
  int stdErrorCodeEmpty = stdVector.emptyVec.empty();

  int s21ErrorCodeEmpty2 = s21Vector.vec.empty();
  int stdErrorCodeEmpty2 = stdVector.emptyVec.empty();

  EXPECT_EQ(s21ErrorCodeEmpty, stdErrorCodeEmpty);
  EXPECT_NE(s21ErrorCodeEmpty2, stdErrorCodeEmpty2);
}

TEST(s21vectorTest, Test2) {
  int s21ErrorCodeSize = s21Vector.vec.size();
  int stdErrorCodeSize = stdVector.vec.size();

  EXPECT_EQ(s21ErrorCodeSize, stdErrorCodeSize);
}

TEST(s21vectorTest, Test3) {
  int s21ErrorCodeSize = s21Vector.vec.capacity();
  int stdErrorCodeSize = stdVector.vec.capacity();

  EXPECT_EQ(s21ErrorCodeSize, stdErrorCodeSize);
}

TEST(s21vectorTest, Test4) {
  int s21ErrorCodeSize = s21Vector.vec2.size();
  int stdErrorCodeSize = stdVector.vec2.size();

  EXPECT_EQ(s21ErrorCodeSize, stdErrorCodeSize);
}

TEST(s21vectorTest, Test5) {
  int s21ErrorCodeSize = s21Vector.vec2.capacity();
  int stdErrorCodeSize = stdVector.vec2.capacity();

  EXPECT_EQ(s21ErrorCodeSize, stdErrorCodeSize);
}

TEST(s21vectorTest, Test6) {
  for (size_t i = 0; i < s21Vector.vec2.size(); i++) {
    EXPECT_EQ(s21Vector.vec2[i], 0);
  }

  for (size_t i = 0; i < s21Vector.vec2.size(); i++) {
    EXPECT_EQ(s21Vector.vec2[i], stdVector.vec2[i]);
  }
}

TEST(s21vectorTest, Test7) { EXPECT_EQ(s21Vector.vec.size(), 7); }

TEST(s21vectorTest, Test8) {
  for (size_t i = 0; i < s21Vector.vec.size(); i++) {
    EXPECT_EQ(s21Vector.vec[i], i + 1);
  }
}

TEST(s21vectorTest, Test9) {
  s21::vector<int> s21copy(s21Vector.vec);

  EXPECT_EQ(s21copy.size(), s21Vector.vec.size());

  for (size_t i = 0; i < s21copy.size(); i++) {
    EXPECT_EQ(s21copy[i], s21Vector.vec[i]);
  }
}

TEST(s21vectorTest, Test10) {
  s21::vector<int> vec{1, 2, 3, 4, 5, 6, 7};
  s21::vector<int> moved(std::move(vec));

  EXPECT_EQ(moved.size(), 7);

  EXPECT_EQ(moved[0], 1);
  EXPECT_EQ(moved[1], 2);
  EXPECT_EQ(moved[2], 3);
  EXPECT_EQ(moved[3], 4);
  EXPECT_EQ(moved[4], 5);
  EXPECT_EQ(moved[5], 6);
  EXPECT_EQ(moved[6], 7);

  EXPECT_EQ(vec.size(), 0);
  EXPECT_EQ(vec.capacity(), 0);
  EXPECT_EQ(vec.data(), nullptr);
}

TEST(s21vectorTest, Test11) {
  s21::vector<int> vec{1, 2, 3, 4, 5, 6, 7};
  s21::vector<int> target;
  target = std::move(vec);

  EXPECT_EQ(target.size(), 7);

  EXPECT_EQ(target[0], 1);
  EXPECT_EQ(target[1], 2);
  EXPECT_EQ(target[2], 3);
  EXPECT_EQ(target[3], 4);
  EXPECT_EQ(target[4], 5);
  EXPECT_EQ(target[5], 6);
  EXPECT_EQ(target[6], 7);

  EXPECT_EQ(vec.size(), 0);
  EXPECT_EQ(vec.capacity(), 0);
  EXPECT_EQ(vec.data(), nullptr);
}

TEST(s21vectorTest, Test12) {
  EXPECT_EQ(s21Vector.vec.at(0), 1);
  EXPECT_EQ(s21Vector.vec.at(1), 2);
  EXPECT_EQ(s21Vector.vec.at(2), 3);
  EXPECT_EQ(s21Vector.vec.at(3), 4);
  EXPECT_EQ(s21Vector.vec.at(4), 5);
  EXPECT_EQ(s21Vector.vec.at(5), 6);
  EXPECT_EQ(s21Vector.vec.at(6), 7);
}

TEST(s21vectorTest, AtOutOfRange) {
  EXPECT_THROW(s21Vector.emptyVec.at(0), std::out_of_range);
  EXPECT_THROW(s21Vector.vec.at(7), std::out_of_range);
}

TEST(s21vectorTest, Front) {
  EXPECT_EQ(s21Vector.vec.front(), 1);
  EXPECT_THROW(s21Vector.emptyVec.front(), std::out_of_range);
}

TEST(s21vectorTest, Back) {
  EXPECT_EQ(s21Vector.vec.back(), 7);
  EXPECT_THROW(s21Vector.emptyVec.back(), std::out_of_range);
}

TEST(s21vectorTest, Data) {
  EXPECT_EQ(s21Vector.vec.data(), s21Vector.vec.begin());
  EXPECT_EQ(s21Vector.emptyVec.data(), nullptr);
}

TEST(s21vectorTest, Iterators) {
  int expected = 1;
  for (int* it = s21Vector.vec.begin(); it != s21Vector.vec.end(); it++) {
    EXPECT_EQ(*it, expected++);
  }
}

TEST(s21vectorTest, ConstIterators) {
  const s21::vector constVec = {1, 2, 3, 4, 5};
  int expected = 1;
  for (const int* it = constVec.cbegin();
       it != constVec.cbegin() + constVec.size(); it++) {
    EXPECT_EQ(*it, expected++);
  }
}

TEST(s21vectorTest, Empty) {
  int s21ErrorCodeEmpty = s21Vector.emptyVec.empty();
  int stdErrorCodeEmpty = stdVector.emptyVec.empty();
  EXPECT_EQ(s21ErrorCodeEmpty, stdErrorCodeEmpty);
  EXPECT_TRUE(s21Vector.emptyVec.empty());
  EXPECT_FALSE(s21Vector.vec.empty());
}

TEST(s21vectorTest, Size) {
  int s21ErrorCodeEmpty = s21Vector.emptyVec.size();
  int stdErrorCodeEmpty = stdVector.emptyVec.size();

  EXPECT_EQ(s21ErrorCodeEmpty, stdErrorCodeEmpty);
  EXPECT_EQ(s21Vector.emptyVec.size(), 0);
  EXPECT_EQ(s21Vector.vec.size(), 7);
}

TEST(s21vectorTest, MaxSize) {
  EXPECT_GT(s21Vector.vec.max_size(), 11110);
  EXPECT_GT(s21Vector.vec.max_size(), 461168601);
}

TEST(s21vectorTest, Reverse) {
  s21::vector<int> vec;
  vec.reserve(10);
  EXPECT_GE(vec.capacity(), 10);
  EXPECT_EQ(vec.size(), 0);

  vec.push_back(1);
  vec.reserve(5);
  EXPECT_GE(vec.capacity(), 10);
}

TEST(s21vectorTest, Capacity) {
  s21::vector<int> vec{1, 2};
  EXPECT_EQ(vec.capacity(), 2);

  vec.reserve(20);
  EXPECT_EQ(vec.capacity(), 20);
}

TEST(s21vectorTest, ShrinkToFit) {
  s21::vector<int> vec;
  vec.reserve(10);
  vec.push_back(1);
  vec.push_back(2);

  EXPECT_GE(vec.capacity(), 10);
  EXPECT_EQ(vec.size(), 2);

  vec.shrink_to_fit();
  EXPECT_GE(vec.capacity(), 2);
  EXPECT_EQ(vec.size(), 2);
}

TEST(s21vectorTest, Clear) {
  s21::vector<int> vec{1, 2, 3};
  vec.clear();
  EXPECT_TRUE(vec.empty());
  EXPECT_EQ(vec.size(), 0);
  EXPECT_GE(vec.capacity(), 3);
}

TEST(s21vectorTest, Insert) {
  s21::vector<int> vec{1, 3, 4};
  auto it = vec.insert(vec.begin() + 1, 2);

  EXPECT_EQ(vec.size(), 4);
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[1], 2);
  EXPECT_EQ(vec[2], 3);
  EXPECT_EQ(vec[3], 4);
  EXPECT_EQ(*it, 2);
}

TEST(s21vectorTest, InsertAtEnd) {
  s21::vector<int> vec{1, 2, 3};
  auto it = vec.insert(vec.end(), 4);

  EXPECT_EQ(vec.size(), 4);
  EXPECT_EQ(vec[3], 4);
  EXPECT_EQ(*it, 4);
}

TEST(s21vectorTest, Erase) {
  s21::vector<int> vec{1, 2, 3, 4};
  vec.erase(vec.begin() + 1);

  EXPECT_EQ(vec.size(), 3);
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[1], 3);
  EXPECT_EQ(vec[2], 4);
}

TEST(s21vectorTest, Push_back) {
  s21::vector<int> vec{1, 2, 3};
  vec.push_back(4);
  vec.push_back(5);

  EXPECT_EQ(vec.size(), 5);
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[1], 2);
  EXPECT_EQ(vec[2], 3);
  EXPECT_EQ(vec[3], 4);
  EXPECT_EQ(vec[4], 5);
}

TEST(s21vectorTest, Pop_back) {
  s21::vector<int> vec{1, 2, 3};
  vec.pop_back();

  EXPECT_EQ(vec.size(), 2);
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[1], 2);

  vec.pop_back();
  vec.pop_back();
  EXPECT_TRUE(vec.empty());
}

TEST(s21vectorTest, Swap) {
  s21::vector<int> vec{1, 2, 3, 4};
  s21::vector<int> vec2{5, 6};

  vec.swap(vec2);

  EXPECT_EQ(vec.size(), 2);
  EXPECT_EQ(vec[0], 5);
  EXPECT_EQ(vec[1], 6);

  EXPECT_EQ(vec2.size(), 4);
  EXPECT_EQ(vec2[0], 1);
  EXPECT_EQ(vec2[1], 2);
  EXPECT_EQ(vec2[2], 3);
  EXPECT_EQ(vec2[3], 4);
}

TEST(s21vectorTest, InsertMany) {
  s21::vector<int> vec{1, 5};
  vec.insert_many(vec.begin() + 1, 2, 3, 4);

  EXPECT_EQ(vec.size(), 5);
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[1], 2);
  EXPECT_EQ(vec[2], 3);
  EXPECT_EQ(vec[3], 4);
  EXPECT_EQ(vec[4], 5);
}

TEST(s21vectorTest, InsertManyBack) {
  s21::vector<int> vec{1, 2};
  vec.insert_many_back(3, 4, 5);

  EXPECT_EQ(vec.size(), 5);
  EXPECT_EQ(vec[0], 1);
  EXPECT_EQ(vec[1], 2);
  EXPECT_EQ(vec[2], 3);
  EXPECT_EQ(vec[3], 4);
  EXPECT_EQ(vec[4], 5);
}

TEST(s21vectorTest, LargeReserve) {
  s21::vector<int> vec;
  size_t large_size = 1000000;
  vec.reserve(large_size);
  EXPECT_EQ(vec.capacity(), large_size);
  EXPECT_EQ(vec.size(), 0);
}

TEST(s21vectorTest, MoveEmptyVector) {
  s21::vector<int> emptyVec;
  s21::vector<int> moved(std::move(emptyVec));

  EXPECT_TRUE(moved.empty());
  EXPECT_TRUE(emptyVec.empty());
}
