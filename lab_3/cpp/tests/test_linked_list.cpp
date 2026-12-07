#include <gtest/gtest.h>
#include <sstream>
#include "LinkedList.h"

TEST(LinkedListTest, BasicOperations) {
    LinkedList list;
    EXPECT_EQ(list.PopFront(), "");
    EXPECT_EQ(list.PopBack(), "");
    EXPECT_EQ(list.RemoveBefore("A"), "");
    EXPECT_EQ(list.RemoveAfter("A"), "");
    EXPECT_EQ(list.Remove("A"), "");

    list.PushBack("B");
    list.PushFront("A");
    list.PushBack("C");
    EXPECT_TRUE(list.Find("B"));
    EXPECT_EQ(list.Remove("B"), "B");
    EXPECT_EQ(list.PopFront(), "A");
    EXPECT_EQ(list.PopBack(), "C");
}

TEST(LinkedListTest, InsertRemoveBeforeAfter) {
    LinkedList list;
    list.PushBack("2");
    list.PushBack("3");
    list.InsertBefore("2", "1");
    list.InsertAfter("3", "4");
    EXPECT_EQ(list.RemoveBefore("2"), "1");
    EXPECT_EQ(list.RemoveAfter("3"), "4");
    
    list.InsertBefore("99", "X");
    list.InsertAfter("99", "Y");
    EXPECT_EQ(list.RemoveBefore("99"), "");
    EXPECT_EQ(list.RemoveAfter("99"), "");
}

TEST(LinkedListTest, Serialization) {
    LinkedList list1;
    list1.PushBack("X");
    list1.PushBack("Y");
    
    std::stringstream ssBin;
    list1.SaveBin(ssBin);
    LinkedList list2;
    list2.LoadBin(ssBin);
    EXPECT_TRUE(list2.Find("X"));
    
    std::stringstream ssText;
    list1.SaveText(ssText);
    LinkedList list3;
    list3.LoadText(ssText);
    EXPECT_TRUE(list3.Find("Y"));
}

TEST(LinkedListTest, ReadAndAssign) {
    testing::internal::CaptureStdout();
    LinkedList list1;
    list1.PushBack("1");
    list1.PushBack("2");
    list1.Read();
    list1.ReadReverse();
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "1 2 \n2 1 \n");

    LinkedList list2;
    list2 = list1;
    EXPECT_TRUE(list2.Find("1"));
}