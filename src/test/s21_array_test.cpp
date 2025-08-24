#include "../s21_array.h"

#include <gtest/gtest.h>

#include <array>
#include <string>

TEST(ArrayTest, DefaultConstructor) {
  s21::array<int, 3> s21_arr{};
  std::array<int, 3> std_arr{};

  EXPECT_EQ(s21_arr.size(), std_arr.size());
  EXPECT_EQ(s21_arr.empty(), std_arr.empty());
}

TEST(ArrayTest, InitializerListConstructor) {
  s21::array<int, 5> s21_arr = {1, 2, 3, 4, 5};
  std::array<int, 5> std_arr = {1, 2, 3, 4, 5};

  for (size_t i = 0; i < 5; ++i) {
    EXPECT_EQ(s21_arr[i], std_arr[i]);
  }
}

TEST(ArrayTest, InitializerListConstructorThrow) {
  EXPECT_THROW((s21::array<int, 2>{1, 2, 3}), std::out_of_range);
  EXPECT_THROW((s21::array<std::string, 1>{"a", "b"}), std::out_of_range);
}

TEST(ArrayTest, CopyConstructor) {
  s21::array<int, 3> original = {1, 2, 3};
  s21::array<int, 3> copy(original);

  for (size_t i = 0; i < 3; ++i) {
    EXPECT_EQ(original[i], copy[i]);
  }
}

TEST(ArrayTest, MoveConstructor) {
  s21::array<int, 3> original = {1, 2, 3};
  s21::array<int, 3> moved(std::move(original));

  s21::array<int, 3> expected = {1, 2, 3};
  for (size_t i = 0; i < 3; ++i) {
    EXPECT_EQ(moved[i], expected[i]);
  }
}

TEST(ArrayTest, MoveAssignment) {
  s21::array<int, 3> original = {1, 2, 3};
  s21::array<int, 3> moved = {4, 5, 6};
  moved = std::move(original);

  s21::array<int, 3> expected = {1, 2, 3};
  for (size_t i = 0; i < 3; ++i) {
    EXPECT_EQ(moved[i], expected[i]);
  }
}

TEST(ArrayTest, AtValid) {
  s21::array<int, 3> s21_arr = {1, 2, 3};
  std::array<int, 3> std_arr = {1, 2, 3};

  EXPECT_EQ(s21_arr.at(0), std_arr.at(0));
  EXPECT_EQ(s21_arr.at(1), std_arr.at(1));
  EXPECT_EQ(s21_arr.at(2), std_arr.at(2));
}

TEST(ArrayTest, AtInvalid) {
  s21::array<int, 3> arr = {1, 2, 3};
  EXPECT_THROW(arr.at(3), std::out_of_range);
  EXPECT_THROW(arr.at(10), std::out_of_range);
}

TEST(ArrayTest, SubscriptOperator) {
  s21::array<int, 3> s21_arr = {1, 2, 3};
  std::array<int, 3> std_arr = {1, 2, 3};

  for (size_t i = 0; i < 3; ++i) {
    EXPECT_EQ(s21_arr[i], std_arr[i]);
  }
}

TEST(ArrayTest, Front) {
  s21::array<int, 3> s21_arr = {1, 2, 3};
  std::array<int, 3> std_arr = {1, 2, 3};

  EXPECT_EQ(s21_arr.front(), std_arr.front());
}

TEST(ArrayTest, Back) {
  s21::array<int, 3> s21_arr = {1, 2, 3};
  std::array<int, 3> std_arr = {1, 2, 3};

  EXPECT_EQ(s21_arr.back(), std_arr.back());
}

TEST(ArrayTest, Data) {
  s21::array<int, 3> s21_arr = {1, 2, 3};
  std::array<int, 3> std_arr = {1, 2, 3};

  EXPECT_EQ(*s21_arr.data(), *std_arr.data());
  EXPECT_EQ(s21_arr.data()[1], std_arr.data()[1]);

  s21_arr.data()[0] = 42;
  EXPECT_EQ(s21_arr[0], 42);
}

TEST(ArrayTest, BeginEnd) {
  s21::array<int, 3> s21_arr = {1, 2, 3};
  std::array<int, 3> std_arr = {1, 2, 3};

  auto s21_it = s21_arr.begin();
  auto std_it = std_arr.begin();

  while (s21_it != s21_arr.end() && std_it != std_arr.end()) {
    EXPECT_EQ(*s21_it++, *std_it++);
  }
}

TEST(ArrayTest, Empty) {
  s21::array<int, 0> empty_arr{};
  s21::array<int, 3> non_empty_arr = {1, 2, 3};

  EXPECT_TRUE(empty_arr.empty());
  EXPECT_FALSE(non_empty_arr.empty());
}

TEST(ArrayTest, Size) {
  s21::array<int, 0> arr0{};
  s21::array<int, 5> arr5{};
  s21::array<int, 10> arr10{};

  EXPECT_EQ(arr0.size(), 0);
  EXPECT_EQ(arr5.size(), 5);
  EXPECT_EQ(arr10.size(), 10);
}

TEST(ArrayTest, MaxSize) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};
  EXPECT_EQ(arr.max_size(), 5);
}

TEST(ArrayTest, Swap) {
  s21::array<int, 3> arr1 = {1, 2, 3};
  s21::array<int, 3> arr2 = {4, 5, 6};

  arr1.swap(arr2);

  EXPECT_EQ(arr1[0], 4);
  EXPECT_EQ(arr1[1], 5);
  EXPECT_EQ(arr1[2], 6);
  EXPECT_EQ(arr2[0], 1);
  EXPECT_EQ(arr2[1], 2);
  EXPECT_EQ(arr2[2], 3);
}

