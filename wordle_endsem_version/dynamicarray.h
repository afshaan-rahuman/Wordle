#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

//A reusable dynamic array that stores elements of any data type.
template <typename T>
class DynamicArray {
private:
    T* items;
    int itemCount;
    int capacity;

    void expandStorage() {
        int newCapacity = (capacity == 0) ? 4 : capacity * 2;
        T* expandedItems = new T[newCapacity];

        //Copy the existing elements into the larger array.
        for (int i = 0; i < itemCount; i++) {
            expandedItems[i] = items[i];
        }

        delete[] items;
        items = expandedItems;
        capacity = newCapacity;
    }

public:
    DynamicArray() : items(NULL), itemCount(0), capacity(0) {}

    //Create an independent copy of the array.
    DynamicArray(const DynamicArray<T>& other)
        : items(other.capacity > 0 ? new T[other.capacity] : NULL),
          itemCount(other.itemCount), capacity(other.capacity) {
        for (int i = 0; i < itemCount; i++) items[i] = other.items[i];
    }

    //Copy the contents when assigning one array to another.
    DynamicArray<T>& operator=(const DynamicArray<T>& other) {
        if (this != &other) {
            T* copiedItems = other.capacity > 0 ? new T[other.capacity] : NULL;
            for (int i = 0; i < other.itemCount; i++) {
                copiedItems[i] = other.items[i];
            }
            delete[] items;
            items = copiedItems;
            itemCount = other.itemCount;
            capacity = other.capacity;
        }
        return *this;
    }

    ~DynamicArray() { delete[] items; }

    //Add an element, expanding storage when the array is full.
    void push_back(const T& item) {
        if (itemCount == capacity) expandStorage();
        items[itemCount++] = item;
    }

    int size() const { return itemCount; }

    //Remove all elements and release the allocated storage.
    void clear() {
        delete[] items;
        items = NULL;
        itemCount = 0;
        capacity = 0;
    }

    T& operator[](int index) { return items[index]; }
    const T& operator[](int index) const { return items[index]; }
};

#endif
