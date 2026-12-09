#include <iostream>
#include "queue.h"

int main()
{
    // maxsize = 5 means the circular queue can store at most 4 elements.
    mqueue<int> q(5);

    q.m_push(10);
    q.m_push(20);
    q.m_push(30);

    std::cout << q.m_pop() << '\n'; // 10
    std::cout << q.m_pop() << '\n'; // 20

    // Exercise rear wrapping around to the beginning of the array.
    q.m_push(40);
    q.m_push(50);
    q.m_push(60);

    // The queue is now full: one array slot is intentionally left unused.
    try
    {
        q.m_push(70);
    }
    catch (const std::runtime_error& error)
    {
        std::cout << error.what() << '\n';
    }

    // The remaining elements should be dequeued in FIFO order.
    std::cout << q.m_pop() << '\n'; // 30
    std::cout << q.m_pop() << '\n'; // 40
    std::cout << q.m_pop() << '\n'; // 50
    std::cout << q.m_pop() << '\n'; // 60

    // Dequeue from an empty queue should throw an exception.
    try
    {
        q.m_pop();
    }
    catch (const std::runtime_error& error)
    {
        std::cout << error.what() << '\n';
    }

    return 0;
}
