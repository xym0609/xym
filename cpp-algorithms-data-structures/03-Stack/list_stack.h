#pragma once

#include <stdexcept>

template<typename T>
class list_stack;

template<typename T>
class list_stack_node
{
    friend class list_stack<T>;

private:
    T data;
    list_stack_node<T>* next;

    explicit list_stack_node(const T& value)
        : data(value), next(nullptr) {}
};

template<typename T>
class list_stack
{
private:
    list_stack_node<T>* top;
    int count;

public:
    list_stack() : top(nullptr), count(0) {}

    // 裸指针管理节点，禁止默认浅拷贝。
    list_stack(const list_stack&) = delete;
    list_stack& operator=(const list_stack&) = delete;

    ~list_stack()
    {
        clear();
    }

    void clear()
    {
        while (top != nullptr)
        {
            list_stack_node<T>* temp = top;
            top = top->next;
            delete temp;
        }
        count = 0;
    }

    void m_push(const T& elem)
    {
        list_stack_node<T>* node = new list_stack_node<T>(elem);
        node->next = top;
        top = node;
        ++count;
    }

    bool isempty() const
    {
        return top == nullptr;
    }

    T gettop() const
    {
        if (isempty())
        {
            throw std::runtime_error("Stack is empty!");
        }
        return top->data;
    }

    T m_pop()
    {
        if (isempty())
        {
            throw std::runtime_error("Stack is empty!");
        }

        T elem = top->data;
        list_stack_node<T>* temp = top;
        top = top->next;
        delete temp;
        --count;
        return elem;
    }

    int getsize() const
    {
        return count;
    }
};
