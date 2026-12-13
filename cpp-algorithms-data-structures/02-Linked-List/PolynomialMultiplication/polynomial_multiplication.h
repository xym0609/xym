#pragma once

#include <iostream>
#include <stdexcept>

// Forward declaration.
template<typename T>
class node;

template<typename T>
node<T>* list_queue_multiply(node<T>* p1, node<T>* p2);

template<typename T>
node<T>* creatlist();

template<typename T>
void Attach(const T& coef, int expon, node<T>** prear);

template<typename T>
void m_delete(node<T>* p);

template<typename T>
void m_print(node<T>* p);

// One node represents coef * x^expon.
template<typename T>
class node
{
    friend node<T>* list_queue_multiply<T>(node<T>* p1, node<T>* p2);
    friend node<T>* creatlist<T>();
    friend void Attach<T>(const T& coef, int expon, node<T>** prear);
    friend void m_delete<T>(node<T>* p);
    friend void m_print<T>(node<T>* p);

private:
    T coef;
    int expon;
    node<T>* next;

public:
    node() : coef{}, expon(0), next(nullptr) {}
    node(const T& c, int e) : coef(c), expon(e), next(nullptr) {}
};

// Append a term to the tail of a list.
template<typename T>
void Attach(const T& coef, int expon, node<T>** prear)
{
    node<T>* p = new node<T>(coef, expon);
    (*prear)->next = p;
    *prear = p;
}

// Multiply two polynomials represented by lists in strictly descending
// exponent order. The input lists are not modified.
template<typename T>
node<T>* list_queue_multiply(node<T>* p1, node<T>* p2)
{
    if (!p1 || !p2)
    {
        return nullptr;
    }

    node<T> dummy;
    node<T>* rear = &dummy;

    for (node<T>* left = p1; left; left = left->next)
    {
        for (node<T>* right = p2; right; right = right->next)
        {
            const T product = left->coef * right->coef;
            if (product == T{})
            {
                continue;
            }

            const int exponent = left->expon + right->expon;
            node<T>* previous = &dummy;

            // Keep result terms in strictly descending exponent order.
            while (previous->next && previous->next->expon > exponent)
            {
                previous = previous->next;
            }

            if (previous->next && previous->next->expon == exponent)
            {
                previous->next->coef += product;

                // Remove a term whose coefficient becomes zero.
                if (previous->next->coef == T{})
                {
                    node<T>* redundant = previous->next;
                    previous->next = redundant->next;
                    delete redundant;
                }
            }
            else
            {
                node<T>* term = new node<T>(product, exponent);
                term->next = previous->next;
                previous->next = term;
                if (!term->next)
                {
                    rear = term;
                }
            }
        }
    }

    (void)rear; // Retained to make the tail-pointer role explicit in this exercise.
    return dummy.next;
}

// Read terms in strictly descending exponent order.
template<typename T>
node<T>* creatlist()
{
    node<T> dummy;
    node<T>* rear = &dummy;

    int n = 0;
    std::cout << "请输入多项式项数：" << std::endl;
    if (!(std::cin >> n) || n < 0)
    {
        throw std::invalid_argument("项数必须是非负整数");
    }

    int previous_exponent = 0;
    bool has_previous = false;

    for (int i = 0; i < n; ++i)
    {
        T coef{};
        int expon = 0;
        std::cout << "请输入第 " << i + 1 << " 项的系数和指数：";
        if (!(std::cin >> coef >> expon))
        {
            m_delete(dummy.next);
            throw std::invalid_argument("系数或指数输入无效");
        }

        if (has_previous && expon >= previous_exponent)
        {
            m_delete(dummy.next);
            throw std::invalid_argument("输入项必须按指数严格降序排列，且指数不能重复");
        }

        Attach(coef, expon, &rear);
        previous_exponent = expon;
        has_previous = true;
    }

    return dummy.next;
}

// Release all nodes in a list.
template<typename T>
void m_delete(node<T>* p)
{
    while (p)
    {
        node<T>* current = p;
        p = p->next;
        delete current;
    }
}

// Print a polynomial. A null list represents the zero polynomial.
template<typename T>
void m_print(node<T>* p)
{
    if (!p)
    {
        std::cout << "0" << std::endl;
        return;
    }

    bool first = true;
    while (p)
    {
        if (!first && p->coef >= T{})
        {
            std::cout << " + ";
        }
        else if (!first)
        {
            std::cout << " ";
        }

        std::cout << p->coef << "x^" << p->expon;
        first = false;
        p = p->next;
    }
    std::cout << std::endl;
}
