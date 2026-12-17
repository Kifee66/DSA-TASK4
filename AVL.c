#include <iostream>
#include <algorithm>

using namespace std;

// Node structure for the AVL Tree
struct Node {
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int val) : key(val), left(nullptr), right(nullptr), height(1) {}
};

// Returns the height of a node (0 if null)
int getHeight(Node* node) {
    return (node == nullptr) ? 0 : node->height;
}

// Calculates Balance Factor = Height(Left) - Height(Right)
int getBalanceFactor(Node* node) {
    if (node == nullptr) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

// Right Rotation (Corrects Left-Left Imbalance)
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    // Perform rotation
    x->right = y;
    y->left = T2;

    // Update heights
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x; // Return new root
}

// Left Rotation (Corrects Right-Right Imbalance)
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    // Perform rotation
    y->left = x;
    x->right = T2;

    // Update heights
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y; // Return new root
}

// Inserts a new key into the AVL tree and rebalances if necessary
Node* insertNode(Node* node, int key) {
    // Step 1: Perform standard BST insertion
    if (node == nullptr) {
        return new Node(key);
    }

    if (key < node->key) {
        node->left = insertNode(node->left, key);
    } else if (key > node->key) {
        node->right = insertNode(node->right, key);
    } else {
        return node; // Duplicate keys are not permitted
    }

    // Step 2: Update height of the current ancestor node
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    // Step 3: Check balance factor to detect imbalance
    int balance = getBalanceFactor(node);

    // Step 4: Correct imbalance using the 4 standard rotation cases

    // Case 1: Left-Left (LL)
    if (balance > 1 && key < node->left->key) {
        cout << "-> Imbalance (LL) at node " << node->key << ": Applying Right Rotation.\n";
        return rightRotate(node);
    }

    // Case 2: Right-Right (RR)
    if (balance < -1 && key > node->right->key) {
        cout << "-> Imbalance (RR) at node " << node->key << ": Applying Left Rotation.\n";
        return leftRotate(node);
    }

    // Case 3: Left-Right (LR)
    if (balance > 1 && key > node->left->key) {
        cout << "-> Imbalance (LR) at node " << node->key << ": Applying Left-Right Rotation.\n";
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Case 4: Right-Left (RL)
    if (balance < -1 && key < node->right->key) {
        cout << "-> Imbalance (RL) at node " << node->key << ": Applying Right-Left Rotation.\n";
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    // Return unchanged node if balanced
    return node;
}

// Pre-order traversal (Root -> Left -> Right) to verify tree structure
void preOrder(Node* root) {
    if (root != nullptr) {
        cout << root->key << " ";
        preOrder(root->left);
        preOrder(root->right);
    }
}

// In-order traversal (Left -> Root -> Right) to verify sorted BST property
void inOrder(Node* root) {
    if (root != nullptr) {
        inOrder(root->left);
        cout << root->key << " ";
        inOrder(root->right);
    }
}

int main() {
    Node* root = nullptr;
    int n, val;

    cout << "Enter number of elements to insert: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Enter element " << (i + 1) << ": ";
        cin >> val;
        root = insertNode(root, val);
    }

    cout << "\nBalanced AVL Tree (Pre-order): ";
    preOrder(root);

    cout << "\nBalanced AVL Tree (In-order):  ";
    inOrder(root);
    cout << endl;

    return 0;
}

