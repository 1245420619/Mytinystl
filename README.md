# MyTinySTL

## 简介

MyTinySTL 是我的第一个 C++ 项目，主要用于通过手写实现来加深对常见数据结构与 STL 组件的理解。项目包含类型萃取、空间配置器、迭代器、算法、容器与容器配接器等模块，并配有对应测试。

## 测试环境

| 项目 | 说明 |
| --- | --- |
| 操作系统 | Windows 10 + WSL2（Ubuntu 26.04.1 LTS） |
| 编译器 | g++ / clang++（15.2.0） |
| 编辑器 | VS Code 1.151.1 |

## 项目结构

```text
MyTinySTL/
├── type_traits          # 类型萃取
├── utility              # 工具组件
├── pair                 # 键值对工具
├── allocator            # 空间配置器
├── alloc                # 内存分配
├── iterator             # 迭代器
├── algorithm            # 算法
├── uninitialized        # 未初始化内存算法
├── functional           # 函数对象
├── vector               # 向量容器
├── deque                # 双端队列容器
├── rbtree_node          # 红黑树节点
├── rbtree               # 红黑树
├── stack                # 栈配接器
├── queue                # 队列配接器
└── test/
    ├── vectortest
    ├── dequetest
    ├── stacktest
    ├── queuetest
    ├── heaptest
    └── rbtreetest
```

## 模块说明

- **类型萃取与工具**：`type_traits`、`utility`、`pair`
- **配置器**：`allocator`、`alloc`
- **迭代器**：`iterator`
- **算法**：`algorithm`、`uninitialized`、`functional`
- **容器**：`vector`、`deque`
- **红黑树**：`rbtree_node`、`rbtree`
- **配接器**：`stack`、`queue`
- **测试**：`vectortest`、`dequetest`、`stacktest`、`queuetest`、`heaptest`、`rbtreetest`

## 构建与测试

```bash
g++ -std=c++11 test/vectortest.cpp -o vectortest
./vectortest
```

> 请根据实际目录和编译方式调整命令。

## 说明

本项目主要用于个人学习与练习，代码实现参考了 STL 的设计思想，但并非完整 STL 实现。
