#include "types.hpp"
#include <algorithm>

struct AVLNode {
  int key = -1;
  Limit *val = nullptr;
  int height = 0;
  AVLNode *left = nullptr;
  AVLNode *right = nullptr;

  void UpdateHeight() {
    int left_height = (left == nullptr) ? -1 : left->height;
    int right_height = (left == nullptr) ? -1 : left->height;
    height = std::max(left_height, right_height) + 1;
  };

  int Balance() {
    int left_height = (left == nullptr) ? -1 : left->height;
    int right_height = (left == nullptr) ? -1 : left->height;
    return left_height - right_height;
  };
};

AVLNode *Insert(AVLNode *root, int key, Limit *val);

AVLNode *Rebalance(AVLNode *root, int key);

AVLNode *LeftRotate(AVLNode *root);

AVLNode *RightRotate(AVLNode *root);

void Destroy(AVLNode *root);
