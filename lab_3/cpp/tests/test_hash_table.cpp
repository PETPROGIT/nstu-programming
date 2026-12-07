#include <gtest/gtest.h>
#include <sstream>
#include "HashTable.h"

TEST(HashTableTest, BasicOperations) {
    HashTable ht(16, HashTable::Method::LINEAR);
    std::string val;
    EXPECT_FALSE(ht.Find("k1", val));
    ht.Insert("k1", "v1");
    ht.Insert("k2", "v2");
    ht.Insert("k1", "v3");
    EXPECT_TRUE(ht.Find("k1", val));
    EXPECT_EQ(val, "v3");
    EXPECT_EQ(ht.Remove("k1"), "v3");
    EXPECT_EQ(ht.Remove("k1"), "");
    EXPECT_FALSE(ht.Find("k1", val));
}

TEST(HashTableTest, ResizeAndCollisions) {
    HashTable ht(4, HashTable::Method::DOUBLE);
    for (int i = 0; i < 20; ++i) {
        ht.Insert("key" + std::to_string(i), "val" + std::to_string(i));
    }
    std::string val;
    EXPECT_TRUE(ht.Find("key19", val));
    EXPECT_EQ(val, "val19");
    
    HashTable ht2(4, HashTable::Method::LINEAR);
    ht2.Insert("A", "1"); 
    ht2.Insert("Q", "2"); 
    EXPECT_TRUE(ht2.Find("Q", val));
}

TEST(HashTableTest, Serialization) {
    HashTable ht1(16, HashTable::Method::DOUBLE);
    ht1.Insert("A", "1");
    ht1.Insert("B", "2");
    
    std::stringstream ssBin;
    ht1.SaveBin(ssBin);
    HashTable ht2;
    ht2.LoadBin(ssBin);
    std::string val;
    EXPECT_TRUE(ht2.Find("A", val));
    EXPECT_EQ(val, "1");

    std::stringstream ssText;
    ht1.SaveText(ssText);
    HashTable ht3;
    ht3.LoadText(ssText);
    EXPECT_TRUE(ht3.Find("B", val));
    EXPECT_EQ(val, "2");
}

TEST(HashTableTest, CopyAndAssign) {
    HashTable ht1(8, HashTable::Method::LINEAR);
    ht1.Insert("A", "1");
    ht1.Insert("B", "2");

    HashTable ht2 = ht1;
    std::string val;
    EXPECT_TRUE(ht2.Find("A", val));
    EXPECT_EQ(val, "1");

    HashTable ht3(16, HashTable::Method::DOUBLE);
    ht3 = ht1;
    EXPECT_TRUE(ht3.Find("B", val));
    EXPECT_EQ(val, "2");
}

TEST(HashTableTest, TombstoneReuse) {
    HashTable ht(16, HashTable::Method::LINEAR);
    ht.Insert("A", "1");
    ht.Remove("A");
    ht.Insert("B", "2");
    std::string val;
    EXPECT_TRUE(ht.Find("B", val));
    EXPECT_EQ(val, "2");
}