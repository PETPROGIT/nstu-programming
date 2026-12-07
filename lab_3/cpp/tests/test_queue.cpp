#include <gtest/gtest.h>
#include <sstream>
#include "Queue.h"

TEST(QueueTest, BasicOperations) {
    Queue q;
    EXPECT_EQ(q.Pop(), "");
    q.Push("First");
    q.Push("Second");
    EXPECT_EQ(q.Pop(), "First");
    EXPECT_EQ(q.Pop(), "Second");
    EXPECT_EQ(q.Pop(), "");
}

TEST(QueueTest, Serialization) {
    Queue q1;
    q1.Push("1");
    q1.Push("2");
    
    std::stringstream ssBin;
    q1.SaveBin(ssBin);
    Queue q2;
    q2.LoadBin(ssBin);
    EXPECT_EQ(q2.Pop(), "1");
    EXPECT_EQ(q2.Pop(), "2");

    std::stringstream ssText;
    q1.SaveText(ssText);
    Queue q3;
    q3.LoadText(ssText);
    EXPECT_EQ(q3.Pop(), "1");
    EXPECT_EQ(q3.Pop(), "2");
}

TEST(QueueTest, ReadAndAssign) {
    testing::internal::CaptureStdout();
    Queue q1;
    q1.Push("A");
    q1.Push("B");
    q1.Read();
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "A B \n");

    Queue q2;
    q2 = q1;
    EXPECT_EQ(q2.Pop(), "A");
}