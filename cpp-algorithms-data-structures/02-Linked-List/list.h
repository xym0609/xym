#pragma once

#include <iostream>

template <typename T>
class Mlist
{
public:
    T data{};
    Mlist<T>* next = nullptr;

    Mlist() = default;

    // 返回从 ptr 开始的链表长度。
    int len(Mlist<T>* ptr) const
    {
        int count = 0;
        for (Mlist<T>* p = ptr; p != nullptr; p = p->next)
        {
            ++count;
        }
        return count;
    }

    // 按 1-based 位置查找节点；位置非法或越界时返回 nullptr。
    Mlist<T>* find_key(int key, Mlist<T>* ptr) const
    {
        if (key < 1)
        {
            return nullptr;
        }

        Mlist<T>* p = ptr;
        for (int position = 1; p != nullptr && position < key; ++position)
        {
            p = p->next;
        }
        return p;
    }

    // 按值查找第一个匹配节点；未找到时返回 nullptr。
    Mlist<T>* find_value(const T& value, Mlist<T>* ptr) const
    {
        Mlist<T>* p = ptr;
        while (p != nullptr && p->data != value)
        {
            p = p->next;
        }
        return p;
    }

    // 在 1-based 位置插入一个由调用者创建、尚未连接到其他链表的节点。
    bool m_insert(int pos, Mlist<T>*& ptr, Mlist<T>* m_new) const
    {
        if (pos < 1 || m_new == nullptr)
        {
            return false;
        }

        if (pos == 1)
        {
            m_new->next = ptr;
            ptr = m_new;
            return true;
        }

        Mlist<T>* lastp = find_key(pos - 1, ptr);
        if (lastp == nullptr)
        {
            return false;
        }

        m_new->next = lastp->next;
        lastp->next = m_new;
        return true;
    }

    // 删除 1-based 位置上的节点，并释放该节点。
    bool m_delete(int pos, Mlist<T>*& ptr) const
    {
        if (pos < 1 || ptr == nullptr)
        {
            return false;
        }

        if (pos == 1)
        {
            Mlist<T>* p = ptr;
            ptr = p->next;
            p->next = nullptr;
            delete p;
            return true;
        }

        Mlist<T>* lastp = find_key(pos - 1, ptr);
        if (lastp == nullptr || lastp->next == nullptr)
        {
            return false;
        }

        Mlist<T>* p = lastp->next;
        lastp->next = p->next;
        p->next = nullptr;
        delete p;
        return true;
    }
};

template <typename T>
void print_list(const Mlist<T>* ptr)
{
    const Mlist<T>* p = ptr;
    while (p != nullptr)
    {
        std::cout << p->data << ' ';
        p = p->next;
    }
    std::cout << '\n';
}
