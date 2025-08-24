#include "../s21_queue.h"

#include <gtest/gtest.h>

#include <queue>
#include <string>

TEST(QueueTest, DefaultConstructor) {
  s21::queue<std::string> s21_q;
  std::queue<std::string> stl_q;

  EXPECT_TRUE(s21_q.empty());
  EXPECT_TRUE(stl_q.empty());
  EXPECT_EQ(s21_q.size(), stl_q.size());
}

TEST(QueueTest, InitializerQueueConstructor) {
  s21::queue<std::string> s21_q = {"one", "two", "three"};
  std::queue<std::string> stl_q({"one", "two", "three"});

  EXPECT_FALSE(s21_q.empty());
  EXPECT_FALSE(stl_q.empty());
  EXPECT_EQ(s21_q.size(), stl_q.size());
  EXPECT_EQ(s21_q.front(), stl_q.front());
  EXPECT_EQ(s21_q.back(), stl_q.back());
}

TEST(QueueTest, CopyConstructor) {
  s21::queue<std::string> original = {"a", "b", "c"};
  s21::queue<std::string> copy(original);

  std::queue<std::string> stl_original({"a", "b", "c"});
  std::queue<std::string> stl_copy(stl_original);

  EXPECT_EQ(copy.size(), stl_copy.size());
  EXPECT_EQ(copy.front(), stl_copy.front());
  EXPECT_EQ(copy.back(), stl_copy.back());
}

TEST(QueueTest, MoveConstructor) {
  s21::queue<std::string> original = {"move", "test"};
  s21::queue<std::string> moved(std::move(original));

  std::queue<std::string> stl_original({"move", "test"});
  std::queue<std::string> stl_moved(std::move(stl_original));

  EXPECT_TRUE(original.empty());
  EXPECT_TRUE(stl_original.empty());
  EXPECT_EQ(moved.size(), stl_moved.size());
  EXPECT_EQ(moved.front(), stl_moved.front());
}

TEST(QueueTest, MoveAssignment) {
  s21::queue<std::string> original = {"assignment", "test"};
  s21::queue<std::string> target;
  target = std::move(original);

  std::queue<std::string> stl_original({"assignment", "test"});
  std::queue<std::string> stl_target;
  stl_target = std::move(stl_original);

  EXPECT_TRUE(original.empty());
  EXPECT_TRUE(stl_original.empty());
  EXPECT_EQ(target.size(), stl_target.size());
  EXPECT_EQ(target.front(), stl_target.front());
}

TEST(QueueTest, Front) {
  s21::queue<std::string> s21_q = {"first", "second", "third"};
  std::queue<std::string> stl_q({"first", "second", "third"});

  EXPECT_EQ(s21_q.front(), stl_q.front());
  EXPECT_EQ(s21_q.front(), "first");
  EXPECT_EQ(stl_q.front(), "first");
}

TEST(QueueTest, Back) {
  s21::queue<std::string> s21_q = {"first", "second", "third"};
  std::queue<std::string> stl_q({"first", "second", "third"});

  EXPECT_EQ(s21_q.back(), stl_q.back());
  EXPECT_EQ(s21_q.back(), "third");
  EXPECT_EQ(stl_q.back(), "third");
}

TEST(QueueTest, Empty) {
  s21::queue<std::string> empty_q;
  s21::queue<std::string> non_empty_q = {"not", "empty"};

  std::queue<std::string> stl_empty_q;
  std::queue<std::string> stl_non_empty_q({"not", "empty"});

  EXPECT_TRUE(empty_q.empty());
  EXPECT_TRUE(stl_empty_q.empty());
  EXPECT_FALSE(non_empty_q.empty());
  EXPECT_FALSE(stl_non_empty_q.empty());
}

TEST(QueueTest, Size) {
  s21::queue<std::string> s21_q = {"one", "two", "three", "four"};
  std::queue<std::string> stl_q({"one", "two", "three", "four"});

  EXPECT_EQ(s21_q.size(), stl_q.size());
  EXPECT_EQ(s21_q.size(), 4);
}

