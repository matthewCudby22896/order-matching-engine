#include "types.hpp"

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
  Limit *buyTree = nullptr;
  Limit *sellTree = nullptr;
  Limit *lowestSell = nullptr;
  Limit *highestBuy = nullptr;
  void Add(Order *order) {
    Limit *tree;
    if (order->buy) {
      tree = buyTree;
    } else {
      tree = sellTree;
    }
    Limit *limit = FindLimit(tree, order->limit);
    if (limit == nullptr) {
      limit = new Limit{order->limit, 1, order->shares, 0, nullptr, nullptr, order, order};
      *tree = *Insert(tree, limit);
    };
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
