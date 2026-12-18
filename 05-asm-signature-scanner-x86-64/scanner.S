.intel_syntax noprefix
.text

.globl asm_find_signature
.def asm_find_signature; .scl 2; .type 32; .endef
asm_find_signature:
    push rsi
    mov r10, rcx                  # data pointer
    mov r11, r8                   # signature pointer
    mov rsi, r9                   # signature length (preserved register saved above)
    mov r9, rdx                   # data length

    test r10, r10
    jz .Lnot_found
    test r11, r11
    jz .Lnot_found
    test rsi, rsi
    jle .Lnot_found
    cmp r9, rsi
    jb .Lnot_found

    sub r9, rsi                   # final legal start offset
    xor eax, eax                  # candidate offset i
.Louter:
    cmp rax, r9
    ja .Lnot_found
    lea rdx, [r10 + rax]          # address of data[i]
    xor ecx, ecx                  # signature index j
.Linner:
    mov r8b, byte ptr [rdx + rcx]
    cmp r8b, byte ptr [r11 + rcx]
    jne .Lnext
    inc rcx
    cmp rcx, rsi
    jb .Linner
    pop rsi
    ret                           # RAX contains the first match offset
.Lnext:
    inc rax
    jmp .Louter
.Lnot_found:
    mov rax, -1
    pop rsi
    ret