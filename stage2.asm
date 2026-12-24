
[bits 32]

section .text

global stage2_start

extern kernel_main





stage2_start:
  cld
  call kernel_main

.halt:  
  cli 
  hlt
  jmp .halt

 
