#include "avl.hpp"

AVLNode *Insert(AVLNode *root, int key, Limit *val) {
  if (root == nullptr) {
    return new AVLNode{key, val, 0};
  }

  // Duplicate keys are not allowed.
  if (key == root->key) {
    return root;
  }

  if (key < root->key) {
    return Insert(root->left, key, val);
  } else {
    return Insert(root->right, key, val);
  }

  root->UpdateHeight();

  return Rebalance(root, key);
}

AVLNode *Rebalance(AVLNode *root, int key) {
  int balance = root->Balance();

  if (balance >= -1 && balance <= 1) {
    return root;
  };

  // case: left-left
  if (balance < -1 && key < root->left->key) {
    return RightRotate(root);
  }

  // case: right-right
  if (balance > 1 && key > root->right->key) {
    return LeftRotate(root);
  }

  // ... todo
}

AVLNode *LeftRotate(AVLNode *root) { return nullptr; };

AVLNode *RightRotate(AVLNode *root) { return nullptr; };
