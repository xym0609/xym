#include "array.h"
#include <iostream>

using namespace std;

template<typename T>
void print_array(const Myarray<T>& array)
{
    for (int i = 0; i < array.len(); i++)
    {
        T value;
        if (array.findby_key(i, value))
        {
            cout << value << " ";
        }
    }
    cout << endl;
}

int main()
{
    Myarray<int> my_array;

    // 空表删除：应失败
    cout << "空表删除结果：" << my_array.m_delete(0) << endl;

    // 依次插入元素
    my_array.m_insert(0, 10);
    my_array.m_insert(1, 20);
    my_array.m_insert(2, 30);
    my_array.m_insert(3, 40);
    my_array.m_insert(4, 50);

    // 在中间位置插入，验证元素后移
    my_array.m_insert(3, 100);
    my_array.m_insert(4, 50);
    my_array.m_insert(4, 600);
    my_array.m_insert(4, 700);
    my_array.m_insert(4, 800);

    // 当前容量为 10，继续插入应失败
    if (!my_array.m_insert(10, 900))
    {
        cout << "数组已满，插入失败" << endl;
    }

    // 非法位置插入应失败
    if (!my_array.m_insert(100, 10000))
    {
        cout << "插入位置不合法，插入失败" << endl;
    }

    cout << "当前数组：" << endl;
    print_array(my_array);
    cout << "当前长度：" << my_array.len() << endl;

    int value = 0;

    // 合法下标查找
    if (my_array.findby_key(9, value))
    {
        cout << "下标 9 对应的元素为：" << value << endl;
    }

    // 非法下标查找
    if (!my_array.findby_key(200, value))
    {
        cout << "下标不合法，查找失败" << endl;
    }

    // 删除首元素和末尾元素
    my_array.m_delete(0);
    int lastpos = my_array.len() - 1;
    my_array.m_delete(lastpos);

    cout << "删除首尾元素后：" << endl;
    print_array(my_array);

    // 按值查找
    int pos1 = my_array.findby_value(1000);
    if (pos1 != -1)
    {
        cout << "找到 1000，下标为：" << pos1 << endl;
    }
    else
    {
        cout << "没有找到 1000" << endl;
    }

    int pos2 = my_array.findby_value(100);
    if (pos2 != -1)
    {
        cout << "找到 100，下标为：" << pos2 << endl;
    }
    else
    {
        cout << "没有找到 100" << endl;
    }

    // 清空顺序表
    my_array.make_emptyarray();
    cout << "清空后的长度：" << my_array.len() << endl;

    return 0;
}
