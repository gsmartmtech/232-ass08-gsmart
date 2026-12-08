// ============================================================
// CSCI 232 Assignment 08 – Binary Tree: Text Views and Binary Files
// Student Implementation
// ============================================================

#include "code.hpp"
#include <format>
#include <queue>
#include <stack>

// Uncomment the author block below and fill in your name:

std::string AUTHOR_NAME       = "Garrett Smart";
std::string AUTHOR_AUTHORSHIP = "I acknowledge that I have worked on this assignment independently, except where explicitly noted and referenced. Any collaboration or use of external resources has been properly cited. I am fully aware of the consequences of academic dishonesty and agree to abide by the university's academic integrity policy.";

// ===== BEGIN PART 1 (do not remove this marker) =====
// ============================================================
// PART 1: Text views of the tree
// ============================================================
// Return std::string, never print. Build text with std::format, std::to_string and +=.

/// Public entry point: check indent, create the result string, call sidewaysFrom.
/// Throws std::invalid_argument if indent is negative.
std::string BinaryTree::formatSideways(int indent) const
{
    if (indent < 0)
    {
        throw std::invalid_argument("ident can not be negative");
    }
    std::string resultStr = "";
    this->sidewaysFrom(this->getRoot(), 0, indent, resultStr);

    return resultStr;
}

/// Recursive helper: right subtree first, then the node, then the left subtree.
/// A node at depth 'depth' is printed as  (depth * indent spaces) + "--> " + value + "\n".
void BinaryTree::sidewaysFrom(const TreeNode *node, int depth, int indent, std::string &out)
{
    if (node == nullptr)
    {
        return;
    }
    sidewaysFrom(node->getRight(), depth+1, indent, out);
    
    out += std::format("{}--> {}\n", std::string(depth*indent, ' '), std::to_string(node->getValue()));

    sidewaysFrom(node->getLeft(), depth+1, indent, out);
}

/// One line per level, values separated by ONE space. Use std::queue<const TreeNode *>.
/// Hint: at the start of every level, q.size() is the number of nodes on that level.
/// Skeleton:  push the root; while the queue is not empty: levelSize = q.size();
///            repeat levelSize times: take the front, pop it, append its value to the line,
///            push its left and right child (when they exist); then append the line and '\n'.
std::string BinaryTree::formatLevelOrder() const
{
    std::string line = "";
    if (this->empty() != true)
    {
        std::queue<const TreeNode*> q;
        q.push(this->getRoot());
        while (!q.empty())
        {
            int levelSize = q.size();
            for (int i = 0; i < levelSize; i++)
            {
                int result = q.front()->value;
                const TreeNode* node = q.front();
                q.pop();
                line.append(std::to_string(result));
                if (node->getLeft() != nullptr)
                {
                    q.push(node->getLeft());
                }
                if (node->getRight() != nullptr)
                {
                    q.push(node->getRight());
                }
                if (levelSize > 1 && i != levelSize - 1)
                {
                    line.append(" ");
                }
                else
                {
                    line.append("\n");   
                }
            }
        }
    }
    return line;
}

/// Preorder in ONE line, values separated by ONE space. Use std::stack<const TreeNode *>.
/// Skeleton: the same loop as the level order, with a stack: take the top, pop it, append its
/// value, push the RIGHT child, then push the LEFT child (LIFO: the left one comes out first).
std::string BinaryTree::formatDfs() const
{
    std::string line = "";
    if (this->empty() != true)
    {
        std::stack<const TreeNode*> s;
        s.push(this->getRoot());
        while (!s.empty())
        {
            int result = s.top()->value;
            const TreeNode* node = s.top();
            s.pop();
            line.append(std::to_string(result));
            if (node->getRight() != nullptr)
            {
                s.push(node->getRight());
            }
            if (node->getLeft() != nullptr)
            {
                s.push(node->getLeft());
            }
            if (!s.empty())
            {
                line.append(" ");
            }
        }
        line.append("\n");
    }
    return line;
}
// ===== END PART 1 (do not remove this marker) =====

// ===== BEGIN PART 2 (do not remove this marker) =====
// ============================================================
// PART 2: Binary serialization (write / read, no << and no >>)
// ============================================================

/// Writes ONE position: a 0 byte for a missing child, or a 1 byte + the value (std::int32_t)
/// + the left subtree + the right subtree. Recursive, preorder.
void BinaryTree::writeNode(const TreeNode *node, std::ofstream &out)
{
    if (node == nullptr)
    {
        std::uint8_t nodeEmpty = 0;
        out.write(reinterpret_cast<char*>(&nodeEmpty), 1);
    }
    else
    {
        std::uint8_t addOne = 1;
        out.write(reinterpret_cast<char*>(&addOne), 1);
        std::uint32_t valueToAdd = node->value;
        out.write(reinterpret_cast<char*>(&valueToAdd), sizeof(valueToAdd));
        writeNode(node->getLeft(), out);
        writeNode(node->getRight(), out);
    }
}

/// Opens the file (std::ios::binary), writes kMagic, the count as std::int32_t, then the body.
/// Throws TreeFileError if the file cannot be opened or if writing fails (flush, then check the stream).
void BinaryTree::save(const std::string &filename) const
{
    std::ifstream inputFile(filename, std::ios::binary);
}

/// Reads ONE position into 'slot'. Check the stream after EVERY read. Reject a marker that is
/// neither 0 nor 1 and a body with more nodes than announced. Link the new node into the tree
/// (slot = node) BEFORE reading its children, and set its parentPtr.
void BinaryTree::readNode(std::ifstream &in, TreeNode *parentPtr, TreeNode *&slot,
                          std::int32_t &nodesRead, std::int32_t expectedCount)
{
    // TODO: implement
}

/// Restoring constructor. Open the file, check the magic and the count, read the body with
/// readNode, check that nodesRead equals the announced count. Any problem: throw TreeFileError.
/// A half-built tree must be destroyed (try / catch (...) { destroy(newRoot); throw; }).
BinaryTree::BinaryTree(const std::string &filename) : rootPtr(nullptr), count(0)
{
    // TODO: implement
}
// ===== END PART 2 (do not remove this marker) =====
