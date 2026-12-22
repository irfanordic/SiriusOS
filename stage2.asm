[org 0x7e00]
[bits 32]

stage2_start:
  mov al, 'S'
  mov ah, 0x0a
  mov edx, 0xb8140
  mov [edx], ax
  ret
 
times 512-($-$$) db 0
