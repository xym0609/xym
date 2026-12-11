#include "polynomial_addition.h"

int main()
{
    try
    {
        std::cout << "创建第一个多项式：" << std::endl;
        node<int>* p1 = creatlist<int>();

        std::cout << "\n创建第二个多项式：" << std::endl;
        node<int>* p2 = nullptr;
        try
        {
            p2 = creatlist<int>();
        }
        catch (...)
        {
            m_delete(p1);
            throw;
        }

        std::cout << "\n第一个多项式：";
        printlist(p1);
        std::cout << "第二个多项式：";
        printlist(p2);

        node<int>* result = add(p1, p2);
        std::cout << "\n两个多项式相加的结果：";
        printlist(result);

        m_delete(p1);
        m_delete(p2);
        m_delete(result);
    }
    catch (const std::exception& e)
    {
        std::cerr << "输入错误：" << e.what() << std::endl;
        return 1;
    }

    return 0;
}
