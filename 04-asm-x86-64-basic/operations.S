.intel_syntax noprefix
.text

.globl asm_add
.def asm_add; .scl 2; .type 32; .endef
asm_add:
    mov eax, ecx
    add eax, edx
    ret

.globl asm_subtract
.def asm_subtract; .scl 2; .type 32; .endef
asm_subtract:
    mov eax, ecx
    sub eax, edx
    ret

.globl asm_multiply
.def asm_multiply; .scl 2; .type 32; .endef
asm_multiply:
    mov eax, ecx
    imul eax, edx
    ret

.globl asm_divide
.def asm_divide; .scl 2; .type 32; .endef
asm_divide:
    mov r8d, edx
    mov eax, ecx
    cdq
    idiv r8d
    ret

.globl asm_remainder
.def asm_remainder; .scl 2; .type 32; .endef
asm_remainder:
    mov r8d, edx
    mov eax, ecx
    cdq
    idiv r8d
    mov eax, edx
    ret

.globl asm_array_sum
.def asm_array_sum; .scl 2; .type 32; .endef
asm_array_sum:
    xor eax, eax
    test rcx, rcx
    jz .Lsum_done
    test edx, edx
    jle .Lsum_done
    xor r8d, r8d
.Lsum_loop:
    add eax, dword ptr [rcx + r8*4]
    inc r8d
    cmp r8d, edx
    jl .Lsum_loop
.Lsum_done:
    ret

.globl asm_array_max
.def asm_array_max; .scl 2; .type 32; .endef
asm_array_max:
    xor eax, eax
    test rcx, rcx
    jz .Lmax_done
    test edx, edx
    jle .Lmax_done
    mov eax, dword ptr [rcx]
    mov r8d, 1
.Lmax_loop:
    cmp r8d, edx
    jge .Lmax_done
    mov r9d, dword ptr [rcx + r8*4]
    cmp r9d, eax
    cmovg eax, r9d
    inc r8d
    jmp .Lmax_loop
.Lmax_done:
    ret
