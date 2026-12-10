#include <gtest/gtest.h>
#include <fstream>
#include "DoublyList.h"

TEST(DoublyListTest, PushHeadTail) {
    DoublyList list;
    list.pushTail("1");
    list.pushTail("2");
    list.pushTail("3");
    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.getHead(), "1");
    EXPECT_EQ(list.getTail(), "3");
}

TEST(DoublyListTest, PushBeforeAfter) {
    DoublyList list;
    list.pushTail("A");
    list.pushTail("C");
    list.pushBefore("C", "B");
    EXPECT_EQ(list.getIndex(1), "B");
    list.pushAfter("B", "X");
    EXPECT_EQ(list.getIndex(2), "X");
}

TEST(DoublyListTest, DelHeadTail) {
    DoublyList list;
    list.pushTail("A");
    list.pushTail("B");
    list.pushTail("C");
    EXPECT_TRUE(list.delHead());
    EXPECT_EQ(list.getHead(), "B");
    EXPECT_TRUE(list.delTail());
    EXPECT_EQ(list.getTail(), "B");
    EXPECT_TRUE(list.delHead());
    EXPECT_FALSE(list.delHead());
}

TEST(DoublyListTest, DelValue) {
    DoublyList list;
    list.pushTail("A");
    list.pushTail("B");
    list.pushTail("C");
    EXPECT_TRUE(list.delValue("B"));
    EXPECT_EQ(list.getIndex(1), "C");
    EXPECT_TRUE(list.delValue("A"));
    EXPECT_EQ(list.getHead(), "C");
    EXPECT_FALSE(list.delValue("Z"));
}

TEST(DoublyListTest, DelBeforeAfter) {
    DoublyList list;
    list.pushTail("A");
    list.pushTail("B");
    list.pushTail("C");
    EXPECT_TRUE(list.delBefore("C"));
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_TRUE(list.delAfter("A"));
    EXPECT_EQ(list.getSize(), 1);
}

TEST(DoublyListTest, PrintReverse) {
    DoublyList list;
    list.pushTail("1");
    list.pushTail("2");
    list.pushTail("3");
    testing::internal::CaptureStdout();
    list.printReverse();
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("3"), std::string::npos);
    EXPECT_NE(out.find("1"), std::string::npos);
}

TEST(DoublyListTest, SerializationText) {
    DoublyList list1;
    list1.pushTail("X");
    list1.pushTail("Y");
    list1.serializeText("test_dlist.txt");

    DoublyList list2;
    list2.deserializeText("test_dlist.txt");
    EXPECT_EQ(list2.getSize(), 2);
    EXPECT_EQ(list2.getHead(), "X");
    std::remove("test_dlist.txt");
}

TEST(DoublyListTest, SerializationBinary) {
    DoublyList list1;
    list1.pushTail("bin1");
    list1.pushTail("bin2");
    list1.serializeBinary("test_dlist.bin");

    DoublyList list2;
    list2.deserializeBinary("test_dlist.bin");
    EXPECT_EQ(list2.getSize(), 2);
    EXPECT_EQ(list2.getHead(), "bin1");
    std::remove("test_dlist.bin");
}
TEST(DoublyListTest, PushHeadAndSearch) {
    DoublyList l;

    l.pushTail("B");
    l.pushTail("C");
    l.pushHead("A");                // покрывает pushHead()

    EXPECT_EQ(l.getSize(), 3);
    EXPECT_EQ(l.getHead(), "A");
    EXPECT_EQ(l.getTail(), "C");

    EXPECT_EQ(l.search("B"), 1);    // покрывает цикл поиска
    EXPECT_EQ(l.search("C"), 2);
    EXPECT_EQ(l.search("Z"), -1);   // покрывает return -1
}

TEST(DoublyListTest, PrintNonEmpty) {
    DoublyList l;
    l.pushTail("1");
    l.pushTail("2");

    l.print();                      // покрывает тело цикла print()
    EXPECT_EQ(l.getSize(), 2);
}

TEST(DoublyListTest, PushBeforeHeadElement) {
    DoublyList l;
    l.pushTail("A");
    l.pushTail("B");

    l.pushBefore("A", "X");         // cur->prev == nullptr -> else head = node

    EXPECT_EQ(l.getHead(), "X");
    EXPECT_EQ(l.getIndex(0), "X");
    EXPECT_EQ(l.getIndex(1), "A");
}

TEST(DoublyListTest, PushAfterTailElement) {
    DoublyList l;
    l.pushTail("A");
    l.pushTail("B");

    l.pushAfter("B", "Z");          // cur->next == nullptr -> else tail = node

    EXPECT_EQ(l.getTail(), "Z");
    EXPECT_EQ(l.getIndex(2), "Z");
}