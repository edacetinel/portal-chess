#ifndef STACK_H
#define STACK_H

#include <functional>
#include <stdexcept>
#include <string>

template <typename T> class Stack {
private:
  struct Node {
    T data;
    Node *next;
    Node(const T &value) : data(value), next(nullptr) {}
  };

  Node *top;

public:
  // Constructors and destructor
  Stack();
  ~Stack();
  Stack(const Stack &other);            // Copy constructor
  Stack &operator=(const Stack &other); // Assignment operator

  // Core stack operations
  void push(const T &value);
  T pop();
  T peek() const;
  bool isEmpty() const;
  void clear();
  int getSize() const;

  // Additional operations
  T removeNthFromTop(int n);
  void sort(bool ascending = true);
};

// Non-member function to evaluate postfix expressions
bool checkBalancedParentheses(const std::string &expression);

#endif // STACK_H
