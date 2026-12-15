#include "types.hpp"
#include <unordered_map>


// GOAL: Implement an limit order book that efficiently implements the following
// operations:
//
// - Add() - O(1)
// - Cancel() - O(1)
// - Execute() - O(1)
// - GetVolumeAtLimit - O(1)
// - GetBestBid/Offer - O(1)
//
struct Book {
  Limit *buy_tree = nullptr;
  Limit *sell_tree = nullptr;
  Limit *lowest_sell = nullptr;
  Limit *highest_buy = nullptr;
  
  std::unordered_map<int, Order*> order_id_to_id;

  void Add(Order *order) {
    order_id_to_id[order->idNumber] = order;
    Limit *tree;
    if (order->buy) {
      tree = buy_tree;
    } else {
      tree = sell_tree;
    }
    Limit *limit = FindLimit(tree, order->limit);
    if (limit == nullptr) {
      limit = new Limit{order->limit, 1, order->shares, 0, nullptr, nullptr, order, order};
      *tree = *Insert(tree, limit);
    };
    limit->AddOrder(order);
  };

  void Cancel(int order_id) {
    // Order* order = order_id_to_id[order_id_to_id];
    
    if (auto it = order_id_to_id.find(order_id); it != order_id_to_id.end()) {
      auto& [key, order] = *it;
    }
  };
};

int main() {
  // Add()
  //
  // Incoming order.
  //
  // 1. Locate the correct [Limit] within
  return 0;
}

void Add(Order *order) {

};
