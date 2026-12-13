#include <algorithm>
#include <iostream>
#include <random>
#include <vector>

struct Node {
  int key = 0;
  int height = 0;
  Node *left = nullptr;
  Node *right = nullptr;

  // Balance(node) is the difference betweem the height of the left and right
  // trees.
  int Balance() {
    int l = (left == nullptr) ? -1 : left->height;
    std::cout << "l=" + std::to_string(l) + "\n";
    int r = (right == nullptr) ? -1 : right->height;
    std::cout << "r=" + std::to_string(r) + "\n";
    return l - r;
  }

  void UpdateHeight() {
    int l = (left == nullptr) ? -1 : left->height;
    int r = (right == nullptr) ? -1 : right->height;
    height = std::max(r, l) + 1;
  }
};

Node *LeftRotate(Node *node) {
  std::cout << "LeftRotate\n";
  Node *z = node;
  Node *y = node->right;
  z->right = y->left; // was holding y, so can be overwritten.
  y->left = z;        // making y the new root.
  z->UpdateHeight();
  y->UpdateHeight();
  return y;
}

Node *RightRotate(Node *node) {
  std::cout << "RightRotate\n";
  Node *z = node;
  Node *y = node->left;
  // Node *x = (node->right != nullptr) ? node->right->right : nullptr;
  z->left = y->right;
  y->right = z;
  z->UpdateHeight();
  y->UpdateHeight();
  return y;
}

Node *Rebalance(Node *node, int key) {
  int balance = node->Balance();

  std::cout << "Rebalance() balance=" + std::to_string(balance) + "\n";
  if (balance >= -1 && balance <= 1) {
    return node;
  }

  // key was inserted into the "left-left" subtree.
  if (balance > 1 && key < node->left->key) {
    std::cout << "Rebalance()_left_left\n";
    return RightRotate(node);
  }

  // key was inserted into the "right-right" subtree.
  if (balance < -1 && key > node->right->key) {
    std::cout << "Rebalance()_right_right\n";
    return LeftRotate(node);
  }

  // key was inserted into the "left-right" subtree.
  if (balance > 1 && key > node->left->key) {
    std::cout << "Rebalance()_left_right\n";
    node->left = LeftRotate(node->left);
    return RightRotate(node);
  }

  std::cout << "Rebalance()_right_left\n";
  // key was inserted into the "right-left" subtree.
  node->right = RightRotate(node->right);

  return LeftRotate(node);
}

Node *Insert(Node *node, int key) {
  // Base case:
  if (node == nullptr) {
    return new Node{key, 0, nullptr, nullptr};
  }

  // Duplicate values are not allowed.
  if (node->key == key) {
    return node;
  }

  if (key < node->key) {
    node->left = Insert(node->left, key);
  } else {
    node->right = Insert(node->right, key);
  }

  int l = (node->left == nullptr) ? -1 : node->left->height;
  int r = (node->right == nullptr) ? -1 : node->right->height;

  // Update height on the way out.
  node->height = 1 + std::max(l, r);

  return Rebalance(node, key);
}

void Destroy(Node *root) {
  if (root == nullptr) {
    return;
  }
  Destroy(root->left);
  Destroy(root->right);
  delete root;
}

void DFS(std::vector<int> &result, Node *root) {
  // Base case:
  if (root == nullptr) {
    return;
  }
  DFS(result, root->left);
  result.push_back(root->key);
  DFS(result, root->right);
}

std::vector<int> InOrderTraversal(Node *root) {
  std::vector<int> result{};
  DFS(result, root);
  return result;
}

// RandomInt returns a random integerar in the [1, 1000] range.
int RandomInt() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> dist(1, 1000);
  return dist(gen);
}

// For verification:
int Height(Node *node) {
  if (node == nullptr) {
    return -1;
  }
  return std::max(Height(node->left), Height(node->right)) + 1;
}

int Balance(Node *node) { return Height(node->left) - Height(node->right); }

int main() {
  Node *root = nullptr;
  int n = 100;
  for (int i = 0; i < n; ++i) {
    int input = RandomInt();
    std::cout << std::to_string(input) + "\n";
    root = Insert(root, input);
  }
  std::vector<int> numsInOrder = InOrderTraversal(root);
  for (int i = 0; i < numsInOrder.size(); ++i) {
    std::cout << numsInOrder[i] << '\n';
  }

  int balance = Balance(root);
  std::cout << "balance=" + std::to_string(balance) << '\n';

  Destroy(root);
  return 0;
};
