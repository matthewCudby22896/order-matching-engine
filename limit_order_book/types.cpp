#include "types.hpp"

Limit *Insert(Limit *root, Limit *obj) {
  if (root == nullptr) {
    return obj;
  }

  // Duplicate keys are not allowed.
  if (obj->limit_price == root->limit_price) {
    return root;
  }

  if (obj->limit_price < root->limit_price) {
    return Insert(root->left_child, obj);
  } else {
    return Insert(root->right_child, obj);
  }

  root->UpdateHeight();

  return Rebalance(root, obj->limit_price);
}

Limit *FindLimit(Limit *root, int limit) {
  if (root == nullptr) {
    return nullptr;
  }
  if (limit < root->limit_price) {
    return FindLimit(root->left_child, limit);
  } else {
    return FindLimit(root->right_child, limit);
  }

  return root;
};

Limit *Rebalance(Limit *node, int key) {
  int balance = node->Balance();

  if (balance >= -1 && balance <= 1) {
    return node;
  };

  // case: left-left
  if (balance < -1 && key < node->left_child->limit_price) {
    return RightRotate(node);
  }

  // case: right-right
  if (balance > 1 && key > node->right_child->limit_price) {
    return LeftRotate(node);
  }

  // case: left-right
  if (balance < -1 && key > node->left_child->limit_price) {
    node->left_child = LeftRotate(node->left_child);
    return RightRotate(node);
  }

  // case: right-left
  node->right_child = RightRotate(node->right_child);
  return LeftRotate(node);
}

Limit *LeftRotate(Limit *node) {
  Limit *z = node;
  Limit *y = node->right_child;
  z->right_child = y->left_child;
  y->left_child = z;
  z->UpdateHeight();
  y->UpdateHeight();
  return y;
};

Limit *RightRotate(Limit *node) {
  Limit *z = node;
  Limit *y = node->left_child;
  z->left_child = y->right_child;
  y->right_child = z;
  z->UpdateHeight();
  y->UpdateHeight();
  return y;
};

void Destroy(Limit *root) {
  if (root == nullptr) {
    return;
  }
  Destroy(root->left_child);
  Destroy(root->right_child);
  delete root;
};
