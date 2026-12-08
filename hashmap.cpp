#include <iostream>

// The standard hash table.
#include <unordered_map>
  
// Avoid in real code.
using namespace std;

int main() {
  unordered_map<string, int> fruits;
  fruits["Apple"] = 10;
  fruits["Mango"] = 20;
  fruits["Cherry"] = 30;

  // "Overloaded" means the same name (or operator) has multiple definitions, and the compiler
  // picks which one to use based on argument types. It's decided at compile time.
  
  // Calls chain left to right.
  cout << "Apple :" << fruits["Apple"] << endl;
  cout << "Mango :" << fruits["Mango"] << endl;
  cout << "Cherry :" << fruits["Cherry"] << endl;
}
