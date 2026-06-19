# ROT-8

以无ALU为前提设计的1-Bit Brainfuck变体\
以及用于测试该指令集的,以C实现的简单虚拟机

## 概述

ROT-8 ([rəʊˈteɪt]) 提供了一套简洁的指令集,使利用无ALU的各种奇葩元件(如类似差分机的机械计算机,红石电路,甚至是水槽水闸与水车)进行计算变得可行且通用\
对,就是蒸汽朋克里最常见的那类东西,不过这个真的可以运行

## 指令集

| ROT-8指令 | 对应BF字符 | 行为 |
| ----- | --- | ------ |
| `STP` | `>` | 数据指针右移 1 Cell |
| `BTP` | `<` | 数据指针左移 1 Cell |
| `ROR` | `+` | 当前 Cell 循环右移 1 bit |
| `FLB` | `-` | 翻转当前 Cell 的 LSB (最低位) |
| `BIZ` | `[` | 如果当前 Cell 的 LSB 为 0，跳到匹配的 `]` 之后 |
| `RNZ` | `]` | 如果当前 Cell 的 LSB 不为 0，跳回匹配的 `[` 之后 |
| `OUT` | `.` | 输出当前 Cell |
| `INP` | `,` | 从输入读取到当前 Cell |

> 方便起见,INP与OUT的实现不做定义,只要INP能改变整个Cell而OUT能读取整个Cell即可.\
> 例如本项目以输入/输出十进制整数作为INP/OUT.

## 使用

```sh
  rot8_test tape
```

## 构建与测试

### 构建

```sh
mkdir build
cd build
cmake ..
make -j$(nproc)
```

### 运行(测试)

```sh

  ./build/rot8_test tapes/and.rot8
  ./build/rot8_test tapes/or.rot8
  ./build/rot8_test tapes/full_adder.rot8

```
