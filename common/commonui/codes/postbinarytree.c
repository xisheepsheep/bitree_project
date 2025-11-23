#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode
{
    int value;
    struct TreeNode *left, *right;
} TreeNode;

void visit(TreeNode *root)
{
    printf("VISIT %d\n", root->value);
    fflush(stdout);
}

TreeNode *createNode(int value)
{
    TreeNode *newNode = (TreeNode *)malloc(sizeof(TreeNode));
    if (!newNode)
    {
        exit(EXIT_FAILURE);
    }
    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// 二叉排序树插入
TreeNode *insertNode(TreeNode *root, int value)
{
    if (root == NULL)
    {
        printf("INSERT %d\n", value);
        fflush(stdout);
        return createNode(value);
    }
    if (value < root->value)
    {
        root->left = insertNode(root->left, value);
    }
    else
    {
        root->right = insertNode(root->right, value);
    }
    return root;
}

// 后序遍历
void postOrderTraversal(TreeNode *root)
{
    if (root == NULL)
    {
        return;
    }
    postOrderTraversal(root->left);
    postOrderTraversal(root->right);
    visit(root);
}

void freeTree(TreeNode *root)
{
    if (root == NULL)
    {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main()
{
    TreeNode *root = NULL;
    int values[] = {50, 30, 70, 20, 40, 60, 80, 90, 84 ,79};
    int size = sizeof(values) / sizeof(values[0]);

    // 插入节点
    for (int i = 0; i < size; i++)
        root = insertNode(root, values[i]);

    // 后序遍历
    postOrderTraversal(root);
    freeTree(root);
    return 0;
}
