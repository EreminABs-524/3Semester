#include <gtest/gtest.h>
#include <fstream>
#include <chrono>
#include "Array.h"

TEST(ArrayTest, PushAndLen) {
    Array arr;
    EXPECT_EQ(arr.len(), 0);
    arr.push("apple");
    arr.push("banana");
    EXPECT_EQ(arr.len(), 2);
}

TEST(ArrayTest, GetAndReplace) {
    Array arr;
    arr.push("A");
    arr.push("B");
    EXPECT_EQ(arr.get(0), "A");
    EXPECT_EQ(arr.get(1), "B");
    EXPECT_EQ(arr.get(5), "ERROR");
    arr.replace(0, "X");
    EXPECT_EQ(arr.get(0), "X");
    EXPECT_FALSE(arr.replace(10, "Y"));
}

TEST(ArrayTest, Del) {
    Array arr;
    arr.push("A");
    arr.push("B");
    arr.push("C");
    EXPECT_TRUE(arr.del(1));
    EXPECT_EQ(arr.len(), 2);
    EXPECT_EQ(arr.get(1), "C");
    EXPECT_FALSE(arr.del(10));
    EXPECT_FALSE(arr.del(-1));
}

TEST(ArrayTest, PushTriggersResize) {
    Array arr;
    for (int i = 0; i < 100; ++i) {
        arr.push(std::to_string(i));
    }
    EXPECT_EQ(arr.len(), 100);
    EXPECT_EQ(arr.get(99), "99");
}

TEST(ArrayTest, Print) {
    Array arr;
    arr.push("A");
    arr.push("B");
    testing::internal::CaptureStdout();
    arr.print();
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("A"), std::string::npos);
    EXPECT_NE(out.find("B"), std::string::npos);
}

TEST(ArrayTest, SerializationText) {
    Array arr1;
    arr1.push("hello");
    arr1.push("world");
    arr1.serializeText("test_arr.txt");

    Array arr2;
    arr2.deserializeText("test_arr.txt");
    EXPECT_EQ(arr2.len(), 2);
    EXPECT_EQ(arr2.get(0), "hello");
    EXPECT_EQ(arr2.get(1), "world");
    std::remove("test_arr.txt");
}

TEST(ArrayTest, SerializationBinary) {
    Array arr1;
    arr1.push("bin1");
    arr1.push("bin2");
    arr1.serializeBinary("test_arr.bin");

    Array arr2;
    arr2.deserializeBinary("test_arr.bin");
    EXPECT_EQ(arr2.len(), 2);
    EXPECT_EQ(arr2.get(0), "bin1");
    EXPECT_EQ(arr2.get(1), "bin2");
    std::remove("test_arr.bin");
}

TEST(ArrayTest, BenchmarkPush) {
    Array arr;
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 100000; ++i) {
        arr.push("bench");
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Array Benchmark: 100k pushes in " << duration.count() << " ms\n";
    EXPECT_EQ(arr.len(), 100000);
}

TEST(ArrayTest, MoveConstructor) {
    Array a;
    a.push("x");
    a.push("y");

    Array b(std::move(a));          // вызов конструктора перемещения

    EXPECT_EQ(b.len(), 2);
    EXPECT_EQ(b.get(0), "x");
    EXPECT_EQ(b.get(1), "y");
    EXPECT_EQ(a.len(), 0);          // перемещённый объект очищен
}

TEST(ArrayTest, MoveAssignment) {
    Array a;
    a.push("p");
    a.push("q");
    a.push("r");

    Array b;
    b.push("old");

    b = std::move(a);               // вызов оператора перемещения

    EXPECT_EQ(b.len(), 3);
    EXPECT_EQ(b.get(0), "p");
    EXPECT_EQ(b.get(2), "r");
    EXPECT_EQ(a.len(), 0);
}

TEST(ArrayTest, InsertInMiddle) {
    Array a;
    a.push("1");
    a.push("3");

    a.insert(1, "2");               // сдвиг элементов вправо

    EXPECT_EQ(a.len(), 3);
    EXPECT_EQ(a.get(0), "1");
    EXPECT_EQ(a.get(1), "2");
    EXPECT_EQ(a.get(2), "3");
}

TEST(ArrayTest, InsertAtHeadAndEnd) {
    Array a;
    a.push("b");

    a.insert(0, "a");               // вставка в голову
    a.insert(a.len(), "c");         // вставка в хвост (idx == size)

    EXPECT_EQ(a.get(0), "a");
    EXPECT_EQ(a.get(2), "c");
}

TEST(ArrayTest, InsertInvalidIndex) {
    Array a;
    a.push("x");

    a.insert(5, "y");               // выход за правую границу -> return
    a.insert(-1, "z");              // выход за левую границу -> return

    EXPECT_EQ(a.len(), 1);
    EXPECT_EQ(a.get(0), "x");
}