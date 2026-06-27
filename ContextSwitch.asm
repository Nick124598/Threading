_TEXT SEGMENT

switch_context PROC
    mov  [rcx + 0],  rbx
    mov  [rcx + 8],  rbp
    mov  [rcx + 16], rdi
    mov  [rcx + 24], rsi
    mov  [rcx + 32], r12
    mov  [rcx + 40], r13
    mov  [rcx + 48], r14
    mov  [rcx + 56], r15
    mov  [rcx + 64], rsp

    lea  rax, resume
    mov  [rcx + 72], rax

    mov  rbx, [rdx + 0]
    mov  rbp, [rdx + 8]
    mov  rdi, [rdx + 16]
    mov  rsi, [rdx + 24]
    mov  r12, [rdx + 32]
    mov  r13, [rdx + 40]
    mov  r14, [rdx + 48]
    mov  r15, [rdx + 56]
    mov  rsp, [rdx + 64]
    mov  rcx, [rdx + 80]

    jmp  qword ptr [rdx + 72]

resume LABEL NEAR
    ret

switch_context ENDP

_TEXT ENDS
END