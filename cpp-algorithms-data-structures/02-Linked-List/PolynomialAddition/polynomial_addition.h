#pragma once

#include <iostream>
#include <stdexcept>

// Forward declaration of the node template.
template<typename T>
class node;

// Function-template declarations.
template<typename T>
node<T>* creatlist();

template<typename T>
void printlist(node<T>* p);

template<typename T>
void m_delete(node<T>* p);

template<typename T>
void Attach(T c, int e, node<T>** prear);

template<typename T>
node<T>* add(node<T>* p1, node<T>* p2);

// A node stores one term: coef * x^expon.
template<typename T>
class node
{
    friend node<T>* creatlist<T>();
    friend void printlist<T>(node<T>* p);
    friend void m_delete<T>(node<T>* p);
    friend node<T>* add<T>(node<T>* p1, node<T>* p2);
    friend void Attach<T>(T c, int e, node<T>** prear);

private:
    T coef;
    int expon;
    node<T>* next;

public:
    node() : coef{}, expon(0), next(nullptr) {}
    node(T c, int e) : coef(c), expon(e), next(nullptr) {}
};

// Append one term to the tail of a linked list.
template<typename T>
void Attach(T c, int e, node<T>** prear)
{
    node<T>* p = new node<T>(c, e);
    (*prear)->next = p;
    *prear = p;
}

// Add two polynomials whose terms are sorted by descending exponent.
// The input lists are not modified; a new result list is allocated.
template<typename T>
node<T>* add(node<T>* p1, node<T>* p2)
{
    node<T>* dummy = new node<T>;
    node<T>* rear = dummy;

    while (p1 && p2)
    {
        if (p1->expon > p2->expon)
        {
            Attach(p1->coef, p1->expon, &rear);
            p1 = p1->next;
        }
        else if (p1->expon < p2->expon)
        {
            Attach(p2->coef, p2->expon, &rear);
            p2 = p2->next;
        }
        else
        {
            T sumcoef = p1->coef + p2->coef;
            if (sumcoef != T{})
            {
                Attach(sumcoef, p1->expon, &rear);
            }
            p1 = p1->next;
            p2 = p2->next;
        }
    }

    for (; p1; p1 = p1->next)
    {
        Attach(p1->coef, p1->expon, &rear);
    }

    for (; p2; p2 = p2->next)
    {
        Attach(p2->coef, p2->expon, &rear);
    }

    node<T>* result = dummy->next;
    delete dummy;
    return result;
}

// Release every node in a linked list.
template<typename T>
void m_delete(node<T>* p)
{
    while (p)
    {
        node<T>* temp = p;
        p = p->next;
        delete temp;
    }
}

// Read a polynomial from standard input. Enter terms in descending exponent order.
template<typename T>
node<T>* creatlist()
{
    node<T>* dummy = new node<T>;
    node<T>* rear = dummy;

    int n;
    std::cout << "请输入多项式项数：" << std::endl;
    if (!(std::cin >> n) || n < 0)
    {
        delete dummy;
        throw std::invalid_argument("项数必须是非负整数");
    }

    for (int i = 0; i < n; ++i)
    {
        T coef;
        int expon;
        std::cout << "请输入第 " << i + 1 << " 项的系数和指数：";
        if (!(std::cin >> coef >> expon))
        {
            m_delete(dummy->next);
            delete dummy;
            throw std::invalid_argument("系数或指数输入无效");
        }
        Attach(coef, expon, &rear);
    }

    node<T>* result = dummy->next;
    delete dummy;
    return result;
}

// Print a polynomial list.
template<typename T>
void printlist(node<T>* p)
{
    if (!p)
    {
        std::cout << "0" << std::endl;
        return;
    }

    while (p)
    {
        std::cout << p->coef << "x^" << p->expon;
        if (p->next)
        {
            std::cout << " + ";
        }
        p = p->next;
    }
    std::cout << std::endl;
}
