#include <gtest/gtest.h>
#include <fstream>
#include <chrono>
#include "BST.h"

TEST(BSTTest, InsertAndSearch) {
    BST tree;
    EXPECT_EQ(tree.insert(10), 1);
    EXPECT_EQ(tree.insert(5), 2);
    EXPECT_EQ(tree.insert(15), 2);
    EXPECT_TRUE(tree.search(5));
    EXPECT_TRUE(tree.search(15));
    EXPECT_FALSE(tree.search(20));
}

TEST(BSTTest, Duplicate) {
    BST tree;
    tree.insert(10);
    EXPECT_EQ(tree.insert(10), -1);
}

TEST(BSTTest, IsFull) {
    BST tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    EXPECT_TRUE(tree.isFull());
    tree.insert(3);
    EXPECT_FALSE(tree.isFull());
}

TEST(BSTTest, PrintEmpty) {
    BST tree;
    testing::internal::CaptureStdout();
    tree.print();
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("EMPTY"), std::string::npos);
}

TEST(BSTTest, PrintLevelOrder) {
    BST tree;
    tree.insert(4);
    tree.insert(2);
    tree.insert(6);
    tree.insert(1);
    tree.insert(3);
    tree.insert(5);
    tree.insert(7);
    testing::internal::CaptureStdout();
    tree.print();
    std::string out = testing::internal::GetCapturedStdout();
    EXPECT_NE(out.find("4"), std::string::npos);
}

TEST(BSTTest, SerializationText) {
    BST tree1;
    tree1.insert(10);
    tree1.insert(5);
    tree1.insert(15);
    tree1.serializeText("test_bst.txt");

    BST tree2;
    tree2.deserializeText("test_bst.txt");
    EXPECT_TRUE(tree2.search(10));
    EXPECT_TRUE(tree2.search(5));
    EXPECT_TRUE(tree2.search(15));
    std::remove("test_bst.txt");
}

TEST(BSTTest, SerializationBinary) {
    BST tree1;
    tree1.insert(10);
    tree1.insert(5);
    tree1.serializeBinary("test_bst.bin");

    BST tree2;
    tree2.deserializeBinary("test_bst.bin");
    EXPECT_TRUE(tree2.search(10));
    EXPECT_TRUE(tree2.search(5));
    std::remove("test_bst.bin");
}

TEST(BSTTest, BenchmarkInsert) {
    BST tree;
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < 10000; ++i) {
        tree.insert(i);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "BST Benchmark: 10k inserts in " << duration.count() << " ms\n";
    EXPECT_TRUE(tree.search(5000));
}