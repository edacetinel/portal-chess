#ifndef LINKEDLIST_CPP
#define LINKEDLIST_CPP

#include "../include/LinkedList.hpp"
#include <iostream>
#include <stdexcept>

template <typename T> LinkedList<T>::LinkedList() : head(nullptr), size(0) {}

template <typename T> LinkedList<T>::~LinkedList() { clear(); }

template <typename T> void LinkedList<T>::pushFront(const T &value) {
  Node<T> *newNode = new Node<T>(value);
  newNode->setNext(head);
  head = newNode;
  size++;
}

template <typename T> void LinkedList<T>::pushBack(const T &value) {
  if (empty()) {
    pushFront(value);
    return;
  }

  Node<T> *current = head;
  while (current->getNext() != nullptr) {
    current = current->getNext();
  }
  current->setNext(new Node<T>(value));
  size++;
}

template <typename T> void LinkedList<T>::popFront() {
  if (empty())
    return;

  Node<T> *temp = head;
  head = head->getNext();
  delete temp;
  size--;
}

template <typename T> T LinkedList<T>::front() const {
  if (empty())
    throw std::runtime_error("List is empty");
  return head->getData();
}

template <typename T> bool LinkedList<T>::empty() const {
  return head == nullptr;
}

template <typename T> size_t LinkedList<T>::getSize() const { return size; }

template <typename T> void LinkedList<T>::clear() {
  while (!empty()) {
    popFront();
  }
}

template <typename T> void LinkedList<T>::print() const {
  Node<T> *current = head;
  while (current != nullptr) {
    std::cout << current->getData() << " ";
    current = current->getNext();
  }
  std::cout << std::endl;
}

template <typename T> bool LinkedList<T>::contains(const T &value) const {
  // TODO: Implement contains
  return false;
}

template <typename T> int LinkedList<T>::findIndex(const T &value) const {
  // TODO: Implement findIndex
  return 0;
}

template <typename T>
int LinkedList<T>::countOccurrences(const T &value) const {
  // TODO: Implement countOccurrences
  return 0;
}

#endif // LINKEDLIST_CPP
