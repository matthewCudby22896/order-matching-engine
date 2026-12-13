#include <iostream>
#include <sstream>
#include <vector>
#include <random>

struct Node{
  int v = 0;
  Node* left = nullptr;
  Node* right = nullptr;

  std::string String() const {
    const void* ptr = static_cast<const void*>(this);
    std::ostringstream address;
    address << ptr;
    return "<Node@" + address.str() + "  v=" + std::to_string(v) +">";
  }
};

// Inserts a new [Node] into the binary tree. Returns the new root of the binary tree.
Node* Insert(Node* root, int v) {
  if (root == nullptr) {
    // Heap-allocated: survives after Insert() returns.
    return new Node(v, nullptr, nullptr);
  }

  Node* curr = root;
  while (true) {
    // iterate left:
    if (v < curr->v) {
      if (curr->left != nullptr) {
        curr = curr->left;
      } else {
      // Heap-allocated: survives after Insert() returns.
        Node* node = new Node{v, nullptr, nullptr};
        curr->left = node;
        return root;
      }
    }
    
    // iterate right:
    else if (v > curr->v) {
      if (curr->right != nullptr) {
        curr = curr->right;
      } else {
        // Heap-allocated: survives after Insert() returns.
        Node* node = new Node{v, nullptr, nullptr};
        curr->right = node;
        return root;
      }
    } 

    // v already present in tree.
    else {
      return root;
    }
  }
}

void DFS(std::vector<int>& result, Node*  root) {   
  // Base case:
  if (root == nullptr) {
    return;
  }
  DFS(result, root->left);
  result.push_back(root->v);
  DFS(result, root->right);
}

std::vector<int> InOrderTraversal(Node* root) { 
  std::vector<int> result{};
  DFS(result, root);
  return result;
}

// RandomInt returns a random integerar in the [1, 100] range.
int RandomInt() {
  // rd is initialised by random_device's default constructor.
  std::random_device rd;
  // random_device overloads the () operator, which lets you call rd() like a function to pull
  // one random seed number from it.
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> dist(1, 100);
  return dist(gen);
}

int main() {
  Node* root = nullptr;
  for (int i = 0; i < 10; ++i) {
    root = Insert(root, RandomInt());
  }

  std::vector<int> numsInOrder = InOrderTraversal(root);
  for (int i = 0; i < numsInOrder.size(); ++i) {
    std::cout << numsInOrder[i] << '\n';
  }
  return 0;
};
