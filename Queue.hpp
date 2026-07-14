#ifndef QUEUE_H
#define QUEUE_H

#include <functional>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

// Forward declaration
struct PortalState;

template <typename T> class Queue {
private:
  struct Node {
    T data;
    Node *next;
    Node(const T &value) : data(value), next(nullptr) {}
  };

  Node *front;
  Node *rear;
  size_t size;

public:
  Queue() : front(nullptr), rear(nullptr), size(0) {}
  ~Queue() { clear(); }

  // Core operations
  void enqueue(const T &value) {
    Node *newNode = new Node(value);
    if (isEmpty()) {
      front = rear = newNode;
    } else {
      rear->next = newNode;
      rear = newNode;
    }
    size++;
  }

  T dequeue() {
    if (isEmpty()) {
      throw std::runtime_error("Queue is empty");
    }

    Node *temp = front;
    T value = temp->data;
    front = front->next;
    delete temp;
    size--;

    if (isEmpty()) {
      rear = nullptr;
    }

    return value;
  }

  T &peek() const {
    if (isEmpty()) {
      throw std::runtime_error("Queue is empty");
    }
    return front->data;
  }

  // Utility methods
  bool isEmpty() const { return size == 0; }
  size_t getSize() const { return size; }
  void clear() {
    while (!isEmpty()) {
      dequeue();
    }
  }

  // Copy operations
  Queue(const Queue &other) : front(nullptr), rear(nullptr), size(0) {
    Node *current = other.front;
    while (current != nullptr) {
      enqueue(current->data);
      current = current->next;
    }
  }

  Queue &operator=(const Queue &other) {
    if (this != &other) {
      clear();
      Node *current = other.front;
      while (current != nullptr) {
        enqueue(current->data);
        current = current->next;
      }
    }
    return *this;
  }

  // Move operations
  Queue(Queue &&other) noexcept : front(other.front), rear(other.rear), size(other.size) {
    other.front = other.rear = nullptr;
    other.size = 0;
  }

  Queue &operator=(Queue &&other) noexcept {
    if (this != &other) {
      clear();
      front = other.front;
      rear = other.rear;
      size = other.size;
      other.front = other.rear = nullptr;
      other.size = 0;
    }
    return *this;
  }

  void removeDuplicates() {
    // TODO: Implement removeDuplicates
  }

  void filter(std::function<bool(const T &)> predicate) {
    // TODO: Implement filter
  }

  void swapPairs() {
    // TODO: Implement swapPairs
  }
};

#endif // QUEUE_H
