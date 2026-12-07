#include <gtest/gtest.h>
#include <sstream>
#include "Stack.h"

TEST(StackTest, BasicOperations) {
    Stack st;
    EXPECT_EQ(st.Pop(), "");
    st.Push("Bottom");
    st.Push("Top");
    EXPECT_EQ(st.Pop(), "Top");
    EXPECT_EQ(st.Pop(), "Bottom");
}

TEST(StackTest, Serialization) {
    Stack st1;
    st1.Push("A");
    st1.Push("B");
    
    std::stringstream ssBin;
    st1.SaveBin(ssBin);
    Stack st2;
    st2.LoadBin(ssBin);
    EXPECT_EQ(st2.Pop(), "B");
    EXPECT_EQ(st2.Pop(), "A");

    std::stringstream ssText;
    st1.SaveText(ssText);
    Stack st3;
    st3.LoadText(ssText);
    EXPECT_EQ(st3.Pop(), "B");
    EXPECT_EQ(st3.Pop(), "A");
}

TEST(StackTest, ReadAndAssign) {
    testing::internal::CaptureStdout();
    Stack st1;
    st1.Push("A");
    st1.Push("B");
    st1.Read();
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "B A \n");

    Stack st2;
    st2 = st1;
    EXPECT_EQ(st2.Pop(), "B");
}