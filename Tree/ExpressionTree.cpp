
#include "ExpressionTree.h"
#include <iostream>
#include <sstream>
#include <stack>
#include <stdexcept>
using namespace std;

bool isOperator(const string& token)
{
    return token == "+" || token == "-" ||
        token == "*" || token == "/";
}

ExprNode* buildFromPostfix(const string& postfix)
{
    stack<ExprNode*> st;
    stringstream ss(postfix);
    string token;

    while (ss >> token)
    {
        ExprNode* node = new ExprNode{ token, nullptr, nullptr };

        if (isOperator(token))
        {
            if (st.size() < 2)
            {
                delete node;
                while (!st.empty())
                {
                    destroyExpr(st.top());
                    st.pop();
                }
                throw runtime_error("Invalid postfix expression");
            }

            node->right = st.top();
            st.pop();

            node->left = st.top();
            st.pop();
        }

        st.push(node);
    }

    if (st.empty())
        return nullptr;

    if (st.size() != 1)
    {
        while (!st.empty())
        {
            destroyExpr(st.top());
            st.pop();
        }
        throw runtime_error("Invalid postfix expression");
    }

    return st.top();
}

void printPrefix(const ExprNode* node)
{
    if (node == nullptr)
        return;

    cout << node->data << " ";
    printPrefix(node->left);
    printPrefix(node->right);
}

void printPostfix(const ExprNode* node)
{
    if (node == nullptr)
        return;

    printPostfix(node->left);
    printPostfix(node->right);
    cout << node->data << " ";
}

void printInfix(const ExprNode* node)
{
    if (node == nullptr)
        return;

    if (!isOperator(node->data))
    {
        cout << node->data;
        return;
    }

    cout << "(";
    printInfix(node->left);
    cout << " " << node->data << " ";
    printInfix(node->right);
    cout << ")";
}

double evaluate(const ExprNode* node)
{
    if (node == nullptr)
        throw runtime_error("Empty expression");

    if (!isOperator(node->data))
        return stod(node->data);

    double left = evaluate(node->left);
    double right = evaluate(node->right);

    if (node->data == "+")
        return left + right;

    if (node->data == "-")
        return left - right;

    if (node->data == "*")
        return left * right;

    if (right == 0)
        throw runtime_error("Division by zero");

    return left / right;
}

void destroyExpr(ExprNode* node)
{
    if (node == nullptr)
        return;

    destroyExpr(node->left);
    destroyExpr(node->right);
    delete node;
}
