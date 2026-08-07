section .text
bits 64
default rel

global dotProductASM

dotProductASM:

    xorps xmm0, xmm0
    xor r10d, r10d

.loop:

    cmp r10d, r8d
    jge .done

    movss xmm1, [rcx + r10*4]
    movss xmm2, [rdx + r10*4]

    mulss xmm1, xmm2
    addss xmm0, xmm1

    inc r10d
    jmp .loop

.done:

    movss [r9], xmm0

    ret