#include <gtest/gtest.h>
#include <sstream>
#include "Array.h"

TEST(ArrayTest, BasicOperations) {
    Array arr;
    EXPECT_EQ(arr.Length(), 0);
    arr.PushBack("A");
    arr.PushBack("B");
    EXPECT_EQ(arr.Length(), 2);
    EXPECT_EQ(arr.Get(0), "A");
    arr.Insert(1, "C");
    EXPECT_EQ(arr.Get(1), "C");
    arr.Set(0, "X");
    EXPECT_EQ(arr.Get(0), "X");
    arr.RemoveAt(1);
    EXPECT_EQ(arr.Length(), 2);
}

TEST(ArrayTest, Exceptions) {
    Array arr;
    EXPECT_THROW(arr.Get(0), std::out_of_range);
    arr.PushBack("A");
    EXPECT_THROW(arr.Get(1), std::out_of_range);
    EXPECT_THROW(arr.Set(5, "X"), std::out_of_range);
    EXPECT_THROW(arr.RemoveAt(5), std::out_of_range);
}

TEST(ArrayTest, Resize) {
    Array arr;
    for (int i = 0; i < 20; ++i) {
        arr.PushBack("item" + std::to_string(i));
    }
    EXPECT_EQ(arr.Length(), 20);
    EXPECT_EQ(arr.Get(19), "item19");
}

TEST(ArrayTest, CopyAndAssignment) {
    Array arr1;
    arr1.PushBack("Test");
    Array arr2 = arr1;
    EXPECT_EQ(arr2.Length(), 1);
    Array arr3;
    arr3 = arr1;
    EXPECT_EQ(arr3.Get(0), "Test");
}

TEST(ArrayTest, Serialization) {
    Array arr1;
    arr1.PushBack("Hello");
    arr1.PushBack("World");
    std::stringstream ss;
    arr1.SaveBin(ss);
    Array arr2;
    arr2.LoadBin(ss);
    EXPECT_EQ(arr2.Length(), 2);
    EXPECT_EQ(arr2.Get(0), "Hello");
    EXPECT_EQ(arr2.Get(1), "World");

    std::stringstream ssText;
    arr1.SaveText(ssText);
    Array arr3;
    arr3.LoadText(ssText);
    EXPECT_EQ(arr3.Length(), 2);
    EXPECT_EQ(arr3.Get(0), "Hello");
}

TEST(ArrayTest, ReadOutput) {
    testing::internal::CaptureStdout();
    Array arr;
    arr.PushBack("A");
    arr.PushBack("B");
    arr.Read();
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "A B \n");
}