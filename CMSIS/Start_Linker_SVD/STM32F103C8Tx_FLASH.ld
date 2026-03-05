/* 
 * STM32F103C8Tx Flash Linker Script
 * 64K Flash, 20K RAM
 */

MEMORY
{
    RAM    (xrw)    : ORIGIN = 0x20000000, LENGTH = 20K
    FLASH  (rx)     : ORIGIN = 0x8000000, LENGTH = 64K
}

/* 栈顶定义 */
_estack = ORIGIN(RAM) + LENGTH(RAM);

/* 输出格式 */
OUTPUT_FORMAT("elf32-littlearm", "elf32-bigarm", "elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(Reset_Handler)

SECTIONS
{
    /* 中断向量表 */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } >FLASH

    /* 代码段 */
    .text :
    {
        . = ALIGN(4);
        *(.text)
        *(.text*)
        *(.glue_7)
        *(.glue_7t)
        *(.eh_frame)

        KEEP (*(.init))
        KEEP (*(.fini))

        . = ALIGN(4);
        _etext = .;
    } >FLASH

    /* 只读数据 */
    .rodata :
    {
        . = ALIGN(4);
        *(.rodata)
        *(.rodata*)
        . = ALIGN(4);
    } >FLASH

    /* ARM 特定段 */
    .ARM.extab : { 
        *(.ARM.extab* .gnu.linkonce.armextab.*) 
    } >FLASH
    
    .ARM : {
        __exidx_start = .;
        *(.ARM.exidx*)
        __exidx_end = .;
    } >FLASH

    /* 预初始化数组 */
    .preinit_array :
    {
        PROVIDE_HIDDEN (__preinit_array_start = .);
        KEEP (*(.preinit_array*))
        PROVIDE_HIDDEN (__preinit_array_end = .);
    } >FLASH

    /* 初始化数组 */
    .init_array :
    {
        PROVIDE_HIDDEN (__init_array_start = .);
        KEEP (*(SORT(.init_array.*)))
        KEEP (*(.init_array*))
        PROVIDE_HIDDEN (__init_array_end = .);
    } >FLASH

    /* 结束数组 */
    .fini_array :
    {
        PROVIDE_HIDDEN (__fini_array_start = .);
        KEEP (*(SORT(.fini_array.*)))
        KEEP (*(.fini_array*))
        PROVIDE_HIDDEN (__fini_array_end = .);
    } >FLASH

    /* 用于数据初始化的符号 */
    _sidata = LOADADDR(.data);

    /* 数据段 */
    .data : 
    {
        . = ALIGN(4);
        _sdata = .;        /* 数据段在RAM中的开始 */
        *(.data)
        *(.data*)
        
        . = ALIGN(4);
        _edata = .;        /* 数据段在RAM中的结束 */
    } >RAM AT >FLASH

    /* BSS 段 */
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;         /* BSS段在RAM中的开始 */
        __bss_start__ = _sbss;
        *(.bss)
        *(.bss*)
        *(COMMON)
        
        . = ALIGN(4);
        _ebss = .;         /* BSS段在RAM中的结束 */
        __bss_end__ = _ebss;
    } >RAM

    /* 用户堆栈 */
    ._user_heap_stack :
    {
        . = ALIGN(8);
        PROVIDE ( end = . );
        PROVIDE ( _end = . );
        . = . + _Min_Heap_Size;
        . = . + _Min_Stack_Size;
        . = ALIGN(8);
    } >RAM

    /* 移除调试信息 */
    /DISCARD/ :
    {
        libc.a ( * )
        libm.a ( * )
        libgcc.a ( * )
    }

    /* 定义堆和栈大小 */
    _Min_Heap_Size = 0x200;
    _Min_Stack_Size = 0x400;
}