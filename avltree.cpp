// Insertion:

/* For insertion in AVL tree, we first perform BST insertion of the 
 * node and then rebalance the BST by left or right rotation.
 *
 * After insertion if the tree is not balanced then the following 4 cases
 * might occur:
 * - left left case:
 *    if (balance > 1 && key < node->left->key):
 *      return rightRotate(node):
 *
 * - left right case
 *    if (balance < -1 && key > node->right->key):
 *      return leftRotate(node);
 *
 * - right right case
 * - right left case
 * */


struct Node{
  int v = 0;
  int height = 0;
  Node* left = nullptr;
  Node* right = nullptr;
}

Node* Insert(Node* node, int v) {
  // Base case:
  if (node == nullptr) {
    return new Node{v, nullptr, nullptr};
  }
  
  // Duplicate values are not allowed.
  if (node->v == v) {
    return node;
  }

  if (node->v < v) {
    node->left = Insert(node->left, v);
  } else {
    node->right = Insert(node->right, v);
  }

  return Rebalance(node, v);
}

Node* Rebalance(Node* node, int v) {
  // todo:
  return nullptr;
}

