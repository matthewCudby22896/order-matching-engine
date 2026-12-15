#pragma once
#include <algorithm>
struct Limit;

struct Order {
  int idNumber = 0;
  // 1 = buy, 0 = sell
  bool buy = false;
  int shares = 0;
  int limit = 0;
  int entry_time = 0;
  int event_time = 0;
  Order *prev_order = nullptr;
  Order *next_order = nullptr;
  Limit *parent_limit = nullptr;
};

struct Limit {
  // Limit:
  int limit_price = 0;
  int size = 0;
  int total_volume = 0;

  // AVL Tree:
  int height = 0;
  Limit *left_child = nullptr;
  Limit *right_child = nullptr;

  // Linked-list of orders:
  Order *head_order = nullptr;
  Order *tail_order = nullptr;
  
  // AVL Node Operations:
  void UpdateHeight() {
    height = std::max(left_child->height, right_child->height) + 1;
  };
  int Balance() { return left_child->height - right_child->height; };

  // Order Actions:
  void AddOrder(Order *order) {
    // Append the order to the end of the linked-list.
    tail_order->next_order = order;
    order->next_order = nullptr;
    order->prev_order = tail_order;
    tail_order = order;
    order->parent_limit = this;

    // Update stats.
    ++ size;
    total_volume += order->shares;
  }
};

// Operations for a AVL tree of [Limit].
Limit *Insert(Limit *root, Limit *obj);

Limit *FindLimit(Limit *root, int limit_price);

Limit *Rebalance(Limit *root, int key);

Limit *LeftRotate(Limit *root);

Limit *RightRotate(Limit *root);

void Destroy(Limit *root);

