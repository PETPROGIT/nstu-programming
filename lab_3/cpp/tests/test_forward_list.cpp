#include <gtest/gtest.h>
#include <sstream>
#include "ForwardList.h"

TEST(ForwardListTest, BasicOperations) {
    ForwardList list;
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
    EXPECT_FALSE(list.Find("A"));
}

TEST(ForwardListTest, InsertRemoveBeforeAfter) {
    ForwardList list;
    list.PushBack("1");
    list.PushBack("3");
    list.InsertBefore("3", "2");
    list.InsertAfter("3", "4");
    list.InsertBefore("99", "X");
    list.InsertAfter("99", "Y");
    EXPECT_EQ(list.RemoveBefore("3"), "2");
    EXPECT_EQ(list.RemoveAfter("3"), "4");
}

TEST(ForwardListTest, Serialization) {
    ForwardList list1;
    list1.PushBack("A");
    list1.PushBack("B");
    
    std::stringstream ssBin;
    list1.SaveBin(ssBin);
    ForwardList list2;
    list2.LoadBin(ssBin);
    EXPECT_TRUE(list2.Find("A"));
    EXPECT_TRUE(list2.Find("B"));

    std::stringstream ssText;
    list1.SaveText(ssText);
    ForwardList list3;
    list3.LoadText(ssText);
    EXPECT_TRUE(list3.Find("A"));
    EXPECT_TRUE(list3.Find("B"));
}

TEST(ForwardListTest, ReadAndAssign) {
    testing::internal::CaptureStdout();
    ForwardList list1;
    list1.PushBack("X");
    list1.PushBack("Y");
    list1.Read();
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "X Y \n");

    ForwardList list2;
    list2 = list1;
    EXPECT_TRUE(list2.Find("X"));
}