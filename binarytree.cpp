#include <iostream>
#include <sstream>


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


int main() {
  Node* root = Insert(nullptr, 1);

  std::cout << "wip: Binary Tree Example\n";
  std::cout << root->String() + "\n";
  return 0;
};
