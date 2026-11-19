
#include "BST.h"
#include "TreeUtils.h"
#include <iostream>
using namespace std;

BST::BST()
{
    root = nullptr;
}

BST::~BST()
{
    destroy(root);
}

bool BST::insert(int value)
{
    bool inserted = false;
    root = insertInto(root, value, inserted);
    return inserted;
}

TreeNode* BST::insertInto(TreeNode* node, int value, bool& inserted)
{
    if (node == nullptr)
    {
        inserted = true;
        return makeNode(value);
    }

    if (value < node->data)
        node->left = insertInto(node->left, value, inserted);
    else if (value > node->data)
        node->right = insertInto(node->right, value, inserted);

    return node;
}

bool BST::find(int value) const
{
    TreeNode* current = root;

    while (current != nullptr)
    {
        if (value == current->data)
            return true;

        if (value < current->data)
            current = current->left;
        else
            current = current->right;
    }

    return false;
}

bool BST::findMin(int& value) const
{
    if (root == nullptr)
        return false;

    TreeNode* current = root;
    while (current->left != nullptr)
        current = current->left;

    value = current->data;
    return true;
}

bool BST::findMax(int& value) const
{
    if (root == nullptr)
        return false;

    TreeNode* current = root;
    while (current->right != nullptr)
        current = current->right;

    value = current->data;
    return true;
}

bool BST::remove(int value)
{
    bool removed = false;
    root = removeFrom(root, value, removed);
    return removed;
}

TreeNode* BST::removeFrom(TreeNode* node, int value, bool& removed)
{
    if (node == nullptr)
        return nullptr;

    if (value < node->data)
    {
        node->left = removeFrom(node->left, value, removed);
    }
    else if (value > node->data)
    {
        node->right = removeFrom(node->right, value, removed);
    }
    else
    {
        removed = true;

        if (node->left == nullptr)
        {
            TreeNode* temp = node->right;
            delete node;
            return temp;
        }

        if (node->right == nullptr)
        {
            TreeNode* temp = node->left;
            delete node;
            return temp;
        }

        TreeNode* successor = node->right;
        while (successor->left != nullptr)
            successor = successor->left;

        node->data = successor->data;
        bool ignored = false;
        node->right = removeFrom(node->right, successor->data, ignored);
    }

    return node;
}

void BST::preorder() const { ::preorder(root); }
void BST::inorder() const { ::inorder(root); }
void BST::postorder() const { ::postorder(root); }
int BST::height() const { return ::height(root); }
bool BST::isBalanced() const { return ::isBalanced(root); }
bool BST::isEmpty() const { return root == nullptr; }
