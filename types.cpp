struct Limit;

struct Order {
  int idNumber = 0;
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
  int limit_price = 0;
  int size = 0;
  int total_volume = 0;
  Limit *parent = nullptr;
  Limit *left_child = nullptr;
  Limit *right_child = nullptr;
  Order *head_order = nullptr;
  Order *tail_order = nullptr;
};

struct Book {
  Limit *buyTree = nullptr;
  Limit *sellTree = nullptr;
  Limit *lowestSell = nullptr;
  Limit *highestBuy = nullptr;
};

int main() { return 0; };
