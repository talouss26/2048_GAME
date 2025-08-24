#include "Queue.h"
#include <algorithm>

Queue::Queue(int n) {
    size = n > 0 ? n : 1;
    arr = new int[size];
    front = rear = 0;
    // Khởi tạo 0 để chắc chắn
    std::fill(arr, arr + size, 0);
}

Queue::~Queue() {
    delete[] arr;
}

int Queue::getFront() const {
    return front;
}

void Queue::push(int value) {
    // Tránh tràn: nếu đầy thì bỏ qua (giữ API cũ không báo lỗi)
    if (rear - front >= size) return;
    arr[rear % size] = value;
    ++rear;
    // thu gọn chỉ số để tránh overflow rất dài
    if (front >= size && rear >= size) {
        front %= size;
        rear  %= size;
    }
}

int Queue::pop() {
    if (isEmpty()) return 0;
    int v = arr[front % size];
    ++front;
    if (front >= size && rear >= size) {
        front %= size;
        rear  %= size;
    }
    return v;
}

int Queue::peek() {
    return isEmpty() ? -1 : arr[front % size];
}

bool Queue::isEmpty() {
    return front == rear;
}

void Queue::reset() {
    front = rear = 0;
    std::fill(arr, arr + size, 0);
}
