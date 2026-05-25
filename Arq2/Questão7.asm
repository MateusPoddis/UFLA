#		...
#		Faça um programa que calcule o determinante de uma matriz, 
#		cujos seus elementos são números de ponto flutuante. 
#		O programa deve ter opção para selecionar o tamanho da matriz, 2x2 ou 3x3.
#		...
							

.data
matriz: .space 36            # suficiente para até 3x3 (9 * 4)
prompt_dim: .asciiz "Digite o tamanho da matriz (2 ou 3): "
prompt_num: .asciiz "Digite um número (float): "
espaco: .asciiz " "
quebra: .asciiz "\n"

.text
.globl main
main:
	# Lê a dimensão da matriz (2 ou 3)
	li $v0, 4
	la $a0, prompt_dim
    	syscall

    	li $v0, 5
    	syscall
    	move $s0, $v0           # $s0 = n (dimensão)

    	la $t0, matriz          # base da matriz

    	li $t1, 0               # i = 0
leitura_linha:
    	li $t2, 0               # j = 0

leitura_coluna:
    	# Mostrar prompt
    	li $v0, 4
    	la $a0, prompt_num
    	syscall

    	# Ler float
    	li $v0, 6
    	syscall
    	mov.s $f4, $f0

    	# offset = (i * n + j) * 4
    	mul $t3, $t1, $s0
    	add $t3, $t3, $t2
    	mul $t3, $t3, 4
    	add $t4, $t0, $t3

    	s.s $f4, 0($t4)

    	addi $t2, $t2, 1
	blt $t2, $s0, leitura_coluna

    	addi $t1, $t1, 1
   	blt $t1, $s0, leitura_linha

 
	 # Calcular determinante
	li $t1, 2
	beq $s0, $t1, det_2x2
	li $t1, 3
	beq $s0, $t1, det_3x3
	j fim

# ------- Determinante 2x2 -------
det_2x2:
# | a b |
# | c d |
# posicoes: a=0, b=1, c=2, d=3

	la $t0, matriz

	l.s $f1, 0($t0)        # a
	l.s $f2, 4($t0)        # b
	l.s $f3, 8($t0)        # c
	l.s $f4, 12($t0)       # d

	mul.s $f5, $f1, $f4    # a * d
	mul.s $f6, $f2, $f3    # b * c
	sub.s $f12, $f5, $f6   # det = ad - bc

	li $v0, 2
	syscall
j fim

# ------- Determinante 3x3 -------
det_3x3:
# a=0  b=1  c=2
# d=3  e=4  f=5
# g=6  h=7  i=8

	la $t0, matriz		# carrega no $t0 o endereço inicial da matriz

# Carregar valores
	l.s $f1, 0($t0)      # a
	l.s $f2, 4($t0)      # b
	l.s $f3, 8($t0)      # c
	l.s $f4, 12($t0)     # d
	l.s $f5, 16($t0)     # e
	l.s $f6, 20($t0)     # f
	l.s $f7, 24($t0)     # g
	l.s $f8, 28($t0)     # h
	l.s $f9, 32($t0)     # i

# Calcular cofatores
# a(ei - fh)
	mul.s $f10, $f5, $f9     # e*i
	mul.s $f11, $f6, $f8     # f*h
	sub.s $f12, $f10, $f11   # ei - fh
	mul.s $f13, $f1, $f12    # a*(ei - fh)

# -b(di - fg)
	mul.s $f10, $f4, $f9     # d*i
	mul.s $f11, $f6, $f7     # f*g
	sub.s $f12, $f10, $f11   # di - fg
	mul.s $f12, $f2, $f12    # b*(di - fg)
	sub.s $f13, $f13, $f12   # resultado -= b*(di - fg)

# +c(dh - eg)
	mul.s $f10, $f4, $f8     # d*h
	mul.s $f11, $f5, $f7     # e*g
	sub.s $f12, $f10, $f11   # dh - eg
	mul.s $f12, $f3, $f12    # c*(dh - eg)
	add.s $f12, $f13, $f12   # resultado final

# Mostrar determinante
	li $v0, 2
	syscall
	j fim

fim:
	li $v0, 10
	syscall