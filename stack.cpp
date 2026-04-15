/**
 *  @file        stack.cpp
 *  @description Implementation of the Stack class.
 *
 *               SUBMIT THIS FILE WITH YOUR MODIFICATIONS
**/

/**
 * Default constructor. Remember to initialize any variables you need
 * and allocate any required memory. The initial size of `items` should
 * be DEFAULTCAPACITY defined in stack.h.
**/
#include "stack.h"
using namespace std;

template <class T>
Stack<T>::Stack()
{
	// complete your implementation below
    max_items = DEFAULTCAPACITY;
    num_items = 0;
    items = new T[DEFAULTCAPACITY];
	
}

/**
 * Destructor. Remember to free any memory allocated.
**/
template <class T>
Stack<T>::~Stack()
{
	// complete your implementation below
    delete [] items;
	
}

/**
 * Adds the parameter object to the top of the Stack. That is, the
 * element should go at the end of the array. If the dynamic array
 * holding the stack elements is full the array should be resized. Resize should be
 * called by multiplying current capacity EXPANSIONFACTOR defined in stack.h.
 * To be clear resize should happen before adding the element to the stack and only
 * when the stack is completely full.
 *
 * @param item - the object to be added to the Stack.
**/
template <class T>
void Stack<T>::Push(const T& item) {
	// complete your implementation below
    if (num_items == max_items) {
        //resize up
        Resize(max_items * EXPANSIONFACTOR);

    } 
    // else if (num_items < (max_items/4)) {
    //     //resize down note: less than is not inclusive
    //     Resize(max_items/EXPANSIONFACTOR);
    // } 
    
    // add an item to the array
    items[num_items] = item;
    num_items++;
	
}

/**
 * Removes the object on top of the Stack, and returns it. That is, remove
 * the element at the end of the array. You may assume this function
 * is only called when the Stack is not empty. If the size of the stack changes
 * to strictly less than a ratio of 1.0 / SHRINKRATE (where SHRINKRATE is defined in stack.h)
 * after the item is removed the Stack should be resized to the larger of max_items / EXPANSIONFACTOR,
 * or DEFAULTCAPACITY.
 *
 * @return the element that used to be at the top of the Stack.
**/
template <class T>
T Stack<T>::Pop() {
	// complete your implementation below
    T result = items[num_items-1];
    num_items--;
    // its not strictly less than
    if(num_items <= (max_items/SHRINKRATE)) {
        //why cannot use std::max? unsigned long cannot use max
        //size_t max = std::max(max_items / EXPANSIONFACTOR, DEFAULTCAPACITY);
        if ((max_items / EXPANSIONFACTOR) > DEFAULTCAPACITY) {
            Resize(max_items / EXPANSIONFACTOR);
        } else {
            Resize(DEFAULTCAPACITY);
        }
    
    }

    return result;

    // illegal instruction problem??
  
	// T item;      // REPLACE THESE LINES
	// return item; // REPLACE THESE LINES
}

/**
 * Adds the given element to the ordering structure.
 * See OrderingStructure::Add()
**/
template <class T>
void Stack<T>::Add(const T& item)
{
	// complete your implementation below
	// Hint: this should call another Stack function
	//   to add the element to the Stack.
    Push(item);
	
}

/**
 * Removes an element from the ordering structure. You may assume
 * that this function is only called when the ordering structure is
 * not empty.
 * See OrderingStructure::Remove()
**/
template <class T>
T Stack<T>::Remove()
{
	// complete your implementation below
	// Hint: this should call another Stack function
	//   to remove an element from the Stack and return it.
    return Pop();
  
	// T item;      // REPLACE THESE LINES
	// return item; // REPLACE THESE LINES
}

/**
 * Finds the object on top of the Stack, and returns it to the caller.
 * Unlike Pop(), this operation does not alter the Stack itself.
 * It should look at the end of the array. You may assume this function
 * is only called when the Stack is not empty.
 *
 * @return the element at the top of the Stack.
**/
template <class T>
T Stack<T>::Peek() {
	// complete your implementation below
    return items[num_items-1];
	// T item;      // REPLACE THESE LINES
	// return item; // REPLACE THESE LINES
}

/**
 * Determines if the Stack is empty.
 * @return true if the stack is empty,
 *         false otherwise.
**/
template <class T>
bool Stack<T>::IsEmpty() const {
	// complete your implementation below
    //is this wrong?
    //return num_items == T();
    return num_items == 0;

}

/**
 * Return the maximum number of items the stack can hold.
 *
 * Note: This is an implementation detail we would normally hide.
 * We include it here for testing purposes.
 * 
 * @return maximum number of items the stack can hold (int)
**/
template <class T>
size_t Stack<T>::Capacity() const {
	// complete your implementation below
  
	return max_items; // REPLACE THIS STUB
}

/**
 * Return the number of items on the stack.
 * @return number of items on the stack (int)
**/
template <class T>
size_t Stack<T>::Size() const {
	/* Add your code below */
  
	return num_items; // REPLACE THIS STUB
}

/**
 * Resize the the member variable `items`.
 * The minimum size is the number of items in the Stack.
 * Don't forget to free up any memory that is no longer used.
 * @pre n >= num_items, i.e. the new size has room for all items in the structure
 * @param n - the capacity of the stack after resizing
**/
template <class T>
void Stack<T>::Resize(size_t n) {
	/* Add your code below */
    T* old_array = items;
    items = new T[n];

    for (size_t i = 0; i < num_items; i++) {
        items[i] = old_array[i];
    }
    delete [] old_array;
    max_items = n;
}
