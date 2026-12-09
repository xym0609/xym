#include <iostream>
#include "list_stack.h"

int main()
{
    list_stack<int> stack;

    std::cout << std::boolalpha;
    std::cout << "Initially empty: " << stack.isempty() << '\n';

    stack.m_push(10);
    stack.m_push(20);
    stack.m_push(30);

    std::cout << "Top: " << stack.gettop() << '\n';
    std::cout << "Size: " << stack.getsize() << '\n';

    std::cout << "Pop: " << stack.m_pop() << '\n';
    std::cout << "Pop: " << stack.m_pop() << '\n';
    std::cout << "Pop: " << stack.m_pop() << '\n';
    std::cout << "Empty after pops: " << stack.isempty() << '\n';

    try
    {
        stack.m_pop();
    }
    catch (const std::runtime_error& error)
    {
        std::cout << "Expected exception: " << error.what() << '\n';
    }

    stack.m_push(100);
    stack.m_push(200);
    stack.clear();
    std::cout << "Size after clear: " << stack.getsize() << '\n';

    return 0;
}
