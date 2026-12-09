#pragma once

#include <stdexcept>

template<typename T>
class array_stack
{
public:
    explicit array_stack(int size)
    {
        if (size < 0)
        {
            throw std::invalid_argument("Invalid stack size!");
        }

        maxsize = size;
        top = -1;
        stack_array = new T[size];
    }

    // 禁止浅拷贝：该类独占管理 stack_array 指向的动态数组。
    array_stack(const array_stack&) = delete;
    array_stack& operator=(const array_stack&) = delete;

    bool isfull() const
    {
        return maxsize == top + 1;
    }

    bool push(const T& elem)
    {
        if (isfull())
        {
            return false;
        }

        stack_array[++top] = elem;
        return true;
    }

    bool isempty() const
    {
        return top == -1;
    }

    T pop()
    {
        if (isempty())
        {
            throw std::runtime_error("Stack is empty!");
        }

        return stack_array[top--];
    }

    T gettop() const
    {
        if (isempty())
        {
            throw std::runtime_error("Stack is empty!");
        }

        return stack_array[top];
    }

    int getsize() const
    {
        return top + 1;
    }

    ~array_stack()
    {
        delete[] stack_array;
    }

private:
    int maxsize;
    T* stack_array;
    int top;
};
