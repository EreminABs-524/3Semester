#include <gtest/gtest.h>
#include <fstream>
#include "SinglyList.h"

TEST(SinglyListTest, PushHeadTail) {
    SinglyList list;
    list.pushTail("A");
    list.pushTail("B");
    list.pushHead("X");
    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.getHead(), "X");
    EXPECT_EQ(list.getTail(), "B");
    EXPECT_EQ(list.getIndex(1), "A");
}

TEST(SinglyListTest, PushBeforeAfter) {
    SinglyList list;
    list.pushTail("A");
    list.pushTail("B");
    list.pushTail("C");
    list.pushBefore("B", "X");
    EXPECT_EQ(list.getIndex(1), "X");
    list.pushAfter("B", "Y");
    EXPECT_EQ(list.getIndex(3), "Y");
}

TEST(SinglyListTest, PushBeforeHead) {
    SinglyList list;
    list.pushTail("A");
    list.pushBefore("A", "Z");
    EXPECT_EQ(list.getHead(), "Z");
}

TEST(SinglyListTest, PushNotFound) {
    SinglyList list;
    list.pushTail("A");
    // Пытаемся вставить перед/после несуществующего элемента "Q"
    // Методы должны вернуть false, так как элемент не найден
    bool res1 = list.pushBefore("Q", "X");
    bool res2 = list.pushAfter("Q", "Y");
    
    EXPECT_FALSE(res1);
    EXPECT_FALSE(res2);
    
    // Проверяем, что список остался прежним
    EXPECT_EQ(list.getSize(), 1);
    EXPECT_EQ(list.search("X"), -1);
    EXPECT_EQ(list.search("Y"), -1);
}

TEST(SinglyListTest, DelHeadTail) {
    SinglyList list;
    list.pushTail("A");
    list.pushTail("B");
    list.pushTail("C");
    EXPECT_TRUE(list.delHead());
    EXPECT_EQ(list.getHead(), "B");
    EXPECT_TRUE(list.delTail());
    EXPECT_EQ(list.getTail(), "B");
    EXPECT_TRUE(list.delHead());
    EXPECT_FALSE(list.delHead());
    EXPECT_FALSE(list.delTail());
}

TEST(SinglyListTest, DelValue) {
    SinglyList list;
    list.pushTail("A");
    list.pushTail("B");
    EXPECT_TRUE(list.delValue("A"));
    EXPECT_EQ(list.getHead(), "B");
    list.pushTail("C");
    EXPECT_TRUE(list.delValue("C"));
    EXPECT_FALSE(list.delValue("Z"));
}

TEST(SinglyListTest, DelBeforeAfter) {
    SinglyList list;
    list.pushTail("A");
    list.pushTail("B");
    list.pushTail("C");
    list.pushTail("D");
    // Список: [A, B, C, D]

    // Удаляем элемент ПЕРЕД "C" (должен удалиться "B")
    EXPECT_TRUE(list.delBefore("C"));
    EXPECT_EQ(list.getSize(), 3);
    // Список теперь: [A, C, D]
    EXPECT_EQ(list.getIndex(0), "A");
    EXPECT_EQ(list.getIndex(1), "C");  // <-- ИСПРАВЛЕНО: было "A"
    EXPECT_EQ(list.getIndex(2), "D");

    // Удаляем элемент ПОСЛЕ "A" (должен удалиться "C")
    EXPECT_TRUE(list.delAfter("A"));
    EXPECT_EQ(list.getSize(), 2);
    // Список теперь: [A, D]
    EXPECT_EQ(list.getIndex(0), "A");
    EXPECT_EQ(list.getIndex(1), "D");  // <-- ИСПРАВЛЕНО: было "C"
}

TEST(SinglyListTest, Search) {
    SinglyList list;
    list.pushTail("A");
    list.pushTail("B");
    EXPECT_EQ(list.search("B"), 1);
    EXPECT_EQ(list.search("Z"), -1);
}

TEST(SinglyListTest, SerializationText) {
    SinglyList list1;
    list1.pushTail("1");
    list1.pushTail("2");
    list1.serializeText("test_slist.txt");

    SinglyList list2;
    list2.deserializeText("test_slist.txt");
    EXPECT_EQ(list2.getSize(), 2);
    EXPECT_EQ(list2.getHead(), "1");
    std::remove("test_slist.txt");
}

TEST(SinglyListTest, SerializationBinary) {
    SinglyList list1;
    list1.pushTail("X");
    list1.pushTail("Y");
    list1.serializeBinary("test_slist.bin");

    SinglyList list2;
    list2.deserializeBinary("test_slist.bin");
    EXPECT_EQ(list2.getSize(), 2);
    EXPECT_EQ(list2.getHead(), "X");
    std::remove("test_slist.bin");
}