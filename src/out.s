.globl main
main:
 pushq %rbp
 movq %rsp, %rbp
 subq $64, %rsp
 movq $2, %rax
 addq $3, %rax
 movq %rax, -8(%rbp)
 movq -8(%rbp), %rax
 addq $4, %rax
 movq %rax, -16(%rbp)
 movq -16(%rbp), %rax
 movq %rax, -24(%rbp)
 movq -24(%rbp), %rax
 movq %rbp, %rsp
 popq %rbp
 ret
