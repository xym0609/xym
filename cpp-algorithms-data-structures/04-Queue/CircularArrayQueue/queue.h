#pragma once

#include <stdexcept>

template<typename T>
class mqueue
{
private:
    T* array;
    int front;
    int rear;
    int maxsize;

public:
    explicit mqueue(int size)
    {
        if (size < 2)
        {
            throw std::invalid_argument("size must be at least 2!");
        }

        maxsize = size;
        array = new T[maxsize];
        front = 0;
        rear = 0;
    }

    mqueue(const mqueue&) = delete;
    mqueue& operator=(const mqueue&) = delete;

    ~mqueue()
    {
        delete[] array;
    }

    bool isempty() const
    {
        return front == rear;
    }

    bool isfull() const
    {
        return (rear + 1) % maxsize == front;
    }

    void m_push(const T& elem)
    {
        if (isfull())
        {
            throw std::runtime_error("queue is full!");
        }

        rear = (rear + 1) % maxsize;
        array[rear] = elem;
    }

    T m_pop()
    {
        if (isempty())
        {
            throw std::runtime_error("queue is empty!");
        }

        front = (front + 1) % maxsize;
        return array[front];
    }
};
