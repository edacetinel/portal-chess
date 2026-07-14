#include "Stack.hpp"
#include <cctype>     // For isdigit
#include <functional> // For std::function
#include <stdexcept>
#include <string>
#include <vector>
#include "ChessPieces.hpp"
#include "GameManager.hpp"
// #include "UndoSystem.hpp"

// template class Stack<UndoSystem*>;

// Basic Stack operations

template <typename T> Stack<T>::Stack() : top(nullptr) {}

template <typename T> Stack<T>::~Stack() { clear(); }

template <typename T> Stack<T>::Stack(const Stack &other) : top(nullptr) {
  if (other.isEmpty()) {
    return;
  }

  // Create a copy of the other stack
  Node *current = other.top;
  Node *prev = nullptr;
  Node *newNode = nullptr;

  // Copy the first node
  top = new Node(current->data);
  prev = top;
  current = current->next;

  // Copy the rest of the nodes
  while (current != nullptr) {
    newNode = new Node(current->data);
    prev->next = newNode;
    prev = newNode;
    current = current->next;
  }
}

template <typename T> Stack<T> &Stack<T>::operator=(const Stack &other) {
  if (this == &other) {
    return *this; // Self-assignment check
  }

  // Clear current stack
  clear();

  if (other.isEmpty()) {
    return *this;
  }

  // Create a copy of the other stack
  Node *current = other.top;
  Node *prev = nullptr;
  Node *newNode = nullptr;

  // Copy the first node
  top = new Node(current->data);
  prev = top;
  current = current->next;

  // Copy the rest of the nodes
  while (current != nullptr) {
    newNode = new Node(current->data);
    prev->next = newNode;
    prev = newNode;
    current = current->next;
  }

  return *this;
}

template <typename T> void Stack<T>::push(const T &value) {
  Node *newNode = new Node(value);
  newNode->next = top;
  top = newNode;
}

template <typename T> T Stack<T>::pop() {
  if (isEmpty()) {
    throw std::runtime_error("Stack is empty");
  }

  Node *temp = top;
  T value = temp->data;
  top = top->next;
  delete temp;
  return value;
}

template <typename T> T Stack<T>::peek() const {
  if (isEmpty()) {
    throw std::runtime_error("Stack is empty");
  }
  return top->data;
}

template <typename T> bool Stack<T>::isEmpty() const { return top == nullptr; }

template <typename T> int Stack<T>::getSize() const {
  int count = 0;
  Node *current = top;
  while (current != nullptr) {
    count++;
    current = current->next;
  }
  return count;
}

template <typename T> void Stack<T>::clear() {
  while (!isEmpty()) {
    pop();
  }
}

struct Move;
template class Stack<Move>;

template class Stack<int>;
template class Stack<double>;
template class Stack<std::string>;
