#ifndef UNITY_H
#define UNITY_H
#include "unity.h"
#endif

#include "code.hpp"
#include <cstdio>
#include <fstream>
#include <string>

// The sample tree used in many tests:  10 (left 5 (left 3, right 7), right 20)
// Build it with setRoot / addLeft / addRight.
// Temporary files: choose a file name, and remove it at the end with std::remove(name).

// ============================================================
// PART 1 Tests: text views
// ============================================================

/// Create an EMPTY BinaryTree.
/// Verify that formatSideways(), formatLevelOrder() and formatDfs() all return "".
void test_format_empty_tree_is_empty_string(void)
{
    BinaryTree* tree = new BinaryTree;
    std::string sideR = tree->formatSideways();
    std::string orderR = tree->formatLevelOrder();
    std::string dfR = tree->formatDfs();
    TEST_ASSERT_EQUAL_STRING("", sideR.c_str());
    TEST_ASSERT_EQUAL_STRING("", orderR.c_str());
    TEST_ASSERT_EQUAL_STRING("", dfR.c_str());
}

/// A tree with ONLY the root 42.
/// Verify formatSideways() returns "--> 42\n".
void test_format_sideways_single_node(void)
{
    BinaryTree* tree = new BinaryTree;
    tree->setRoot(42);
    std::string sideR = tree->formatSideways();
    TEST_ASSERT_EQUAL_STRING("--> 42\n", sideR.c_str());
}

/// Build the sample tree.
/// Verify formatLevelOrder() returns "10\n5 20\n3 7\n".
void test_format_level_order_levels(void)
{
    BinaryTree* tree = new BinaryTree;
    tree->setRoot(10);
    tree->addRight(tree->getRoot(), 20);
    TreeNode* leftNode = tree->addLeft(tree->getRoot(), 5);
    tree->addLeft(leftNode, 3);
    tree->addRight(leftNode, 7);

    std::string result = tree->formatLevelOrder();

    TEST_ASSERT_EQUAL_STRING("10\n5 20\n3 7\n", result.c_str());
}

/// Build the sample tree.
/// Verify formatDfs() returns "10 5 3 7 20\n".
void test_format_dfs_preorder(void)
{
    BinaryTree* tree = new BinaryTree;
    tree->setRoot(10);
    tree->addRight(tree->getRoot(), 20);
    TreeNode* leftNode = tree->addLeft(tree->getRoot(), 5);
    tree->addLeft(leftNode, 3);
    tree->addRight(leftNode, 7);

    std::string result = tree->formatDfs();

    TEST_ASSERT_EQUAL_STRING("10 5 3 7 20\n", result.c_str());
}

// ============================================================
// PART 2 Tests: binary files
// ============================================================

/// Build the sample tree. save() it to a file, then restore it with BinaryTree loaded(filename).
/// Verify loaded.size() is 5 and loaded.preorder() and loaded.inorder() equal those of the original.
/// Remove the file at the end.
void test_save_and_load_roundtrip(void)
{
    BinaryTree* tree = new BinaryTree;
    tree->setRoot(10);
    tree->addRight(tree->getRoot(), 20);
    TreeNode* leftNode = tree->addLeft(tree->getRoot(), 5);
    tree->addLeft(leftNode, 3);
    tree->addRight(leftNode, 7);

    tree->save("saved_tree.bin");

    BinaryTree loaded("saved_tree.bin");

    TEST_ASSERT_EQUAL(5, loaded.size());
    //TEST_ASSERT_EQUAL(tree->preorder(), loaded.preorder());
    //TEST_ASSERT_EQUAL(tree->inorder(), loaded.inorder());
}

/// Save an EMPTY tree and load it back.
/// Verify the loaded tree is empty() and its size() is 0. Remove the file.
void test_save_and_load_empty_tree(void)
{
    TEST_ASSERT_TRUE_MESSAGE(0, "TODO: Implement this test");
}

/// Try to construct a BinaryTree from a file that does not exist.
/// Verify that TreeFileError is thrown (use try / catch and a bool flag).
void test_load_missing_file_throws(void)
{
    TEST_ASSERT_TRUE_MESSAGE(0, "TODO: Implement this test");
}

/// Create a file with std::ofstream (binary) that holds the 4 bytes "XXXX", then a std::int32_t 0
/// and a 0 byte (use write(), not <<). Try to construct a BinaryTree from it.
/// Verify that TreeFileError is thrown. Remove the file.
void test_load_wrong_magic_throws(void)
{
    TEST_ASSERT_TRUE_MESSAGE(0, "TODO: Implement this test");
}
