# 🚀 MiniCoroutine

MiniCoroutine 是一个基于 **x86_64 汇编** 手写上下文切换实现的轻量级 C++ 协程库。

本项目完全抛弃 `ucontext.h` / `setjmp` / `longjmp`，通过直接操作 CPU 寄存器与栈帧，实现了非对称协程（Asymmetric Coroutine）的核心机制。

它的目标不是替代 C++20 协程，而是帮助你真正理解：

- 协程的底层原理
- 用户态线程切换机制
- System V ABI 调用约定
- 栈与寄存器的关系

---

## ✨ 特性

- 🔧 纯手工上下文切换（内联汇编）
- 🧠 非对称协程模型（run / yield）
- 📦 独立栈设计（默认 1MB）
- 🧩 使用 `std::function` 封装执行体
- 🧭 严格遵守 x86_64 System V ABI
- 🚫 无第三方依赖

---

## 🏗 协程模型

MiniCoroutine 使用 **非对称协程模型**：

- `run()` —— 恢复协程
- `yield()` —— 主动让出执行权

主协程和子协程之间形成明确的切换关系：

```
main → run() → coroutine → yield() → main
```

---

## 🛠 技术实现细节

### 1️⃣ 寄存器保存策略

在 `swapcontext` 中，仅保存 **Callee-saved registers**：

| 寄存器 | 说明 |
|--------|------|
| rbx    | 通用持久寄存器 |
| rbp    | 栈帧基址 |
| r12-r15| 被调用者保存寄存器 |
| rsp    | 栈指针 |
| rip    | 下一条指令地址 |

为什么只保存这些？

根据 System V ABI 规范：

- Caller-saved registers 由调用方负责保存
- Callee-saved registers 由被调用方负责保存

因此保存被调用者寄存器即可完成上下文恢复。

`rip` 通过以下方式获取：

```asm
leaq 1f(%rip), %rax
```

---

### 2️⃣ 栈对齐（Stack Alignment）

根据 System V ABI：

> 在执行 call 指令前，%rsp 必须保持 16 字节对齐。

在 `makecontext` 中：

```cpp
uint64_t sp = (uint64_t)ctx->stack_ptr + ctx->stack_size;
sp &= ~0xFULL;  // 16-byte alignment
```

确保函数调用安全稳定。

---

### 3️⃣ 跳板函数（Trampoline）

`scontext_trampoline` 作为协程入口：

- 调用用户提供的函数
- 函数执行结束后自动切回主协程
- 防止执行流越界

---

## 🚀 快速开始

### 环境要求

- Linux / macOS（x86_64）
- GCC 或 Clang
- C++11 及以上

---

### 示例代码

```cpp
#include "Coroutine.h"
#include <iostream>

int main() {
    Coroutine coro1([&coro1]() {
        std::cout << "Step 1: Inside Coroutine" << std::endl;
        coro1.yield();
        std::cout << "Step 3: Back in Coroutine" << std::endl;
    });

    std::cout << "Step 0: Main Start" << std::endl;

    coro1.run();
    std::cout << "Step 2: Back in Main" << std::endl;

    coro1.run();
    std::cout << "Step 4: Main End" << std::endl;

    return 0;
}
```

### 输出结果

```
Step 0: Main Start
Step 1: Inside Coroutine
Step 2: Back in Main
Step 3: Back in Coroutine
Step 4: Main End
```

---

## 📂 项目结构

```
MiniCoroutine/
├── scontext.h / scontext.cpp   # 底层上下文切换实现
├── Coroutine.h / Coroutine.cpp # 协程封装
├── scoro_state.h               # 协程状态定义
└── main.cpp                    # 示例程序
```

---

## ⚠️ 注意事项

### 平台限制

- 仅支持 x86_64 架构
- 不支持 ARM（M1 / M2 Mac）
- 不支持 32 位系统

由于包含硬编码汇编，无法跨架构运行。

---

### 内存管理

当前实现中：

- 每个协程栈通过 `malloc` 或 `new` 分配
- 协程结束后未自动释放

建议在析构函数中释放：

```cpp
~Coroutine() {
    free(ctx_.stack_ptr);
}
```

---

## 🎯 设计目标

MiniCoroutine 更像是一个“教学型协程内核”，适用于：

- 学习协程实现原理
- 理解 ABI 与调用约定
- 研究用户态线程机制
- 构建自己的协程调度器

---

## 📜 License

MIT License