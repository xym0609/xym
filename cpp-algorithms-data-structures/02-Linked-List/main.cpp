#include "list.h"

int main()
{
    // 创建初始链表：10 -> 20 -> 30。
    Mlist<int>* ptr = new Mlist<int>;
    Mlist<int>* second = new Mlist<int>;
    Mlist<int>* third = new Mlist<int>;

    ptr->data = 10;
    ptr->next = second;
    second->data = 20;
    second->next = third;
    third->data = 30;

    std::cout << "Initial list: ";
    print_list(ptr);
    std::cout << "Length: " << ptr->len(ptr) << '\n';

    Mlist<int>* first_node = ptr->find_key(1, ptr);
    if (first_node != nullptr)
    {
        std::cout << "Node at position 1: " << first_node->data << '\n';
    }

    Mlist<int>* value_node = ptr->find_value(20, ptr);
    if (value_node != nullptr)
    {
        std::cout << "Found value: " << value_node->data << '\n';
    }
    else
    {
        std::cout << "Value not found\n";
    }

    // 在表头插入 0，再在第 5 个位置（尾部）插入 40。
    Mlist<int>* head_node = new Mlist<int>;
    head_node->data = 0;
    if (!ptr->m_insert(1, ptr, head_node))
    {
        delete head_node;
        std::cout << "Head insertion failed\n";
    }

    Mlist<int>* tail_node = new Mlist<int>;
    tail_node->data = 40;
    if (!ptr->m_insert(5, ptr, tail_node))
    {
        delete tail_node;
        std::cout << "Tail insertion failed\n";
    }

    std::cout << "After insertion: ";
    print_list(ptr);

    // 先测试越界删除，再删除第 2 个节点。
    if (ptr->m_delete(10, ptr))
    {
        std::cout << "Unexpected: invalid deletion succeeded\n";
    }
    else
    {
        std::cout << "Invalid deletion rejected\n";
    }

    if (ptr->m_delete(2, ptr))
    {
        std::cout << "Deletion at position 2 succeeded\n";
    }
    else
    {
        std::cout << "Deletion at position 2 failed\n";
    }

    std::cout << "After deletion: ";
    print_list(ptr);

    // 统一从当前头指针释放所有节点，避免遗漏头插入的节点。
    while (ptr != nullptr)
    {
        Mlist<int>* node = ptr;
        ptr = ptr->next;
        delete node;
    }

    return 0;
}
