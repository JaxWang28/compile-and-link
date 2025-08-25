# link and elf

## 目标文件

经过汇编之后产生的文件称为目标文件。目标文件的格式为 ELF 格式。
```
> file main.o
main.o: ELF 64-bit LSB relocatable, x86-64, version 1 (SYSV), not stripped
```

ELF 文件可以分为 4 类：
* 可重定位文件 Relocatable File
* 可执行文件 Executable File
* 共享目标文件 Shared Object File
* 核心转储文件 Core Dump File

目标文件为 ELF 文件中的可重定位文件。
*.c .i .s 本质上都是文本文件。*

```
─➤  readelf -h main.o
ELF Header:
  Magic:   7f 45 4c 46 02 01 01 00 00 00 00 00 00 00 00 00
  Class:                             ELF64
  Data:                              2's complement, little endian
  Version:                           1 (current)
  OS/ABI:                            UNIX - System V
  ABI Version:                       0
  Type:                              REL (Relocatable file)
  Machine:                           Advanced Micro Devices X86-64
  Version:                           0x1
  Entry point address:               0x0
  Start of program headers:          0 (bytes into file)
  Start of section headers:          840 (bytes into file)
  Flags:                             0x0
  Size of this header:               64 (bytes)
  Size of program headers:           0 (bytes)
  Number of program headers:         0
  Size of section headers:           64 (bytes)
  Number of section headers:         14
  Section header string table index: 13
```

目标文件包含机器指令代码、数据。除此之外，其还包含一些其他的信息。ELF 将这些信息分别放在不同的 section（节）为后续链接做准备。


```
readelf -SW main.o
objdump -h main.o
```

查看目标文件包含哪些 section 。

反汇编目标文件，并打印其中信息。
```
> objdump -s -d main.o
main.o:     file format elf64-x86-64

Contents of section .text:
 0000 554889e5 4883ec10 c745f400 00000048  UH..H....E.....H
 0010 8d050000 00004889 45f8be01 000000bf  ......H.E.......
 0020 01000000 e8000000 008945f4 b8000000  ..........E.....
 0030 00c9c3                               ...
Contents of section .data:
 0000 78563412 eeeeeeee                    xV4.....
Contents of section .rodata:
 0000 ffffffff 31323334 61626300           ....1234abc.
Contents of section .comment:
 0000 00474343 3a202847 4e552920 31352e32  .GCC: (GNU) 15.2
 0010 2e312032 30323530 38313300           .1 20250813.
Contents of section .note.gnu.property:
 0000 04000000 20000000 05000000 474e5500  .... .......GNU.
 0010 020001c0 04000000 01000000 00000000  ................
 0020 010001c0 04000000 01000000 00000000  ................
Contents of section .eh_frame:
 0000 14000000 00000000 017a5200 01781001  .........zR..x..
 0010 1b0c0708 90010000 1c000000 1c000000  ................
 0020 00000000 33000000 00410e10 8602430d  ....3....A....C.
 0030 066e0c07 08000000                    .n......

Disassembly of section .text:

0000000000000000 <main>:
   0:   55                      push   %rbp
   1:   48 89 e5                mov    %rsp,%rbp
   4:   48 83 ec 10             sub    $0x10,%rsp
   8:   c7 45 f4 00 00 00 00    movl   $0x0,-0xc(%rbp)
   f:   48 8d 05 00 00 00 00    lea    0x0(%rip),%rax        # 16 <main+0x16>
  16:   48 89 45 f8             mov    %rax,-0x8(%rbp)
  1a:   be 01 00 00 00          mov    $0x1,%esi
  1f:   bf 01 00 00 00          mov    $0x1,%edi
  24:   e8 00 00 00 00          call   29 <main+0x29>
  29:   89 45 f4                mov    %eax,-0xc(%rbp)
  2c:   b8 00 00 00 00          mov    $0x0,%eax
  31:   c9                      leave
  32:   c3   
```

ELF 根据数据类型的不同将数据放在不同的 section 中。
* .text：代码存放的节
* .data：初始化的全局变量和局部静态变量
* .rodata：只读数据，包含常量，和字符串字面量即程序中直接写出的字符串常量。其以 ascii 保存并以 `\0` 结尾
* .bss：未初始化的全局变量（值为 0）和局部静态变量

*其他 section 主要是用于存储信息等，不再赘述。*

**.bss 段的意义：** Block Started by Symbol，其在目标文件中不占用实际空间。在程序加载时内核才会为 .bss 段分配一块内存并清零。相对于 .data, .data 在目标文件中占用内存。
其本质意义是为了节省磁盘空间。


