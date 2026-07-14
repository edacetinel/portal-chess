#ifndef NODE_HPP
#define NODE_HPP

template <typename T> class LinkedList; // Forward declaration

template <typename T> class Node {
private:
  T data;
  Node *next;

public:
  Node(const T &value);
  ~Node() = default;

  T getData() const;
  Node *getNext() const;
  void setNext(Node *node);

  friend class LinkedList<T>;
};

#include "../src/Node.cpp"

#endif // NODE_HPP
