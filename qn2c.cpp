#include <cstddef>
#include <stdexcept>
#include <utility>
 
// Linked list Stack: last item inserted is the first removed.
template <typename T>
class Stack {
private:
    struct Node {
        T data;
        Node* next;
        explicit Node(const T& value) : data(value), next(nullptr) {}
    };
 
    Node* topNode;
    std::size_t count;
 
public:
    Stack() : topNode(nullptr), count(0) {}
 
    // Prevent unsafe shallow copies of the linked nodes.
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;
 
    ~Stack() {
        clear();
    }
 
    void push(const T& value) {
        Node* node = new Node(value);
        node->next = topNode;
        topNode = node;
        ++count;
    }
 
    void pop() {
        if (empty())
            throw std::runtime_error("Stack underflow: boot is empty");
 
        Node* oldTop = topNode;
        topNode = topNode->next;
        delete oldTop;
        --count;
    }
 
    T& top() {
        if (empty()) throw std::runtime_error("Stack is empty");
        return topNode->data;
    }
 
    const T& top() const {
        if (empty()) throw std::runtime_error("Stack is empty");
        return topNode->data;
    }
 
    std::size_t size() const { return count; }
    bool empty() const { return topNode == nullptr; }
 
    void clear() {
        while (topNode != nullptr) {
            Node* oldTop = topNode;
            topNode = topNode->next;
            delete oldTop;
        }
        count = 0;
    }
};
 
// Fixed-capacity circular-buffer Queue.
template <typename T>
class CircularQueue {
private:
    T* data;
    std::size_t capacity;
    std::size_t head;
    std::size_t tail;
    std::size_t count;
 
    static T* allocate(std::size_t cap) {
        if (cap == 0)
            throw std::invalid_argument("Queue capacity must be positive");
        return new T[cap];
    }
 
public:
    explicit CircularQueue(std::size_t cap)
        : data(allocate(cap)), capacity(cap), head(0), tail(0), count(0) {}
 
    // Prevent unsafe shallow copies of the allocated array.
    CircularQueue(const CircularQueue&) = delete;
    CircularQueue& operator=(const CircularQueue&) = delete;
 
    ~CircularQueue() { delete[] data; }
 
    bool enqueue(const T& value) {
        if (full()) return false;
        data[tail] = value;
        tail = (tail + 1) % capacity;
        ++count;
        return true;
    }
 
    bool dequeue() {
        if (empty()) return false;
        head = (head + 1) % capacity;
        --count;
        return true;
    }
 
    const T& front() const {
        if (empty()) throw std::runtime_error("Queue is empty");
        return data[head];
    }
 
    bool empty() const { return count == 0; }
    bool full() const { return count == capacity; }
    std::size_t size() const { return count; }
};