上述 ELF 中的字节序可以在 `readelf -h` 中看到为 `little endian` 小端序，在 .data 中可以看到：
`0x12345678` 的存储方式为 `0x78563412`，即低地址低位。

**为什么要把数据和指令分开？**
1. 程序加载分别加载到不同的虚拟区域，赋予不同的权限。
2. Cache 指令数据分离，提高缓存命中率。
3. 系统中运行着多个程序副本，可以共享代码段。(同一程序的多个进程节省内存空间)。



## 符号

符号是链接的接口，整个链接过程都是以符号为中心的。符号用于暂时表示程序中的绝对地址。
`main.o` 中并没有实现 `add()` ，所以此时还不能确定 `add()` 的位置。因此需要用符号表示，程序中使用的数据也是同样道理。

```
> nm main.o
                 U add
0000000000000000 R constant
0000000000000000 D global_init_var
0000000000000000 B global_uninit_var
0000000000000004 d local_init_static_var.1
0000000000000004 b local_uninit_static_var.0
0000000000000000 T main

> nm add.o
0000000000000000 T add
```

可以看到在 `main.o` 中 add 符号的值还不确定。


## 静态链接

静态链接将多个目标文件中的 section 重新合并，并计算出符号的值，替换到代码中。其核心工作是完成重定位。

```
objdump -h main.o

main.o:     file format elf64-x86-64

Sections:
Idx Name          Size      VMA               LMA               File off  Algn
  0 .text         00000033  0000000000000000  0000000000000000  00000040  2**0
                  CONTENTS, ALLOC, LOAD, RELOC, READONLY, CODE
  1 .data         00000008  0000000000000000  0000000000000000  00000074  2**2
                  CONTENTS, ALLOC, LOAD, DATA
  2 .bss          00000008  0000000000000000  0000000000000000  0000007c  2**2
                  ALLOC
  3 .rodata       0000000c  0000000000000000  0000000000000000  0000007c  2**2
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
  4 .comment      0000001c  0000000000000000  0000000000000000  00000088  2**0
                  CONTENTS, READONLY
  5 .note.GNU-stack 00000000  0000000000000000  0000000000000000  000000a4  2**0
                  CONTENTS, READONLY
  6 .note.gnu.property 00000030  0000000000000000  0000000000000000  000000a8  2**3
                  CONTENTS, ALLOC, LOAD, READONLY, DATA
  7 .eh_frame     00000038  0000000000000000  0000000000000000  000000d8  2**3
                  CONTENTS, ALLOC, LOAD, RELOC, READONLY, DATA
```


在目标文件中，每个 section 的起始地址都是 0.这是因为程序还没由进行重定位。 `objdump -r main.o` 可以查看重定位表，其用来描述如何修改相应的 section 里面的内容。


重定位之后可以看到每个 section 的 VMA 地址已经确定。
```
> objdump -h main.out                                                                                                                                                                                                                                                                                                                                                                                                                                                        main.out:     file format elf64-x86-64

Sections:
Idx Name          Size      VMA               LMA               File off  Algn
  9 .init         0000001b  0000000000001000  0000000000001000  00001000  2**2
                  CONTENTS, ALLOC, LOAD, READONLY, CODE
 10 .text         00000140  0000000000001020  0000000000001020  00001020  2**4
 21 .data         00000018  0000000000004000  0000000000004000  00003000  2**3
                  CONTENTS, ALLOC, LOAD, DATA
 22 .bss          00000010  0000000000004018  0000000000004018  00003018  2**2
```

使用 `nm` 查看符号的值也已经确定。

```
> nm main.out
000000000000114c T add
0000000000004018 B __bss_start
0000000000002004 R constant
                 w __cxa_finalize@GLIBC_2.2.5
0000000000004000 D __data_start
0000000000004000 W data_start
0000000000004008 D __dso_handle
0000000000003e20 d _DYNAMIC
0000000000004018 D _edata
0000000000004028 B _end
0000000000001160 T _fini
0000000000004010 D global_init_var
0000000000003fe8 d _GLOBAL_OFFSET_TABLE_
000000000000401c B global_uninit_var
                 w __gmon_start__
0000000000002010 r __GNU_EH_FRAME_HDR
0000000000001000 T _init
0000000000002000 R _IO_stdin_used
                 w _ITM_deregisterTMCloneTable
                 w _ITM_registerTMCloneTable
                 U __libc_start_main@GLIBC_2.34
0000000000004014 d local_init_static_var.1
0000000000004020 b local_uninit_static_var.0
0000000000001119 T main
0000000000001020 T _start
0000000000004018 D __TMC_END__
```

