.arm
.cpu arm946e-s
.section .init,"ax"
.globl _start
_start:
  mov r0,#0x04000000
  str r0,[r0,#0x208]            @ IME=0 (bit0 cua 0x04000000 la 0)
  msr cpsr_c,#0xDF              @ system mode, tat ngat
  ldr r1,=0x00002078            @ tat cache, MPU, TCM
  mcr p15,0,r1,c1,c0,0
  mov r0,#0
  mcr p15,0,r0,c7,c5,0          @ xoa icache
  mcr p15,0,r0,c7,c6,0          @ xoa dcache
  mcr p15,0,r0,c7,c10,4
  ldr r1,=0x0000003F            @ vung 0: toan bo 4GB, khong cache
  mcr p15,0,r1,c6,c0,0
  ldr r1,=0x0200002B            @ vung 1: RAM chinh 4MB
  mcr p15,0,r1,c6,c1,0
  ldr r1,=0x023FC01B            @ vung 2: 16KB trao doi voi ARM7, khong cache
  mcr p15,0,r1,c6,c2,0
  mcr p15,0,r0,c6,c3,0
  mcr p15,0,r0,c6,c4,0
  mcr p15,0,r0,c6,c5,0
  mcr p15,0,r0,c6,c6,0
  mcr p15,0,r0,c6,c7,0
  mov r1,#2
  mcr p15,0,r1,c2,c0,0          @ dcache vung 1
  mcr p15,0,r1,c2,c0,1          @ icache vung 1
  mcr p15,0,r1,c3,c0,0          @ write buffer
  ldr r1,=0x33333333
  mcr p15,0,r1,c5,c0,2
  mcr p15,0,r1,c5,c0,3
  ldr r1,=0x0000307D            @ bat MPU + icache + dcache
  mcr p15,0,r1,c1,c0,0
  ldr sp,=0x023F0000
  ldr r1,=__bss_start
  ldr r2,=__bss_end
1: cmp r1,r2
  strlo r0,[r1],#4
  blo 1b
  bl main
2: b 2b
.globl copy32                   @ r0 dich, r1 nguon, r2 so byte (boi cua 32)
copy32:
  push {r4-r10}
3: ldmia r1!,{r3-r10}
  stmia r0!,{r3-r10}
  subs r2,r2,#32
  bgt 3b
  pop {r4-r10}
  bx lr
.pool
.section .rodata
.balign 4
.globl gfx_bin
gfx_bin: .incbin "build/gfx.bin"
