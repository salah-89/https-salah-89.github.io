/************************************************************
 CMP2003 - Data Structures
 LAB 5 - Linked List  (linkedListType)
************************************************************/
#include <iostream>
#include <cassert>
#include <stdexcept>
using namespace std;

// ==========================================================
// NODE
// ==========================================================
template <class Type>
struct nodeType {
    Type info;
    nodeType<Type>* link;
};

// ==========================================================
// CLASS
// ==========================================================
template <class Type>
class linkedListType {
public:
    linkedListType();
    linkedListType(const linkedListType<Type>& otherList);
    ~linkedListType();

    void initializeList();
    bool isEmptyList() const;
    int length() const;
    void print() const;
    void destroyList();
    Type front() const;
    Type back() const;
    bool search(const Type& searchItem) const;
    void deleteNode(const Type& deleteItem);

    // Task 1
    void insertFirst(const Type& newItem);
    void insertLast(const Type& newItem);

    // Task 2
    void insertAt(int index, const Type& newItem);

    // Task 3
    void removeAt(int index);

    // Task 4
    int removeAll(const Type& item);

    // Task 5
    const linkedListType<Type>& operator=(
        const linkedListType<Type>& otherList
    );

    // Task 6
    void reverse();

protected:
    void copyList(const linkedListType<Type>& otherList);

    int count;
    nodeType<Type>* first;
    nodeType<Type>* last;
};

// ==========================================================
// PROVIDED IMPLEMENTATIONS
// ==========================================================
template <class Type>
linkedListType<Type>::linkedListType() {
    first = nullptr;
    last = nullptr;
    count = 0;
}

template <class Type>
linkedListType<Type>::linkedListType(
    const linkedListType<Type>& otherList
) {
    first = nullptr;
    last = nullptr;
    count = 0;
    copyList(otherList);
}

template <class Type>
linkedListType<Type>::~linkedListType() {
    destroyList();
}

template <class Type>
void linkedListType<Type>::initializeList() {
    destroyList();
}

template <class Type>
bool linkedListType<Type>::isEmptyList() const {
    return first == nullptr;
}

template <class Type>
int linkedListType<Type>::length() const {
    return count;
}

template <class Type>
void linkedListType<Type>::print() const {
    for (nodeType<Type>* cur = first;
         cur != nullptr;
         cur = cur->link) {
        cout << cur->info << " ";
    }
}

template <class Type>
void linkedListType<Type>::destroyList() {
    while (first != nullptr) {
        nodeType<Type>* temp = first;
        first = first->link;
        delete temp;
    }

    last = nullptr;
    count = 0;
}

template <class Type>
Type linkedListType<Type>::front() const {
    assert(first != nullptr);
    return first->info;
}

template <class Type>
Type linkedListType<Type>::back() const {
    assert(last != nullptr);
    return last->info;
}

template <class Type>
bool linkedListType<Type>::search(const Type& searchItem) const {
    for (nodeType<Type>* cur = first;
         cur != nullptr;
         cur = cur->link) {
        if (cur->info == searchItem) {
            return true;
        }
    }

    return false;
}

template <class Type>
void linkedListType<Type>::deleteNode(const Type& deleteItem) {
    if (first == nullptr) {
        cerr << "Cannot delete from an empty list." << endl;
        return;
    }

    if (first->info == deleteItem) {
        nodeType<Type>* current = first;
        first = first->link;

        if (first == nullptr) {
            last = nullptr;
        }

        delete current;
        count--;
        return;
    }

    nodeType<Type>* trailCurrent = first;
    nodeType<Type>* current = first->link;

    while (current != nullptr &&
           !(current->info == deleteItem)) {
        trailCurrent = current;
        current = current->link;
    }

    if (current == nullptr) {
        cerr << "The item to be deleted is not in the list."
             << endl;
        return;
    }

    trailCurrent->link = current->link;

    if (current == last) {
        last = trailCurrent;
    }

    delete current;
    count--;
}

// ==========================================================
// TASK 1a - insertFirst
// ==========================================================
template <class Type>
void linkedListType<Type>::insertFirst(const Type& newItem) {
    nodeType<Type>* newNode = new nodeType<Type>;

    newNode->info = newItem;
    newNode->link = first;

    first = newNode;

    if (last == nullptr) {
        last = newNode;
    }

    count++;
}

// ==========================================================
// TASK 1b - insertLast
// ==========================================================
template <class Type>
void linkedListType<Type>::insertLast(const Type& newItem) {
    nodeType<Type>* newNode = new nodeType<Type>;

    newNode->info = newItem;
    newNode->link = nullptr;

    if (first == nullptr) {
        first = newNode;
        last = newNode;
    } else {
        last->link = newNode;
        last = newNode;
    }

    count++;
}

// ==========================================================
// TASK 2 - insertAt
// ==========================================================
template <class Type>
void linkedListType<Type>::insertAt(
    int index,
    const Type& newItem
) {
    if (index < 0 || index > count) {
        cerr << "index out of range" << endl;
        return;
    }

    if (index == 0) {
        insertFirst(newItem);
        return;
    }

    if (index == count) {
        insertLast(newItem);
        return;
    }

    nodeType<Type>* prev = first;

    for (int i = 0; i < index - 1; i++) {
        prev = prev->link;
    }

    nodeType<Type>* newNode = new nodeType<Type>;

    newNode->info = newItem;
    newNode->link = prev->link;
    prev->link = newNode;

    count++;
}

