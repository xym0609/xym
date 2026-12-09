# Circular Array Queue（循环顺序队列）

使用动态数组实现的模板循环队列，采用“牺牲一个存储单元”的方式区分队空和队满。

## 指针约定

本实现沿用课程中的定义：

- `front`：指向队头元素前一个位置。
- `rear`：指向队尾元素。
- 初始化时 `front = rear = 0`，表示空队列。
- 入队时先移动 `rear`，再写入元素。
- 出队时先移动 `front`，再读取元素。

判空条件：

```cpp
front == rear
```

判满条件：

```cpp
(rear + 1) % maxsize == front
```

由于需要空出一个位置，数组容量为 `maxsize` 时，最多存储 `maxsize - 1` 个元素。

## 文件说明

- `queue.h`：模板循环队列实现。
- `main.cpp`：基础功能、循环回绕、队满和队空异常测试。

## 编译运行

使用 g++：

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o queue
./queue
```

预期输出：

```text
10
20
queue is full!
30
40
50
60
queue is empty!
```

## 复杂度

| 操作 | 时间复杂度 |
|---|---|
| 入队 `m_push` | O(1) |
| 出队 `m_pop` | O(1) |
| 判空 `isempty` | O(1) |
| 判满 `isfull` | O(1) |

空间复杂度：O(maxsize)。

## 当前实现的边界

- 队列满时入队会抛出 `std::runtime_error`。
- 队列空时出队会抛出 `std::runtime_error`。
- 已禁用拷贝构造和拷贝赋值，避免动态数组发生浅拷贝和重复释放。
- 当前是基础教学实现；后续可以继续练习移动语义、异常安全和更完整的单元测试。
