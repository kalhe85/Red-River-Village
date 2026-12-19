.section .rodata
.globl gfx_bin
.balign 4
gfx_bin: .incbin "build/gfx.bin"
.section .note.GNU-stack,"",@progbits