TEST(QueueTest, Push) {
  s21::queue<std::string> s21_q;
  std::queue<std::string> stl_q;

  s21_q.push("first");
  stl_q.push("first");

  EXPECT_EQ(s21_q.size(), stl_q.size());
  EXPECT_EQ(s21_q.front(), stl_q.front());
  EXPECT_EQ(s21_q.back(), stl_q.back());

  s21_q.push("second");
  stl_q.push("second");

  EXPECT_EQ(s21_q.size(), stl_q.size());
  EXPECT_EQ(s21_q.front(), stl_q.front());
  EXPECT_EQ(s21_q.back(), stl_q.back());
}

TEST(QueueTest, Pop) {
  s21::queue<std::string> s21_q = {"to", "be", "popped"};
  std::queue<std::string> stl_q({"to", "be", "popped"});

  s21_q.pop();
  stl_q.pop();

  EXPECT_EQ(s21_q.size(), stl_q.size());
  EXPECT_EQ(s21_q.front(), stl_q.front());
  EXPECT_EQ(s21_q.back(), stl_q.back());

  s21_q.pop();
  stl_q.pop();

  EXPECT_EQ(s21_q.size(), stl_q.size());
  EXPECT_EQ(s21_q.front(), stl_q.front());
  EXPECT_EQ(s21_q.back(), stl_q.back());
}

TEST(QueueTest, Swap) {
  s21::queue<std::string> s21_q1 = {"queue", "one"};
  s21::queue<std::string> s21_q2 = {"queue", "two", "items"};

  std::queue<std::string> stl_q1({"queue", "one"});
  std::queue<std::string> stl_q2({"queue", "two", "items"});

  s21_q1.swap(s21_q2);
  stl_q1.swap(stl_q2);

  EXPECT_EQ(s21_q1.size(), stl_q1.size());
  EXPECT_EQ(s21_q2.size(), stl_q2.size());
  EXPECT_EQ(s21_q1.front(), stl_q1.front());
  EXPECT_EQ(s21_q2.front(), stl_q2.front());
}

TEST(QueueTest, InsertManyBack) {
  s21::queue<std::string> s21_q = {"initial"};
  std::queue<std::string> stl_q({"initial"});

  s21_q.insert_many_back("first", "second", "third");
  stl_q.push("first");
  stl_q.push("second");
  stl_q.push("third");

  EXPECT_EQ(s21_q.size(), stl_q.size());
  EXPECT_EQ(s21_q.front(), stl_q.front());
  EXPECT_EQ(s21_q.back(), stl_q.back());

  s21::queue<std::string> s21_temp = s21_q;
  std::queue<std::string> stl_temp = stl_q;

  while (!s21_temp.empty() && !stl_temp.empty()) {
    EXPECT_EQ(s21_temp.front(), stl_temp.front());
    s21_temp.pop();
    stl_temp.pop();
  }
}

TEST(QueueTest, CombinedOperations) {
  s21::queue<std::string> s21_q;
  std::queue<std::string> stl_q;

  s21_q.push("first");
  s21_q.push("second");
  s21_q.push("third");

  stl_q.push("first");
  stl_q.push("second");
  stl_q.push("third");

  EXPECT_EQ(s21_q.front(), "first");
  EXPECT_EQ(s21_q.back(), "third");
  EXPECT_EQ(stl_q.front(), "first");
  EXPECT_EQ(stl_q.back(), "third");

  s21_q.pop();
  stl_q.pop();

  EXPECT_EQ(s21_q.front(), "second");
  EXPECT_EQ(s21_q.back(), "third");
  EXPECT_EQ(stl_q.front(), "second");
  EXPECT_EQ(stl_q.back(), "third");

  s21_q.insert_many_back("fourth", "fifth");
  stl_q.push("fourth");
  stl_q.push("fifth");

  EXPECT_EQ(s21_q.size(), 4);
  EXPECT_EQ(stl_q.size(), 4);
  EXPECT_EQ(s21_q.back(), "fifth");
  EXPECT_EQ(stl_q.back(), "fifth");
}

