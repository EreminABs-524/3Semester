#include <gtest/gtest.h>
#include <fstream>
#include "Stack.h"
#include "Queue.h"

TEST(StackTest, PushPop) {
    Stack st;
    st.push("A");
    st.push("B");
    EXPECT_EQ(st.top(), "B");
    EXPECT_EQ(st.pop(), "B");
    EXPECT_EQ(st.pop(), "A");
    EXPECT_TRUE(st.empty());
    EXPECT_EQ(st.pop(), "EMPTY");
}

TEST(StackTest, SerializationText) {
    Stack st1;
    st1.push("1");
    st1.push("2");
    st1.serializeText("test_stack.txt");

    Stack st2;
    st2.deserializeText("test_stack.txt");
    EXPECT_EQ(st2.getSize(), 2);
    EXPECT_EQ(st2.top(), "2");
    std::remove("test_stack.txt");
}

TEST(StackTest, SerializationBinary) {
    Stack st1;
    st1.push("bin1");
    st1.push("bin2");
    st1.serializeBinary("test_stack.bin");

    Stack st2;
    st2.deserializeBinary("test_stack.bin");
    EXPECT_EQ(st2.getSize(), 2);
    EXPECT_EQ(st2.top(), "bin2");
    std::remove("test_stack.bin");
}

TEST(QueueTest, PushPop) {
    Queue q;
    q.push("A");
    q.push("B");
    EXPECT_EQ(q.front(), "A");
    EXPECT_EQ(q.pop(), "A");
    EXPECT_EQ(q.pop(), "B");
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(q.pop(), "EMPTY");
}

TEST(QueueTest, SerializationText) {
    Queue q1;
    q1.push("X");
    q1.push("Y");
    q1.serializeText("test_queue.txt");

    Queue q2;
    q2.deserializeText("test_queue.txt");
    EXPECT_EQ(q2.getSize(), 2);
    EXPECT_EQ(q2.front(), "X");
    std::remove("test_queue.txt");
}

TEST(QueueTest, SerializationBinary) {
    Queue q1;
    q1.push("bin1");
    q1.push("bin2");
    q1.serializeBinary("test_queue.bin");

    Queue q2;
    q2.deserializeBinary("test_queue.bin");
    EXPECT_EQ(q2.getSize(), 2);
    EXPECT_EQ(q2.front(), "bin1");
    std::remove("test_queue.bin");
}