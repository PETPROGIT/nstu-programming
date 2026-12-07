#include <gtest/gtest.h>
#include <sstream>
#include "AvlTree.h"

TEST(AvlTreeTest, InsertFindRemove) {
    AvlTree tree;
    EXPECT_FALSE(tree.Find(10));
    tree.Insert(10);
    tree.Insert(5);
    tree.Insert(15);
    tree.Insert(3);
    EXPECT_TRUE(tree.Find(3));
    tree.Remove(5);
    EXPECT_FALSE(tree.Find(5));
    EXPECT_TRUE(tree.Find(10));
    EXPECT_TRUE(tree.Find(15));
    tree.Remove(99);
    tree.Remove(10);
    tree.Remove(15);
    tree.Remove(3);
    EXPECT_FALSE(tree.Find(10));
}

TEST(AvlTreeTest, Rotations) {
    AvlTree t1;
    t1.Insert(10); t1.Insert(20); t1.Insert(30); 
    AvlTree t2;
    t2.Insert(30); t2.Insert(20); t2.Insert(10); 
    AvlTree t3;
    t3.Insert(30); t3.Insert(10); t3.Insert(20); 
    AvlTree t4;
    t4.Insert(10); t4.Insert(30); t4.Insert(20); 
    AvlTree t5;
    t5.Insert(10); t5.Insert(5); t5.Insert(15); t5.Insert(3); t5.Insert(7);
    t5.Remove(5); 
    EXPECT_TRUE(t5.Find(7));
}

TEST(AvlTreeTest, Serialization) {
    AvlTree tree1;
    tree1.Insert(10);
    tree1.Insert(5);
    tree1.Insert(15);
    
    std::stringstream ssBin;
    tree1.SaveBin(ssBin);
    AvlTree tree2;
    tree2.LoadBin(ssBin);
    EXPECT_TRUE(tree2.Find(10));
    
    std::stringstream ssText;
    tree1.SaveText(ssText);
    AvlTree tree3;
    tree3.LoadText(ssText);
    EXPECT_TRUE(tree3.Find(15));
}

TEST(AvlTreeTest, ReadAndAssign) {
    testing::internal::CaptureStdout();
    AvlTree tree1;
    tree1.Insert(10);
    tree1.Read();
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_EQ(output, "10 \n");

    AvlTree tree2;
    tree2 = tree1;
    EXPECT_TRUE(tree2.Find(10));
}