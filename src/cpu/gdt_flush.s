; gdt_flush.s
bits 32
global load_gdt
global v_gdt_access

load_gdt:
    mov eax, [esp+4]
    lgdt [eax]

    mov ax, 0x10
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    jmp 0x08:.reload_cs

.reload_cs:
    ret

v_gdt_access:
    mov ax, cs
    cmp ax, 0x08
    jne .err
    mov ax,ds
    cmp ax, 0x10
    jne .err
    mov ax, ss
    cmp ax, 0x10
    jne .err

    mov eax, [esp+4]
    sgdt [eax]
    ret
.err:
    xor eax, eax
    ret