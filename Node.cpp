#ifndef NODE_CPP
#define NODE_CPP

#include "../include/Node.hpp"

template <typename T>
Node<T>::Node(const T &value) : data(value), next(nullptr) {}

template <typename T> T Node<T>::getData() const { return data; }

template <typename T> Node<T> *Node<T>::getNext() const { return next; }

template <typename T> void Node<T>::setNext(Node<T> *node) { next = node; }

#endif // NODE_CPP
