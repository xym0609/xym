#include "polynomial_multiplication.h"

int main()
{
    node<int>* p1 = nullptr;
    node<int>* p2 = nullptr;
    node<int>* result = nullptr;

    try
    {
        std::cout << "创建第一个多项式：" << std::endl;
        p1 = creatlist<int>();

        std::cout << "\n创建第二个多项式：" << std::endl;
        p2 = creatlist<int>();

        std::cout << "\n第一个多项式：";
        m_print(p1);
        std::cout << "第二个多项式：";
        m_print(p2);

        result = list_queue_multiply(p1, p2);
        std::cout << "\n两个多项式相乘的结果：";
        m_print(result);
    }
    catch (const std::exception& e)
    {
        std::cerr << "输入错误：" << e.what() << std::endl;
        m_delete(result);
        m_delete(p2);
        m_delete(p1);
        return 1;
    }

    m_delete(result);
    m_delete(p2);
    m_delete(p1);
    return 0;
}
