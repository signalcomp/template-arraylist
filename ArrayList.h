#pragma once
#include <iostream>
using namespace std;

template<typename T>
class ArrayList {
public:
    ArrayList();                       // Default Constructor
    ~ArrayList();                      // Destructor

    void Append(T value);              // Add a value to the end of the list
    T    At(int index, T value);       // Return the element at index or the default value
    int  Capacity();                   // Return the current maximum capacity of the array list
    int  Find(T value);                // Return index of first occurrence of value or -1 if not found
    void Insert(int index, T value);   // Insert value at index
    bool IsEmpty();                    // True if the list is currently empty
    void Print();                      // Print in format: 1, 2, 3, 4
    bool Remove(T value);              // Find the first occurrence of value and remove the value; true if success
    bool RemoveAt(int index);          // Remove the value at the specified index; true if success
    int  Size();                       // Number of elements in the list

private:
    T* list;                           // = new T[8];
    int size;                          // = 0;
    int capacity;                      // = 8;
};

/* ============================================================================================== */

// Defcon: modified to do nothing -- initialization defined in class declaration.
template<typename T>
ArrayList<T>::ArrayList() {
    list = new T[8];
    size = 0;
    capacity = 8;
}

// Destructor
template<typename T>
ArrayList<T>::~ArrayList() {
    delete[] list;
    list = nullptr;
}

// Append(): Add a value to the end of the list
template<typename T>
void ArrayList<T>::Append(T value) {
    if (size == capacity) {
        capacity *= 2;
        T* temp = new T[capacity];
        for (int i = 0; i < size; i++) {
            temp[i] = list[i];
        }
        delete[] list;
        list = temp;
    }

    list[size] = value;
    size++; // Both lines can be combined as: list[size++] = value;
}

// At(): Return the element at index or the default value
template<typename T>
T ArrayList<T>::At(int index, T value) {
    if (index >= 0 && index < size) {   // If index is valid, return that element.
        return list[index];
    }
    else {                              // If index is invalid, return given default value.
        return value;
    }
}

// Capacity(): Return the current maximum capacity of the array list
template<typename T>
int ArrayList<T>::Capacity() {
    return capacity;
}

// Find(): Return index of first occurrence of value or -1 if not found
template<typename T>
int ArrayList<T>::Find(T value) {
    for (int i = 0; i < size; i++) {
        if (list[i] == value) {
            return i;
        }
    }
    return -1;
}

// Insert(): Insert value at index
template<typename T>
void ArrayList<T>::Insert(int index, T value) {
    // 1.) If UI index is invalid, fuck off
    if (index < 0) { return; }

    // 2.) If list's array is already full, double capacity
    if (size == capacity) {
        capacity *= 2;
        T* tempPtr = new T[capacity];
        for (int i = 0; i < size; i++) {
            tempPtr[i] = list[i];
        }
        delete[]list;
        list = tempPtr;
    }

    // We've successfully ensured user-input index is valid, and array has capacity, so we can safely proceed.

    // 3.) If user-input index is >= size, insert user-input value after last element
    if (index >= size) {
        list[size] = value;
        size++;
    }

    // 4.) If user-input index is < size, then we have to shift elements.
    /* We start at last valid element, shift it right one index, stop at user-input index, then place new element there */
    if (index < size) {
        for (int i = (size - 1); i >= index; i--) {
            list[i + 1] = list[i];
        }
        list[index] = value;
        size++;
    }
}

// IsEmpty(): True if the list is currently empty
template<typename T>
bool ArrayList<T>::IsEmpty() {
    return (size == 0);
}

// Print(): one, two, three
template<typename T>
void ArrayList<T>::Print() {
    for (int i = 0; i < size - 1; i++) {
        cout << list[i] << ", ";
    }
    cout << list[size - 1] << endl;
}

// Remove(): Find the first occurrence of user-input value and remove the value -- return true if successful
template<typename T>
bool ArrayList<T>::Remove(T value) {
    int index = Find(value);
    if (index == -1) { return false; }

    for (int i = index; i < size - 1; i++) {
        list[i] = list[i + 1];
    }
    size--;

    return true;
}

// RemoveAt(): Remove the value at the specified index -- return true if successful
template<typename T>
bool ArrayList<T>::RemoveAt(int index) {
    // 1.) If index is invalid, return false.
    if (!(index >= 0 && index < size)) {
        return false;
    }

    // 2.) Cool, index is valid, let's overwrite the index, shift, then decrement size
    for (int i = index; i < size - 1; i++) {
        list[i] = list[i + 1];
    }
    size--;

    return true;
}

// Size(): Return size
template<typename T>
int ArrayList<T>::Size() {
    return size;
}
