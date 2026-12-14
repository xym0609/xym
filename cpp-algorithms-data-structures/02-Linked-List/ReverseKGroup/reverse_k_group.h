#pragma once

#include <iostream>
#include <stdexcept>

template<typename T>
class node;

template<typename T>
node<T>* creatlist();

template<typename T>
void Attach(const T& elem, node<T>** prear);

template<typename T>
void m_print(node<T>* p);

template<typename T>
node<T>* reverse(int k, node<T>* p);

template<typename T>
int Count(node<T>* p);

template<typename T>
void m_delete(node<T>* p);

template<typename T>
node<T>* reversekgroup(int k, node<T>* p);

template<typename T>
class node
{
    friend node<T>* creatlist<T>();
    friend void Attach<T>(const T& elem, node<T>** prear);
    friend void m_print<T>(node<T>* p);
    friend node<T>* reverse<T>(int k, node<T>* p);
    friend int Count<T>(node<T>* p);
    friend void m_delete<T>(node<T>* p);
    friend node<T>* reversekgroup<T>(int k, node<T>* p);

private:
    T data;
    node<T>* next;

public:
    node() : data{}, next(nullptr) {}
    explicit node(const T& elem) : data(elem), next(nullptr) {}
};

template<typename T>
node<T>* creatlist()
{
    node<T>* front = new node<T>;
    node<T>* rear = front;

    std::cout << "要创建几项的链表？" << std::endl;
    int num;
    std::cin >> num;

    for (int i = 0; i < num; ++i)
    {
        std::cout << "输入第" << i + 1 << "项的 Data" << std::endl;
        T m_data{};
        std::cin >> m_data;
        Attach(m_data, &rear);
    }

    node<T>* first = front->next;
    delete front;
    return first;
}

template<typename T>
void Attach(const T& elem, node<T>** prear)
{
    node<T>* p = new node<T>(elem);
    (*prear)->next = p;
    *prear = p;
}

template<typename T>
void m_print(node<T>* p)
{
    while (p != nullptr)
    {
        std::cout << p->data << " ";
        p = p->next;
    }
}

template<typename T>
node<T>* reverse(int k, node<T>* p)
{
    if (k <= 0)
    {
        throw std::invalid_argument("k must be positive!");
    }

    if (k == 1 || p == nullptr)
    {
        return p;
    }

    // 先确认节点数足够，避免反转到一半才发现链表长度不足。
    node<T>* check = p;
    for (int i = 0; i < k; ++i)
    {
        if (check == nullptr)
        {
            throw std::invalid_argument("k exceeds list length!");
        }
        check = check->next;
    }

    node<T>* new_head = check;
    node<T>* current = p;

    for (int i = 0; i < k; ++i)
    {
        node<T>* next = current->next;
        current->next = new_head;
        new_head = current;
        current = next;
    }

    return new_head;
}

template<typename T>
int Count(node<T>* p)
{
    int count = 0;
    while (p != nullptr)
    {
        ++count;
        p = p->next;
    }
    return count;
}

template<typename T>
void m_delete(node<T>* p)
{
    while (p != nullptr)
    {
        node<T>* temp = p;
        p = p->next;
        delete temp;
    }
}

template<typename T>
node<T>* reversekgroup(int k, node<T>* p)
{
    if (k <= 0)
    {
        throw std::invalid_argument("k must be positive!");
    }

    if (k == 1 || p == nullptr)
    {
        return p;
    }

    if (Count(p) < k)
    {
        throw std::invalid_argument("k exceeds list length!");
    }

    node<T>* head = nullptr;
    node<T>* previous_tail = nullptr;
    node<T>* current = p;

    while (current != nullptr)
    {
        // 先检查剩余节点是否足够 k 个；不足时保留这一段原样。
        node<T>* next_group = current;
        for (int i = 0; i < k; ++i)
        {
            if (next_group == nullptr)
            {
                return head;
            }
            next_group = next_group->next;
        }

        node<T>* current_group_tail = current;
        node<T>* new_group_head = reverse(k, current);

        if (head == nullptr)
        {
            head = new_group_head;
        }

        if (previous_tail != nullptr)
        {
            previous_tail->next = new_group_head;
        }

        previous_tail = current_group_tail;
        current = next_group;
    }

    return head;
}
