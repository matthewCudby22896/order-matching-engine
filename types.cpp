struct Limit;

struct Order{
  int idNumber = 0;
  bool buyOrSell = false;
  int shares = 0;
  int limit = 0;
  int entryTime = 0;
  int eventTime = 0;
  Order *prevOrder = nullptr; 
  Order *nextOrder = nullptr;
  Limit *parentLimit = nullptr;
};

struct Limit{
  int limitPrice = 0;
  int size = 0;
  int totalVolume = 0; 
  Limit *parent = nullptr;
  Limit *leftChild = nullptr;
  Limit *rightChild = nullptr;
  Order *headOrder = nullptr;
  Order *tailOrder = nullptr;
};

struct Book{
  Limit *buyTree = nullptr;
  Limit *sellTree = nullptr;
  Limit *lowestSell = nullptr;
  Limit *highestBuy = nullptr;
};

int main(){

  return 0;
};
