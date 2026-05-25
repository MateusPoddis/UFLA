#		...
#		Dado um inteiro positivo n, calcular e imprimir o valor da seguinte soma:
#		for(int x = 1; i < n; i++){
#			soma+= x/ ( n - x + 1);
#			x++;
#		}
#		...
?


.data
prompt: .asciiz "Escreva o valor de n: "

.text
.globl main
main:
    # Exibir prompt
    li $v0, 4
    la $a0, prompt
    syscall

    # Ler valor de n
    li $v0, 5
    syscall
    move $t0, $v0      # $t0 = n original (valor fixo)
    move $t1, $zero    # $t1 = x = 0

    mtc1 $zero	, $f12   # $f12 = soma acumulada = 0.0
    cvt.s.w $f12, $f12

loop:
    addi $t1, $t1, 1           # x = x + 1
    bgt  $t1, $t0, fimLoop     # se x > n, fim

    # Numerador: x
    mtc1 $t1, $f2
    cvt.s.w $f2, $f2

    # Denominador: n - x + 1
    sub $t2, $t0, $t1          # t2 = n - x
    addi $t2, $t2, 1           # t2 = n - x + 1

    mtc1 $t2, $f4
    cvt.s.w $f4, $f4

    # f6 = x / (n - x + 1)
    div.s $f6, $f2, $f4

    # soma += f6
    add.s $f12, $f12, $f6

    j loop

fimLoop:
    # Imprimir resultado
    li $v0, 2
    syscall

    li $v0, 10     # encerrar programa
    syscall

	