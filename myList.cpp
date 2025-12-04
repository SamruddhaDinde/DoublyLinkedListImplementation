/* Resources used:
1.Youtube video (https://youtu.be/gQCkB9Jh9D0?si=WEbqL5PKzGBOTn0x): Explaining Data Structures 
| Doubly Linked List w/ Sentinel Nodes by Tyler AI, the use of two sentinel nodes
as header and trailer was inpired by this implementation, the creator of the 
video implements a similar problem in JAVA.
2. https://web.eecs.utk.edu/~bvanderz/teaching/cs140Fa10/notes/Dllists/, 
this resource helped me to understand the implementation better of functions
like push_back, push_front,etc they were complex before.
3.https://youtu.be/DB5dQoA_mNE?si=hbtchYCD85lAdPmL, this video had a 
different problem , nonetheless helped me to understand iterators.
4. https://www.geeksforgeeks.org/doubly-linked-list-tutorial-2/, This website helped me to better understand the
logic behind methods like push_back, push_front.


*/

#include <iostream>
#include <utility>
#include <string>
#include "myList.hpp"
#include "myInteger.hpp"

// default constructor

template <typename T>
MyList<T>::MyList() : counter_(0) {
  header = new Node();
  trailer = new Node();
  header -> next = trailer;
  trailer -> prev = header;
}

// copy constructor
template <typename T>
MyList<T>::MyList(const MyList& other): counter_(0) {
  Node* temp;
  temp = other.header -> next;
  while(temp != nullptr){
    push_back(temp -> data);
    temp = temp -> next;
  }
}

// assignment operator
template <typename T>
MyList<T>& MyList<T>::operator=(MyList other) {
   std::swap(header -> next, other.header -> next);
    std::swap(trailer -> prev, other.trailer -> prev);
    std::swap(counter_, other.counter_);
    return *this;
}

// destructor
template <typename T>
MyList<T>::~MyList() {
   Node* temp = header;
    while(temp != nullptr){
        Node* current = temp;
        temp = temp -> next;
        delete current;
        counter_--;
    }
  
}

// constructor from an initializer list
template <typename T>
MyList<T>::MyList(std::initializer_list<T> vals): MyList()  {
  auto start = vals.begin();
  while(start != vals.end()){
    push_back(*start);
    ++start;
  }
}

// push back
template <typename T>
void MyList<T>::push_back(T val) {
  Node* newTail = new Node(val);
  if( !(header -> next)){
    header -> next = trailer -> prev = newTail;// if the list is empty then newTail will be the only element
  } else {
  newTail -> prev = trailer -> prev;
  newTail -> next = trailer;
  trailer -> prev -> next = newTail;
  trailer -> prev = newTail;}
  counter_++;
  
}

// pop back
template <typename T>
void MyList<T>::pop_back() {
  if(!(trailer -> prev)){
    ;// the list is empty
  } 
    Node* temp = trailer -> prev;
      if (!(trailer -> prev -> prev)){
        header -> next = trailer -> prev = nullptr; //if the list only has one lement
      } else {
  trailer -> prev = temp -> prev;
  temp -> prev -> next = trailer; }
  delete temp;
  counter_--;


}

template <typename T>
void MyList<T>::push_front(T val) {
  Node* newHead = new Node(val);
  if (!(trailer -> prev)){
    header -> next = trailer -> prev = newHead; //if the list is empty, newHead will be the only 
  } else {
  newHead -> next = header -> next;
  newHead -> prev = header;
  header -> next -> prev = newHead;
  header -> next = newHead;
  }
  counter_++;

}

template <typename T>
void MyList<T>::pop_front() {
  if(!(header -> next)){
    ;// the list is empty
  } 
    Node* temp = header -> next;
    if (!(header -> next -> next)){
      header-> next = trailer -> prev = nullptr; // if only one element is present.
    } else {
  header -> next = temp -> next;
  temp -> next -> prev = header;
  }
  delete temp; 
  counter_--;

 
}

// return the first element by reference
template <typename T>
T& MyList<T>::front() {
  return header -> next -> data;
}

// return the first element by const reference
template <typename T>
const T& MyList<T>::front() const {
   return header -> next -> data;
}

// return the last element by reference
template <typename T>
T& MyList<T>::back() {
  return trailer -> prev -> data;
}

// return the last element by const reference
template <typename T>
const T& MyList<T>::back() const {
   return trailer -> prev -> data;
}

// is the list empty?
template <typename T>
bool MyList<T>::empty() const {
  return counter_ == 0;
}

// return the number of elements in the list
template <typename T>
int MyList<T>::size() const {
  return counter_;
}

// return an iterator pointing to the first element
template <typename T>
typename MyList<T>::Iterator MyList<T>::begin() const {
  return Iterator(header -> next);
 
  
}

// return an iterator pointing to the last element
template <typename T>
typename MyList<T>::Iterator MyList<T>::end() const {
  return Iterator(trailer);
}

// insert an element into the linked list before *it with the value val
template <typename T>
void MyList<T>::insert(const Iterator& it, const T& val) {
  Node* current = it.getCurrent(); 
    Node* newNode = new Node(val, current->prev, current);
    if (current->prev != nullptr) {
      Node* back = current -> prev;
        back->next = newNode;
        current->prev = newNode;
    counter_++;
    } else {
             push_back(newNode -> data);
    }
    

}
// remove *it from the list
template <typename T>
void MyList<T>::erase(const Iterator& it) {
  Node* temp = it.getCurrent();
         if (temp->prev != nullptr) {
          Node* back = temp -> prev;
          Node* front = temp -> next;
        back->next = front;     
        front-> prev = back;
    }
    if (temp->next != nullptr) {
        Node* front = temp -> next;
        Node* back = temp -> prev;
        front->prev = back;   
        back -> next = front;    
    }
    delete temp;
    counter_--;   
  
}

// Iterator constructor
template <typename T>
MyList<T>::Iterator::Iterator(Node* pointer) : current_(pointer) {}

// (pre-)increment an iterator
template <typename T>
typename MyList<T>::Iterator& MyList<T>::Iterator::operator++() {
    current_ = current_ -> next;
    return *this;
}  

// (pre-)decrement an iterator
template <typename T>
typename MyList<T>::Iterator& MyList<T>::Iterator::operator--() {
    current_ = current_->prev;
    return *this;
}

// return the value pointed at by an iterator
template <typename T>
T& MyList<T>::Iterator::operator*() const {
  return current_->data; 
}

template class MyList<int>;
template class MyList<std::string>;
template class MyList<MyInteger>;
