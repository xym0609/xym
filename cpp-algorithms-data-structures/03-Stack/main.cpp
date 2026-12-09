#include <iostream>
#include "array_stack.h"

int main()
{
    array_stack<int> s(3);

    std::cout << std::boolalpha;

    std::cout << "Push 10: " << s.push(10) << '\n';
    std::cout << "Push 20: " << s.push(20) << '\n';
    std::cout << "Push 30: " << s.push(30) << '\n';
    std::cout << "Push 40 (full): " << s.push(40) << '\n';

    std::cout << "Top: " << s.gettop() << '\n';
    std::cout << "Pop: " << s.pop() << '\n';
    std::cout << "Pop: " << s.pop() << '\n';

    std::cout << "Size: " << s.getsize() << '\n';
    std::cout << "Empty: " << s.isempty() << '\n';
    std::cout << "Full: " << s.isfull() << '\n';

    std::cout << "Pop: " << s.pop() << '\n';
    std::cout << "Empty after all pops: " << s.isempty() << '\n';

    try
    {
        s.pop();
    }
    catch (const std::runtime_error& e)
    {
        std::cout << "Expected exception: " << e.what() << '\n';
    }

    return 0;
}