// ==========================================================
// TASK 3 - removeAt
// ==========================================================
template <class Type>
void linkedListType<Type>::removeAt(int index) {
    if (index < 0 || index >= count) {
        cerr << "index out of range" << endl;
        return;
    }

    nodeType<Type>* doomed;

    if (index == 0) {
        doomed = first;
        first = first->link;

        if (first == nullptr) {
            last = nullptr;
        }
    } else {
        nodeType<Type>* prev = first;

        for (int i = 0; i < index - 1; i++) {
            prev = prev->link;
        }

        doomed = prev->link;
        prev->link = doomed->link;

        if (doomed == last) {
            last = prev;
        }
    }

    delete doomed;
    count--;
}

// ==========================================================
// TASK 4 - removeAll
// ==========================================================
template <class Type>
int linkedListType<Type>::removeAll(const Type& item) {
    int removed = 0;

    while (first != nullptr && first->info == item) {
        nodeType<Type>* doomed = first;
        first = first->link;

        delete doomed;
        removed++;
    }

    nodeType<Type>* prev = first;

    while (prev != nullptr && prev->link != nullptr) {
        if (prev->link->info == item) {
            nodeType<Type>* doomed = prev->link;

            prev->link = doomed->link;

            delete doomed;
            removed++;
        } else {
            prev = prev->link;
        }
    }

    last = prev;
    count -= removed;

    return removed;
}

// ==========================================================
// TASK 5a - copyList
// ==========================================================
template <class Type>
void linkedListType<Type>::copyList(
    const linkedListType<Type>& otherList
) {
    for (nodeType<Type>* cur = otherList.first;
         cur != nullptr;
         cur = cur->link) {
        insertLast(cur->info);
    }
}

// ==========================================================
// TASK 5b - operator=
// ==========================================================
template <class Type>
const linkedListType<Type>& linkedListType<Type>::operator=(
    const linkedListType<Type>& otherList
) {
    if (this != &otherList) {
        destroyList();
        copyList(otherList);
    }

    return *this;
}

// ==========================================================
// TASK 6 - reverse
// ==========================================================
template <class Type>
void linkedListType<Type>::reverse() {
    nodeType<Type>* prev = nullptr;
    nodeType<Type>* cur = first;
    nodeType<Type>* next = nullptr;

    last = first;

    while (cur != nullptr) {
        next = cur->link;
        cur->link = prev;
        prev = cur;
        cur = next;
    }

    first = prev;
}

// ==========================================================
// MAIN
// ==========================================================
#ifndef AUTOGRADING

template <class Type>
void show(const char* label, const linkedListType<Type>& list) {
    cout << label << "{ ";
    list.print();
    cout << "}  (size " << list.length() << ")" << endl;
}

int main() {
    // Task 1
    cout << "=== Task 1: insertFirst / insertLast ===" << endl;

    linkedListType<int> z;

    z.insertLast(20);
    z.insertLast(30);
    z.insertFirst(10);

    show("List: ", z);

    cout << "front / back: "
         << z.front() << " / " << z.back() << endl;

    // Task 2
    cout << "\n=== Task 2: insertAt ===" << endl;

    linkedListType<int> a;

    for (int x : {10, 20, 30}) {
        a.insertLast(x);
    }

    a.insertAt(1, 99);
    show("insertAt(1, 99): ", a);

    a.insertAt(0, 5);
    show("insertAt(0, 5): ", a);

    a.insertAt(5, 77);
    show("insertAt(5, 77): ", a);

    // Task 3
    cout << "\n=== Task 3: removeAt ===" << endl;

    linkedListType<int> b;

    for (int x : {10, 20, 30, 40}) {
        b.insertLast(x);
    }

    b.removeAt(1);
    show("removeAt(1): ", b);

    b.removeAt(2);
    show("removeAt(2): ", b);

    b.insertLast(99);
    show("insertLast(99): ", b);

    // Task 4
    cout << "\n=== Task 4: removeAll ===" << endl;

    linkedListType<int> c;

    for (int x : {7, 5, 7, 7, 3, 7}) {
        c.insertLast(x);
    }

    int removed = c.removeAll(7);

    show("After removeAll(7): ", c);
    cout << "Removed: " << removed << endl;

    // Task 5
    cout << "\n=== Task 5: deep copy ===" << endl;

    linkedListType<int> original;

    for (int x : {1, 2, 3}) {
        original.insertLast(x);
    }

    linkedListType<int> copy1(original);

    linkedListType<int> copy2;
    copy2.insertLast(100);
    copy2 = original;

    copy1.insertLast(4);
    copy2.insertFirst(0);

    original = original;

    show("Original: ", original);
    show("Copy1: ", copy1);
    show("Copy2: ", copy2);

    // Task 6
    cout << "\n=== Task 6: reverse ===" << endl;

    linkedListType<int> d;

    for (int x : {1, 2, 3, 4, 5}) {
        d.insertLast(x);
    }

    show("Before reverse: ", d);

    d.reverse();

    show("After reverse: ", d);

    cout << "front / back: "
         << d.front() << " / " << d.back() << endl;

    cout << "\n=== DONE ===" << endl;

    return 0;
}

#endif
