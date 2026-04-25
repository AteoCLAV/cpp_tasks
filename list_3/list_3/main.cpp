#include <iostream>
#include <string>
#include <stdexcept>

template <typename T>
struct Node {
    T data;
    Node<T>* prev;
    Node<T>* next;

    Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
};

template <typename T>
class DoublyLinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    size_t count;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

    ~DoublyLinkedList() {
        clear();
    }

    DoublyLinkedList(const DoublyLinkedList& other) : head(nullptr), tail(nullptr), count(0) {
        Node<T>* current = other.head;
        while (current) {
            push_back(current->data);
            current = current->next;
        }
    }

    DoublyLinkedList& operator=(const DoublyLinkedList& other) {
        if (this != &other) {
            clear();
            Node<T>* current = other.head;
            while (current) {
                push_back(current->data);
                current = current->next;
            }
        }
        return *this;
    }

    void push_front(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        if (isEmpty()) {
            head = tail = newNode;
        }
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        count++;
    }

    void push_back(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        if (isEmpty()) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
    }

    void pop_front() {
        if (isEmpty()) {
            throw std::runtime_error("List is empty");
        }
        Node<T>* temp = head;
        if (head == tail) {
            head = tail = nullptr;
        }
        else {
            head = head->next;
            head->prev = nullptr;
        }
        delete temp;
        count--;
    }

    void pop_back() {
        if (isEmpty()) {
            throw std::runtime_error("List is empty");
        }
        Node<T>* temp = tail;
        if (head == tail) {
            head = tail = nullptr;
        }
        else {
            tail = tail->prev;
            tail->next = nullptr;
        }
        delete temp;
        count--;
    }

    T& front() {
        if (isEmpty()) {
            throw std::runtime_error("List is empty");
        }
        return head->data;
    }

    const T& front() const {
        if (isEmpty()) {
            throw std::runtime_error("List is empty");
        }
        return head->data;
    }

    T& back() {
        if (isEmpty()) {
            throw std::runtime_error("List is empty");
        }
        return tail->data;
    }

    const T& back() const {
        if (isEmpty()) {
            throw std::runtime_error("List is empty");
        }
        return tail->data;
    }

    void insert(size_t index, const T& value) {
        if (index > count) {
            throw std::out_of_range("Index out of range");
        }

        if (index == 0) {
            push_front(value);
        }
        else if (index == count) {
            push_back(value);
        }
        else {
            Node<T>* current = head;
            for (size_t i = 0; i < index; i++) {
                current = current->next;
            }

            Node<T>* newNode = new Node<T>(value);
            newNode->prev = current->prev;
            newNode->next = current;
            current->prev->next = newNode;
            current->prev = newNode;
            count++;
        }
    }

    void erase(size_t index) {
        if (index >= count) {
            throw std::out_of_range("Index out of range");
        }

        if (index == 0) {
            pop_front();
        }
        else if (index == count - 1) {
            pop_back();
        }
        else {
            Node<T>* current = head;
            for (size_t i = 0; i < index; i++) {
                current = current->next;
            }

            current->prev->next = current->next;
            current->next->prev = current->prev;
            delete current;
            count--;
        }
    }

    int find(const T& value) const {
        Node<T>* current = head;
        size_t index = 0;
        while (current) {
            if (current->data == value) {
                return static_cast<int>(index);
            }
            current = current->next;
            index++;
        }
        return -1;
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    size_t size() const {
        return count;
    }

    void clear() {
        while (!isEmpty()) {
            pop_front();
        }
    }

    void print() const {
        Node<T>* current = head;
        std::cout << "[ ";
        while (current) {
            std::cout << current->data << " ";
            current = current->next;
        }
        std::cout << "]" << std::endl;
    }

    void printReverse() const {
        Node<T>* current = tail;
        std::cout << "[ ";
        while (current) {
            std::cout << current->data << " ";
            current = current->prev;
        }
        std::cout << "]" << std::endl;
    }

    T& operator[](size_t index) {
        if (index >= count) {
            throw std::out_of_range("Index out of range");
        }

        Node<T>* current = head;
        for (size_t i = 0; i < index; i++) {
            current = current->next;
        }
        return current->data;
    }

    const T& operator[](size_t index) const {
        if (index >= count) {
            throw std::out_of_range("Index out of range");
        }

        Node<T>* current = head;
        for (size_t i = 0; i < index; i++) {
            current = current->next;
        }
        return current->data;
    }
};

int main() {
    try {
        std::cout << "=== DEMONSTRATION WITH INTEGERS ===" << std::endl;
        DoublyLinkedList<int> intList;

        intList.push_back(10);
        intList.push_back(20);
        intList.push_back(30);
        intList.push_front(5);
        intList.push_front(1);

        std::cout << "List after adding elements: ";
        intList.print();

        std::cout << "Reverse order: ";
        intList.printReverse();

        std::cout << "Size: " << intList.size() << std::endl;
        std::cout << "First element: " << intList.front() << std::endl;
        std::cout << "Last element: " << intList.back() << std::endl;

        intList.insert(2, 99);
        std::cout << "After inserting 99 at position 2: ";
        intList.print();

        intList.erase(3);
        std::cout << "After deleting element at index 3: ";
        intList.print();

        int searchValue = 20;
        int pos = intList.find(searchValue);
        std::cout << "Search for " << searchValue << ": position " << pos << std::endl;

        std::cout << "Element at index 2: " << intList[2] << std::endl;
        intList[2] = 777;
        std::cout << "After modifying element at index 2: ";
        intList.print();

        intList.pop_front();
        intList.pop_back();
        std::cout << "After deleting first and last elements: ";
        intList.print();

        std::cout << "\n=== DEMONSTRATION WITH STRINGS ===" << std::endl;
        DoublyLinkedList<std::string> stringList;

        stringList.push_back("Apple");
        stringList.push_back("Banana");
        stringList.push_back("Cherry");
        stringList.push_front("Orange");

        std::cout << "String list: ";
        stringList.print();

        stringList.insert(2, "Kiwi");
        std::cout << "After inserting 'Kiwi' at position 2: ";
        stringList.print();

        std::string searchStr = "Banana";
        int strPos = stringList.find(searchStr);
        std::cout << "Search for '" << searchStr << "': position " << strPos << std::endl;

        DoublyLinkedList<std::string> copiedList = stringList;
        std::cout << "Copied list: ";
        copiedList.print();

        stringList[1] = "Mango";
        std::cout << "After modifying element at index 1: ";
        stringList.print();

        std::cout << "Reverse order: ";
        stringList.printReverse();

        stringList.clear();
        std::cout << "After clearing list (size: " << stringList.size() << "): ";
        stringList.print();

        std::cout << "\n=== DEMONSTRATION WITH DOUBLE ===" << std::endl;
        DoublyLinkedList<double> doubleList;

        doubleList.push_back(3.14);
        doubleList.push_back(2.718);
        doubleList.push_back(1.414);
        doubleList.push_front(0.577);

        std::cout << "Double list: ";
        doubleList.print();

        std::cout << "Is list empty? " << (doubleList.isEmpty() ? "Yes" : "No") << std::endl;
        std::cout << "Size: " << doubleList.size() << std::endl;

    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}