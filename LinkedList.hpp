#ifndef LINKEDLIST_HPP
#define LINKEDLIST_HPP

#include "Node.hpp"
#include <cstddef>

template <typename T> class LinkedList {
private:
  Node<T> *head;
  size_t size;

public:
  LinkedList();
  ~LinkedList();

  void pushFront(const T &value);
  void pushBack(const T &value);
  void popFront();
  T front() const;
  bool empty() const;
  size_t getSize() const;
  void clear();
  void print() const;

  bool contains(const T &value) const;
  int findIndex(const T &value) const;
  int countOccurrences(const T &value) const;
};

#include "../src/LinkedList.cpp"

#endif // LINKEDLIST_HPP