TEST(ArrayTest, Fill) {
  s21::array<int, 5> s21_arr{};
  std::array<int, 5> std_arr{};

  s21_arr.fill(42);
  std_arr.fill(42);

  for (size_t i = 0; i < 5; ++i) {
    EXPECT_EQ(s21_arr[i], std_arr[i]);
  }
}

TEST(ArrayTest, ZeroSizeArray) {
  s21::array<int, 0> s21_arr{};
  std::array<int, 0> std_arr{};

  EXPECT_EQ(s21_arr.size(), std_arr.size());
  EXPECT_EQ(s21_arr.empty(), std_arr.empty());
  EXPECT_EQ(s21_arr.max_size(), std_arr.max_size());

  EXPECT_EQ(s21_arr.begin(), s21_arr.end());
}

TEST(ArrayTest, ConstMethods) {
  const s21::array<int, 3> s21_arr = {1, 2, 3};
  const std::array<int, 3> std_arr = {1, 2, 3};

  EXPECT_EQ(s21_arr.front(), std_arr.front());
  EXPECT_EQ(s21_arr.back(), std_arr.back());
  EXPECT_EQ(s21_arr.size(), std_arr.size());
  EXPECT_EQ(s21_arr.empty(), std_arr.empty());
  EXPECT_EQ(s21_arr.max_size(), std_arr.max_size());
}

TEST(ArrayTest, IteratorArithmetic) {
  s21::array<int, 5> arr = {1, 2, 3, 4, 5};

  auto it = arr.begin();
  int val1 = *it;
  EXPECT_EQ(val1, 1);

  int val2 = *(it + 1);
  EXPECT_EQ(val2, 2);

  int val3 = *(it + 2);
  EXPECT_EQ(val3, 3);

  it += 3;
  int val4 = *it;
  EXPECT_EQ(val4, 4);

  auto it2 = arr.end() - 1;
  int val5 = *it2;
  EXPECT_EQ(val5, 5);
}

TEST(ArrayTest, LargeArrayMemory) {
  s21::array<int, 10000> s21_arr{};
  std::array<int, 10000> std_arr{};

  for (size_t i = 0; i < 10000; ++i) {
    s21_arr[i] = static_cast<int>(i);
    std_arr[i] = static_cast<int>(i);
  }

  for (size_t i = 0; i < 10000; ++i) {
    EXPECT_EQ(s21_arr[i], std_arr[i]);
  }
}

TEST(ArrayTest, StringArrayMemory) {
  s21::array<std::string, 3> s21_arr = {"hello", "world", "test"};
  std::array<std::string, 3> std_arr = {"hello", "world", "test"};

  for (size_t i = 0; i < 3; ++i) {
    EXPECT_EQ(s21_arr[i], std_arr[i]);
  }

  s21_arr[0] = "modified";
  EXPECT_EQ(s21_arr[0], "modified");
}

TEST(ArrayTest, BoolArray) {
  s21::array<bool, 4> s21_arr = {true, false, true, false};
  std::array<bool, 4> std_arr = {true, false, true, false};

  for (size_t i = 0; i < 4; ++i) {
    EXPECT_EQ(s21_arr[i], std_arr[i]);
  }
}

TEST(ArrayTest, ExceptionSafety) {
  s21::array<int, 3> arr = {1, 2, 3};

  try {
    arr.at(10);
    FAIL() << "Expected std::out_of_range";
  } catch (const std::out_of_range& e) {
    EXPECT_STREQ(e.what(), "array::at");
  } catch (...) {
    FAIL() << "Expected std::out_of_range, got different exception";
  }

  for (size_t i = 0; i < 3; ++i) {
    EXPECT_EQ(arr[i], i + 1);
  }
}

TEST(ArrayTest, MoveFromEmptyArray) {
  s21::array<int, 0> empty1;
  s21::array<int, 0> empty2(std::move(empty1));
  s21::array<int, 0> empty3;
  empty3 = std::move(empty2);

  EXPECT_TRUE(empty3.empty());
}

TEST(ArrayTest, SelfSwap) {
  s21::array<int, 3> arr = {1, 2, 3};
  arr.swap(arr);

  EXPECT_EQ(arr[0], 1);
  EXPECT_EQ(arr[1], 2);
  EXPECT_EQ(arr[2], 3);
}

TEST(ArrayTest, MemoryAlignment) {
  struct AlignedStruct {
    alignas(64) int data;
  };

  s21::array<AlignedStruct, 4> arr;
  std::array<AlignedStruct, 4> std_arr;

  for (size_t i = 0; i < 4; ++i) {
    arr[i].data = static_cast<int>(i);
    std_arr[i].data = static_cast<int>(i);
    EXPECT_EQ(arr[i].data, std_arr[i].data);
  }
}

TEST(ArrayTest, IteratorComparison) {
  s21::array<int, 3> arr = {1, 2, 3};

  auto it1 = arr.begin();
  auto it2 = arr.begin();
  auto it3 = arr.end();

  EXPECT_TRUE(it1 == it2);
  EXPECT_FALSE(it1 == it3);
  EXPECT_TRUE(it1 != it3);
}

TEST(ArrayTest, ReverseIteration) {
  s21::array<int, 3> s21_arr = {1, 2, 3};
  std::array<int, 3> std_arr = {1, 2, 3};

  int s21_sum = 0;
  for (auto it = s21_arr.end() - 1; it >= s21_arr.begin(); --it) {
    s21_sum += *it;
  }

  int std_sum = 0;
  for (auto it = std_arr.end() - 1; it >= std_arr.begin(); --it) {
    std_sum += *it;
  }

  EXPECT_EQ(s21_sum, std_sum);
}