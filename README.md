# Devoir-2-12 · 队列模拟（客户到达与时长）

> 用 C 的链式队列模拟「客户陆续到达、每人都有一段办理时长」的场景，并把到点时间格式化打印。

## 简介

法国计算机课程第二次作业（`Devoir 2`）的习题：把排队服务抽象成**链式队列**，
随机生成每个客户的「到达时刻」和「办理时长」，然后按到达顺序输出日志。
代码沿用教材风格的命名（`TypeClient` / `TypeCell` / `Queue`）。

## 模拟规则

| 项目 | 规则 |
| --- | --- |
| 初始客户 | `openForDay()` 造出 1 号客户，到达时间 `currentTime = 0` |
| 到达间隔 | `my_rand(0, INTERVAL_MAX)`，`INTERVAL_MAX = 180` 秒 |
| 办理时长 | `my_rand(0, DURATION_MAX)`，`DURATION_MAX = 600` 秒 |
| 客户数量 | 由标准输入的整数 `n` 决定，额外生成 `n` 个客户 |
| 时间基准 | 第 0 秒对应 8:00:00，超过 24 点后打印 `Day 2, ` |
| 随机种子 | 未调用 `srand`，默认种子为 1，**同一份程序每次输出完全相同**，便于比对 |

## 如何编译运行

```bash
gcc main.c -o main
./main
# 输入客户数量后回车，例如 3
```

```bat
:: Windows (MinGW)
gcc main.c -o main.exe
main.exe
```

输入 `3` 的输出示例：

```text
num:1		dateArrive:8:0:0		duration:3m 58s
num:2		dateArrive:8:0:30		duration:7m 0s
num:3		dateArrive:8:0:53		duration:8m 30s
```

## 项目结构

```text
Devoir-2-12Alex/
└── main.c   # 队列结构 + 随机生成 + 时间格式化 + main()
```

## 已知问题（保留原样，属于作业实现）

- `dateFormat()` / `timeFormat()` 里写的是 `min %= 10`，分钟只保留个位
  （`53` 分会显示成 `3`），正确应为 `min %= 60`
- `q = malloc(sizeof(q))` 分配的是指针大小而不是 `sizeof(Queue)`，空间偏小，属于潜在越界
- `while (p != q->rear)` 导致**队列尾部那个客户不会被打印**（少打印一位），改为 `while (p != NULL)` 才对
- 队列节点与 `q` 都没有释放，程序结束前应逐个 `free`
- `scanf("%d", &n)` 未校验返回值，输入非数字时 `n` 是未定义值

## 相关链接

- GitHub 仓库：<https://github.com/MeltYouDown/Devoir-2-12>

## 许可证

本项目使用 [MIT 许可证](./LICENSE)。
