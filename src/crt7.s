.arm
.cpu arm7tdmi
.section .init,"ax"
.globl _start
_start:
  mov r0,#0x04000000
  str r0,[r0,#0x208]
  msr cpsr_c,#0xDF
  ldr sp,=0x0380F000
  mov r0,#0
  ldr r1,=__bss_start
  ldr r2,=__bss_end
1: cmp r1,r2
  strlo r0,[r1],#4
  blo 1b
  bl main
2: b 2b
.pool
