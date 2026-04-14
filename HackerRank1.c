#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* insert(Node* root, int data) {
    if (root == NULL) {
        return createNode(data);
    }
    
    if (data < root->data) {
        root->left = insert(root->left, data);
    } else if (data > root->data) {
        root->right = insert(root->right, data);
    }
    
    return root;
}

Node* findMin(Node* root) {
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

Node* delete(Node* root, int data) {
    if (root == NULL) {
        return NULL;
    }
    
    if (data < root->data) {
        root->left = delete(root->left, data);
    } else if (data > root->data) {
        root->right = delete(root->right, data);
    } else {
        if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp;
        }
        
        Node* minRight = findMin(root->right);
        root->data = minRight->data;
        root->right = delete(root->right, minRight->data);
    }
    
    return root;
}

void inorderTraversal(Node* root) {
    if (root == NULL) {
        return;
    }
    
    inorderTraversal(root->left);
    printf("%d ", root->data);
    inorderTraversal(root->right);
}

void freeTree(Node* root) {
    if (root == NULL) {
        return;
    }
    
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    int n;
    scanf("%d", &n);
    
    // Handle invalid input
    if (n <= 0) {
        printf("Invalid input.\n");
        return 0;
    }
    
    Node* root = NULL;
    
    // Insert initial nodes
    for (int i = 0; i < n; i++) {
        int data;
        scanf("%d", &data);
        root = insert(root, data);
    }
    
    // Insert additional node
    int insertNode;
    scanf("%d", &insertNode);
    root = insert(root, insertNode);
    
    // Delete node
    int deleteNode;
    scanf("%d", &deleteNode);
    root = delete(root, deleteNode);
    
    // Print sorted output
    printf("Current File Index sorted in ascending order: ");
    inorderTraversal(root);
    printf("\n");
    
    // Free memory
    freeTree(root);
    
    return 0;
}