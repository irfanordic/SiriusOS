[org 0x7c00]  ;

cli

xor ax, ax
mov ds, ax
mov es, ax
mov ss, ax
mov sp, 0x7C00
mov [boot_drive], dl


mov ah, 0x02
mov al, KERNEL_SECTORS
mov ch, 0
mov cl, 2
mov dh, 0
mov dl, [boot_drive]
mov bx, 0x7E00
int 0x13            ; Read sector 2 into ES:BX
jc disk_error       ; BIOS sets carry on failure

lgdt [gdt_descriptor]

mov eax, cr0
or  eax, 0x1
mov cr0, eax

jmp 0x08:gdt_init

disk_error:
    mov ax, 0x0E45  ; BIOS teletype: 'E'
    mov bx, 0x0007
    int 0x10
    cli
.stop:
    hlt
    jmp .stop

gdt_start:
    dq 0x0

gdt_code:
    dw 0xffff
    dw 0x0
    db 0x0
    db 10011010b
    db 11001111b
    db 0x0

gdt_data:
    dw 0xffff
    dw 0x0
    db 0x0
    db 10010010b    ; Flags: Present, Privilege (Ring 0), Data, Read/Write
    db 11001111b
    db 0x0


gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

[bits 32]    

gdt_init:
    mov ax, 0x10
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    mov ebp, 0x90000
    mov esp, ebp

    

mov ebx , hello_msg  ;
mov edx, 0xB8000   ;
mov ah, 0x0A;
call print_string ;


mov ebx , second_msg;
mov edx, 0xB80A0  ;
mov ah, 0x0E;
call print_string;


mov ebx , welcome_msg;
mov edx , 0xB8280;
mov ah , 0x0C;
call print_string

mov ebx, 0x7E00    
jmp ebx




halt:

    cli         ;
    hlt         ;


hello_msg:
    db 'HELLO WENDY, this is siriusOS!', 0 ;

second_msg:
    db 'kernal is loading', 0;    

welcome_msg:
    db '......welcome to siriusOS......', 0;    

boot_drive:
    db 0;    
    
print_string:
    
    .loop:
        mov al, [ebx]
        cmp al, 0   ;
        je .done     ;

        mov [edx], ax

        add ebx, 1
        add edx, 2  

        jmp .loop ;
.done:        
    ret;
     
    


times 510-($-$$) db 0
dw 0xaa55    


