ENTRY(_start)
SECTIONS{ . = 0x037F8000;
 .text : { *(.init) *(.text*) *(.rodata*) . = ALIGN(4); *(.data*) . = ALIGN(4); }
 __bss_start = .; .bss (NOLOAD) : { *(.bss*) *(COMMON) . = ALIGN(32); } __bss_end = .;
 /DISCARD/ : { *(.ARM.*) *(.comment) *(.note*) } }
