## Mytinystl
简介
MyTinySTL 是我的第一个 C++ 项目，主要用于通过手写实现来加深对常见数据结构与 STL 组件的理解。项目包含类型萃取、空间配置器、迭代器、算法、容器与容器配接器等模块，并配有对应测试。

测试环境
项目	说明
操作系统	Linux (WSL2)
编译器	g++ / clang++（请填写实际版本）
编辑器	VS Code 1.139.1
注：VS Code 是编辑器，不是编译器；建议补充实际使用的编译器及版本，例如 g++ 11.4.0。

项目结构
text
MyTinySTL/
├── type_traits          # 类型萃取
├── utility              # 工具组件
├── allocator            # 空间配置器
├── alloc                # 内存分配
├── iterator             # 迭代器
├── algorithm            # 算法
├── uninitialized        # 未初始化内存算法
├── functional           # 函数对象
├── vector               # 向量容器
├── deque                # 双端队列容器
├── stack                # 栈配接器
├── queue                # 队列配接器
└── test/
    ├── vectortest
    ├── dequetest
    ├── stacktest
    ├── queuetest
    ├── heaptest
    └── rbtreetest