TEST(QueueTest, MemoryHandlingLargeQueue) {
  s21::queue<std::string> s21_q;
  std::queue<std::string> stl_q;

  const int large_size = 10000;
  for (int i = 0; i < large_size; ++i) {
    std::string value = "element_" + std::to_string(i);
    s21_q.push(value);
    stl_q.push(value);
  }

  EXPECT_EQ(s21_q.size(), large_size);
  EXPECT_EQ(stl_q.size(), large_size);
  EXPECT_EQ(s21_q.front(), stl_q.front());
  EXPECT_EQ(s21_q.back(), stl_q.back());

  for (int i = 0; i < large_size; ++i) {
    s21_q.pop();
    stl_q.pop();
  }

  EXPECT_TRUE(s21_q.empty());
  EXPECT_TRUE(stl_q.empty());
}

TEST(QueueTest, MemoryHandlingRepeatedOperations) {
  s21::queue<std::string> s21_q;
  std::queue<std::string> stl_q;

  for (int cycle = 0; cycle < 100; ++cycle) {
    for (int i = 0; i < 100; ++i) {
      std::string value =
          "cycle_" + std::to_string(cycle) + "_elem_" + std::to_string(i);
      s21_q.push(value);
      stl_q.push(value);
    }

    EXPECT_EQ(s21_q.size(), stl_q.size());

    for (int i = 0; i < 50; ++i) {
      s21_q.pop();
      stl_q.pop();
    }

    EXPECT_EQ(s21_q.size(), stl_q.size());
  }
}

TEST(QueueTest, FrontOnEmptyQueue) {
  s21::queue<std::string> s21_q;
  std::queue<std::string> stl_q;

  EXPECT_TRUE(s21_q.empty());
  EXPECT_TRUE(stl_q.empty());
}

TEST(QueueTest, BackOnEmptyQueue) {
  s21::queue<std::string> s21_q;
  std::queue<std::string> stl_q;

  EXPECT_TRUE(s21_q.empty());
  EXPECT_TRUE(stl_q.empty());
}

TEST(QueueTest, PopOnEmptyQueue) {
  s21::queue<std::string> s21_q;
  std::queue<std::string> stl_q;

  EXPECT_TRUE(s21_q.empty());
  EXPECT_TRUE(stl_q.empty());
}

TEST(QueueTest, SwapWithSelf) {
  s21::queue<std::string> s21_q = {"swap", "self"};
  std::queue<std::string> stl_q({"swap", "self"});

  s21_q.swap(s21_q);
  stl_q.swap(stl_q);

  EXPECT_EQ(s21_q.size(), 2);
  EXPECT_EQ(stl_q.size(), 2);
  EXPECT_EQ(s21_q.front(), "swap");
  EXPECT_EQ(stl_q.front(), "swap");
}

TEST(QueueTest, MoveFromTemporary) {
  s21::queue<std::string> s21_temp{"temp", "queue"};
  s21::queue<std::string> s21_q = std::move(s21_temp);

  std::queue<std::string> stl_temp({"temp", "queue"});
  std::queue<std::string> stl_q = std::move(stl_temp);

  EXPECT_EQ(s21_q.size(), 2);
  EXPECT_EQ(stl_q.size(), 2);
  EXPECT_EQ(s21_q.front(), "temp");
  EXPECT_EQ(stl_q.front(), "temp");
}

TEST(QueueTest, CopyConstructorTest) {
  s21::queue<std::string> original = {"copy", "test"};
  s21::queue<std::string> copy(original);

  std::queue<std::string> stl_original({"copy", "test"});
  std::queue<std::string> stl_copy(stl_original);

  EXPECT_EQ(copy.size(), stl_copy.size());
  EXPECT_EQ(copy.front(), stl_copy.front());
  EXPECT_EQ(copy.back(), stl_copy.back());
  EXPECT_EQ(original.size(), 2);
  EXPECT_EQ(stl_original.size(), 2);
}

TEST(QueueTest, DestructorSimple) {
  {
    s21::queue<std::string> s21_q = {"test1", "test2", "test3"};
    std::queue<std::string> stl_q({"test1", "test2", "test3"});

    EXPECT_EQ(s21_q.size(), 3);
    EXPECT_EQ(stl_q.size(), 3);
  }
}

