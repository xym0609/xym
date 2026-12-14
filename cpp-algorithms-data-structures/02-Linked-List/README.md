# 单链表（模板实现）

## 1. 项目说明

本练习使用 C++ 模板类实现带头指针的单链表，重点理解链式存储、节点之间的指针关系，以及插入和删除时指针的修改。

- 存储方式：节点在内存中动态分配，节点之间通过 `next` 指针连接
- 位置规则：接口使用从 1 开始的逻辑位置（1-based）
- 元素类型：通过模板参数 `T` 指定
- 当前定位：数据结构学习练习，不是标准库容器的替代品

## 2. 文件结构

```text
02-Linked-List/
├── list.h
├── main.cpp
├── PolynomialAddition/
│   ├── polynomial_addition.h
│   ├── polynomial_addition.cpp
│   └── README.md
├── PolynomialMultiplication/
│   ├── polynomial_multiplication.h
│   ├── polynomial_multiplication.cpp
│   └── README.md
├── ReverseKGroup/
│   ├── reverse_k_group.h
│   ├── reverse_k_group.cpp
│   └── README.md
└── README.md
```

## 3. 已实现操作

| 操作 | 接口 | 说明 |
|---|---|---|
| 获取长度 | `len(ptr)` | 遍历链表并返回节点数 |
| 按位置查找 | `find_key(key, ptr)` | 返回指定位置节点；非法或越界时返回 `nullptr` |
| 按值查找 | `find_value(value, ptr)` | 返回第一个匹配节点；未找到时返回 `nullptr` |
| 插入节点 | `m_insert(pos, ptr, node)` | 在指定位置插入调用者创建的节点 |
| 删除节点 | `m_delete(pos, ptr)` | 删除指定位置节点并释放其内存 |
| 遍历输出 | `print_list(ptr)` | 按链表顺序输出节点数据 |

## 4. 时间复杂度

设链表长度为 n：

| 操作 | 时间复杂度 | 原因 |
|---|---:|---|
| 获取长度 | O(n) | 需要遍历全部节点 |
| 按位置查找 | O(n) | 最坏情况下遍历到尾节点 |
| 按值查找 | O(n) | 最坏情况下遍历全部节点 |
| 插入 | O(n) | 需要先找到插入位置的前驱节点；头插为 O(1) |
| 删除 | O(n) | 需要先找到待删除节点的前驱节点；删除头节点为 O(1) |
| 遍历输出 | O(n) | 每个节点访问一次 |

## 5. 编译与运行

需要支持 C++11 或更高版本的编译器。在当前目录执行：

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o linked_list_demo
./linked_list_demo
```

在 Visual Studio 中，将 `main.cpp` 和 `list.h` 添加到同一个 C++ 项目后运行。

## 6. 测试覆盖

`main.cpp` 包含以下演示：

- 创建并遍历初始链表
- 获取链表长度
- 按位置查找
- 按值查找成功
- 在表头插入节点
- 在尾部插入节点
- 越界删除失败
- 删除合法位置上的节点
- 再次遍历检查删除结果
- 从当前头指针释放全部节点

## 7. 当前实现边界

- 这是单链表的基础练习，尚未实现双链表、哨兵头节点和迭代器。
- 插入接口接收调用者创建的节点指针；调用者需要保证传入节点尚未属于其他链表，并在插入失败时自行释放该节点。
- 删除接口会直接 `delete` 被删除的节点；调用者不应继续使用该节点指针。
- 当前示例使用裸指针和手动内存管理，后续可在学习 RAII、智能指针和拷贝控制后进一步改进。

## 8. 链表应用

- [PolynomialAddition](./PolynomialAddition/)：使用双指针归并两个按指数降序排列的链表，完成一元多项式相加。
- [PolynomialMultiplication](./PolynomialMultiplication/)：枚举两边的项并有序插入结果链表，完成一元多项式相乘。
- [ReverseKGroup](./ReverseKGroup/)：每 k 个节点为一组进行反转，末尾不足 k 个节点时保持原顺序。
