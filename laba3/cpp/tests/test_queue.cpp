#include <gtest/gtest.h>
#include <sstream>
#include <string>
#include "Queue.h"

TEST(QueueTest, PushPopFront) {
    Queue q;
    EXPECT_EQ(q.front(), "EMPTY");
    EXPECT_EQ(q.pop(), "EMPTY");
    q.push("A"); q.push("B");
    EXPECT_EQ(q.front(), "A");
    EXPECT_EQ(q.pop(), "A");
    EXPECT_EQ(q.pop(), "B");
    EXPECT_EQ(q.pop(), "EMPTY");
}

TEST(QueueTest, PrintSaveLoad) {
    Queue q;
    q.push("A"); q.push("B"); q.push("C");
    q.print();
    std::stringstream ss;
    q.save(ss);
    int n; ss >> n;
    Queue q2;
    q2.load(ss, n);
    EXPECT_EQ(q2.front(), "A");
    EXPECT_EQ(q2.pop(), "A");
}

TEST(QueueTest, Destructor) {
    {
        Queue q;
        for (int i = 0; i < 20; ++i) q.push(std::to_string(i));
    }
    SUCCEED();
}