TEST(QueueTest, InsertManyBackVariousTypes) {
  s21::queue<std::string> s21_q;
  std::queue<std::string> stl_q;

  const char* cstr = "c_string";
  std::string str = "std_string";
  char arr[] = "char_array";

  s21_q.insert_many_back(cstr, str, arr);
  stl_q.push(cstr);
  stl_q.push(str);
  stl_q.push(arr);

  EXPECT_EQ(s21_q.size(), stl_q.size());
  EXPECT_EQ(s21_q.front(), stl_q.front());
  EXPECT_EQ(s21_q.back(), stl_q.back());
}

TEST(QueueTest, ExceptionSafety) {
  s21::queue<std::string> s21_q;

  for (int i = 0; i < 100; ++i) {
    s21_q.push("test_" + std::to_string(i));
  }

  EXPECT_EQ(s21_q.size(), 100);
  EXPECT_EQ(s21_q.front(), "test_0");
  EXPECT_EQ(s21_q.back(), "test_99");
}

TEST(QueueTest, MovePreservesOrder) {
  s21::queue<std::string> original = {"first", "second", "third"};
  s21::queue<std::string> moved = std::move(original);

  std::queue<std::string> stl_original({"first", "second", "third"});
  std::queue<std::string> stl_moved = std::move(stl_original);

  EXPECT_EQ(moved.front(), "first");
  moved.pop();
  EXPECT_EQ(moved.front(), "second");
  moved.pop();
  EXPECT_EQ(moved.front(), "third");

  EXPECT_EQ(stl_moved.front(), "first");
  stl_moved.pop();
  EXPECT_EQ(stl_moved.front(), "second");
  stl_moved.pop();
  EXPECT_EQ(stl_moved.front(), "third");
}

TEST(QueueTest, DifferentDataTypes) {
  s21::queue<int> s21_int_q;
  std::queue<int> stl_int_q;

  s21_int_q.push(1);
  s21_int_q.push(2);
  stl_int_q.push(1);
  stl_int_q.push(2);

  EXPECT_EQ(s21_int_q.front(), stl_int_q.front());
  EXPECT_EQ(s21_int_q.back(), stl_int_q.back());

  s21::queue<double> s21_double_q;
  std::queue<double> stl_double_q;

  s21_double_q.push(1.5);
  s21_double_q.push(2.5);
  stl_double_q.push(1.5);
  stl_double_q.push(2.5);

  EXPECT_EQ(s21_double_q.front(), stl_double_q.front());
  EXPECT_EQ(s21_double_q.back(), stl_double_q.back());
}

TEST(QueueTest, ClearBehavior) {
  s21::queue<std::string> s21_q;
  std::queue<std::string> stl_q;

  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 10; ++j) {
      std::string value =
          "round_" + std::to_string(i) + "_elem_" + std::to_string(j);
      s21_q.push(value);
      stl_q.push(value);
    }

    EXPECT_EQ(s21_q.size(), stl_q.size());

    while (!s21_q.empty()) {
      s21_q.pop();
      stl_q.pop();
    }

    EXPECT_TRUE(s21_q.empty());
  }
}

TEST(QueueTest, InsertManyBackEmpty) {
  s21::queue<std::string> s21_q = {"existing"};
  std::queue<std::string> stl_q({"existing"});

  s21_q.insert_many_back();

  EXPECT_EQ(s21_q.size(), stl_q.size());
  EXPECT_EQ(s21_q.front(), stl_q.front());
  EXPECT_EQ(s21_q.back(), stl_q.back());
}

TEST(QueueTest, EmptyQueueOperations) {
  s21::queue<std::string> s21_q;
  std::queue<std::string> stl_q;

  EXPECT_TRUE(s21_q.empty());
  EXPECT_TRUE(stl_q.empty());
  EXPECT_EQ(s21_q.size(), 0);
  EXPECT_EQ(stl_q.size(), 0);

  s21_q.push("only");
  stl_q.push("only");

  EXPECT_EQ(s21_q.front(), stl_q.front());
  EXPECT_EQ(s21_q.back(), stl_q.back());
  EXPECT_EQ(s21_q.size(), 1);
}
