#include <gtest/gtest.h>
#include <fstream>
#include "HashTable.h"

TEST(HashTableChainingTest, InsertGet) {
    HashTableChaining ht;
    ht.insert("apple", "red");
    ht.insert("banana", "yellow");
    EXPECT_EQ(ht.get("apple"), "red");
    EXPECT_EQ(ht.get("banana"), "yellow");
    EXPECT_EQ(ht.get("grape"), "NOT_FOUND");
}

TEST(HashTableChainingTest, Remove) {
    HashTableChaining ht;
    ht.insert("key1", "val1");
    EXPECT_TRUE(ht.remove("key1"));
    EXPECT_EQ(ht.get("key1"), "NOT_FOUND");
    EXPECT_FALSE(ht.remove("key1"));
}

TEST(HashTableChainingTest, Print) {
    HashTableChaining ht;
    ht.insert("k1", "v1");
    ht.insert("k2", "v2");
    testing::internal::CaptureStdout();
    ht.print();
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("k1"), std::string::npos);
}

TEST(HashTableChainingTest, SerializationText) {
    HashTableChaining ht1;
    ht1.insert("k1", "v1");
    ht1.insert("k2", "v2");
    ht1.serializeText("test_ht.txt");

    HashTableChaining ht2;
    ht2.deserializeText("test_ht.txt");
    EXPECT_EQ(ht2.get("k1"), "v1");
    std::remove("test_ht.txt");
}

TEST(HashTableChainingTest, SerializationBinary) {
    HashTableChaining ht1;
    ht1.insert("bin1", "val1");
    ht1.serializeBinary("test_ht.bin");

    HashTableChaining ht2;
    ht2.deserializeBinary("test_ht.bin");
    EXPECT_EQ(ht2.get("bin1"), "val1");
    std::remove("test_ht.bin");
}

TEST(HashTableCuckooTest, InsertGet) {
    HashTableCuckoo ht;
    ht.insert("cat", "meow");
    ht.insert("dog", "woof");
    EXPECT_EQ(ht.get("cat"), "meow");
    EXPECT_EQ(ht.get("dog"), "woof");
    EXPECT_EQ(ht.get("bird"), "NOT_FOUND");
}

TEST(HashTableCuckooTest, Remove) {
    HashTableCuckoo ht;
    ht.insert("key1", "val1");
    EXPECT_TRUE(ht.remove("key1"));
    EXPECT_EQ(ht.get("key1"), "NOT_FOUND");
    EXPECT_FALSE(ht.remove("key1"));
}

TEST(HashTableCuckooTest, Print) {
    HashTableCuckoo ht;
    ht.insert("a", "1");
    ht.insert("b", "2");
    testing::internal::CaptureStdout();
    ht.print();
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("Table 1"), std::string::npos);
}

TEST(HashTableCuckooTest, SerializationText) {
    HashTableCuckoo ht1;
    ht1.insert("k1", "v1");
    ht1.serializeText("test_cuckoo.txt");

    HashTableCuckoo ht2;
    ht2.deserializeText("test_cuckoo.txt");
    EXPECT_EQ(ht2.get("k1"), "v1");
    std::remove("test_cuckoo.txt");
}

TEST(HashTableCuckooTest, SerializationBinary) {
    HashTableCuckoo ht1;
    ht1.insert("bin1", "val1");
    ht1.serializeBinary("test_cuckoo.bin");

    HashTableCuckoo ht2;
    ht2.deserializeBinary("test_cuckoo.bin");
    EXPECT_EQ(ht2.get("bin1"), "val1");
    std::remove("test_cuckoo.bin");
}
TEST(HashTableCuckooTest, EvictionToTable2AndRemoveFromTable2) {
    HashTableCuckoo ht;

    ht.insert("a", "v1");           // a -> Table1[9]
    ht.insert("l", "v2");           // l конфликтует в Table1[9]:
                                    //   swap в T1 -> a вытесняется в Table2[6]

    ASSERT_EQ(ht.get("l"), "v2");   // l теперь в Table1[9]
    ASSERT_EQ(ht.get("a"), "v1");   // a найдена во Table2[6]

    ASSERT_TRUE(ht.remove("a"));    // удаление из Table2 (красная ветка remove)
    ASSERT_EQ(ht.get("a"), "NOT_FOUND");

    ht.insert("w", "v3");           // w конфликтует с l в T1[9];
                                    // вытесненный l идёт в T2[6], но слот занят ->
                                    // второй std::swap (красная ветка insert)
}

TEST(HashTableCuckooTest, BasicInsertGetRemove) {
    HashTableCuckoo ht;

    ht.insert("cat", "meow");
    ht.insert("dog", "woof");

    EXPECT_EQ(ht.get("cat"), "meow");
    EXPECT_EQ(ht.get("dog"), "woof");
    EXPECT_EQ(ht.get("bird"), "NOT_FOUND");

    EXPECT_TRUE(ht.remove("cat"));
    EXPECT_FALSE(ht.remove("cat"));
    EXPECT_EQ(ht.get("cat"), "NOT_FOUND");
}