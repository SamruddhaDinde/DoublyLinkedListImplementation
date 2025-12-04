# Doubly Linked List Implementation

A C++ template-based implementation of a doubly linked list data structure with standard operations for adding, removing, and accessing elements from both ends.

## Overview

This project implements a generic doubly linked list container that maintains pointers to both the head and tail nodes, enabling efficient O(1) insertion and removal at both ends. Each node maintains pointers to both its predecessor and successor.

## Features

- **Doubly Linked Structure**: Each node has pointers to previous and next nodes
- **Template Support**: Works with any data type (int, string, custom classes)
- **Efficient Operations**: O(1) insertion/removal at both ends
- **Standard Container Interface**: Familiar push/pop/front/back operations
- **Memory Management**: Proper copy constructor, assignment operator, and destructor
- **Initializer List Support**: Create lists with `MyList<int> li {1, 2, 3, 4};`

## Core Operations

### Construction
- `MyList()` - Default constructor (empty list)
- `MyList(std::initializer_list<T>)` - Create from initializer list
- `MyList(const MyList&)` - Deep copy constructor
- `operator=` - Deep copy assignment operator

### Element Access
- `front()` - Access first element (returns reference)
- `back()` - Access last element (returns reference)
- Both have const versions for read-only access

### Modification
- `push_front(T val)` - Add element to front: O(1)
- `push_back(T val)` - Add element to back: O(1)
- `pop_front()` - Remove first element: O(1)
- `pop_back()` - Remove last element: O(1)

### Utility
- `empty()` - Check if list is empty
- `size()` - Get number of elements

## Usage Example
```cpp
#include "myList.hpp"

// Create empty list
MyList<int> list1;

// Create from initializer list
MyList<std::string> list2 {"hello", "world", "!"};

// Add elements
list1.push_back(10);
list1.push_front(5);
list1.push_back(15);
// List is now: 5 -> 10 -> 15

// Access elements
int first = list1.front();  // 5
int last = list1.back();    // 15

// Modify through references
list1.front() = 1;
list1.back() = 20;
// List is now: 1 -> 10 -> 20

// Remove elements
list1.pop_front();  // Removes 1
list1.pop_back();   // Removes 20
// List is now: 10

// Check size
int count = list1.size();  // 1
bool isEmpty = list1.empty();  // false

// Deep copy
MyList<int> list3 = list1;  // Independent copy
list1.push_back(25);  // Doesn't affect list3
```

## Implementation Details

### Node Structure
```cpp
struct Node {
    T data;           // Stored value
    Node* prev;       // Pointer to previous node
    Node* next;       // Pointer to next node
};
```

### Member Variables
- `head` - Pointer to first node
- `tail` - Pointer to last node
- `counter` - Number of elements in list

### Memory Management
- **Copy Constructor**: Performs deep copy by iterating through source list
- **Assignment Operator**: Uses copy-and-swap idiom for exception safety
- **Destructor**: Iterates through list deleting all nodes to prevent memory leaks

## Supported Types

Currently instantiated for:
- `int`
- `std::string`
- `MyInteger` (custom class)

Additional types can be added by including template instantiation in `myList.cpp`.

## Requirements

- C++11 or later (uses initializer lists)
- Google Test framework for running tests



## Testing

Comprehensive test suite includes:
- Construction with various types
- Push/pop operations at both ends
- Element access and modification
- Copy semantics (deep copy verification)
- Assignment operator
- Edge cases (single element, empty list)
- Const correctness

## Edge Case Handling

- `pop_front()` and `pop_back()` safely handle empty lists
- Single-element list properly updates both head and tail pointers
- Copy operations create independent lists (no shallow copying)
