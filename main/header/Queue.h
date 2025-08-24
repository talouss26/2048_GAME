#pragma once

class Queue {
private:
    int* arr;
    int front, rear, size;

public:
    Queue(int n);
    ~Queue();

    void push(int value);
    int pop();
    int peek();
    bool isEmpty();
    void reset();
    int getFront() const;

};
