.section .rodata
.globl gfx_bin
.balign 4
gfx_bin: .incbin "build/tan/gfx.bin"
.section .note.GNU-stack,"",@progbits
