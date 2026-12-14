#include "reverse_k_group.h"

int main()
{
    node<int>* head = creatlist<int>();

    std::cout << "原链表：" << std::endl;
    m_print(head);
    std::cout << std::endl;

    std::cout << "要反转几项？" << std::endl;
    int k;
    std::cin >> k;

    node<int>* result = head;

    try
    {
        result = reversekgroup(k, head);
        std::cout << "反转后的结果为：" << std::endl;
        m_print(result);
        std::cout << std::endl;
    }
    catch (const std::invalid_argument& e)
    {
        std::cout << e.what() << std::endl;
    }

    // 反转后头指针可能改变，因此统一释放最终链表。
    m_delete(result);
    return 0;
}
