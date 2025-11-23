#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
	int key;
	int height;
	struct Node* left;
	struct Node* right;
} Node;

int max(int a, int b) { return (a > b) ? a : b; }

int height(Node* n) { return n ? n->height : 0; }

Node* newNode(int key) {
	Node* n = (Node*)malloc(sizeof(Node));
	if (!n) {
		fprintf(stderr, "malloc failed\n");
		exit(1);
	}
	n->key = key;
	n->height = 1;
	n->left = n->right = NULL;
	return n;
}

Node* insert(Node* node, int key) {
	if (!node) return newNode(key);

	if (key < node->key) {
		node->left = insert(node->left, key);
	}
	else if (key > node->key) {
		node->right = insert(node->right, key);
	}
	else {
		return node;
	}

	node->height = 1 + max(height(node->left), height(node->right));

	return node;
}

Node* minValueNode(Node* node) {
	Node* cur = node;
	while (cur && cur->left) cur = cur->left;
	return cur;
}

Node* deleteNode(Node* root, int key) {
	if (!root) return root;

	if (key < root->key) {
		root->left = deleteNode(root->left, key);
	}
	else if (key > root->key) {
		root->right = deleteNode(root->right, key);
	}
	else {
		if (!root->left && !root->right) {
			free(root);
			return NULL;
		}
		else if (!root->left || !root->right) {
			Node* child = root->left ? root->left : root->right;
			free(root);
			return child;
		}
		else {
			Node* temp = minValueNode(root->right);
			root->key = temp->key;
			root->right = deleteNode(root->right, temp->key);
		}
	}

	root->height = 1 + max(height(root->left), height(root->right));

	return root;
}

void freeTree(Node* root) {
	if (!root) return;
	freeTree(root->left);
	freeTree(root->right);
	free(root);
}

void preorder_visit(Node* root) {
	if (!root) return;
	printf("VISIT (%d)\n", root->key); fflush(stdout);
	preorder_visit(root->left);
	preorder_visit(root->right);
}

void inorder_visit(Node* root) {
	if (!root) return;
	inorder_visit(root->left);
	printf("VISIT (%d)\n", root->key); fflush(stdout);
	inorder_visit(root->right);
}

void postorder_visit(Node* root) {
	if (!root) return;
	postorder_visit(root->left);
	postorder_visit(root->right);
	printf("VISIT (%d)\n", root->key); fflush(stdout);
}

int main(void) {
	Node* root = NULL;
	int insVals[] = { 20, 4, 15, 70, 84, 25, 13 };
	int insN = (int)(sizeof(insVals) / sizeof(insVals[0]));
	for (int i = 0; i < insN; ++i) {
		printf("INSERT %d\n", insVals[i]); fflush(stdout);
		root = insert(root, insVals[i]);
	}

	int delVals[] = { 70, 15 };
	int delN = (int)(sizeof(delVals) / sizeof(delVals[0]));
	for (int i = 0; i < delN; ++i) {
		printf("DELETE %d\n", delVals[i]); fflush(stdout);
		root = deleteNode(root, delVals[i]);
	}

	printf("TRAVERSAL PREORDER BEGIN\n"); fflush(stdout);
	preorder_visit(root);

	printf("TRAVERSAL INORDER BEGIN\n"); fflush(stdout);
	inorder_visit(root);

	printf("TRAVERSAL POSTORDER BEGIN\n"); fflush(stdout);
	postorder_visit(root);

	freeTree(root);
	return 0;
}
