#		...
#		//temos as variaveis a, b, c, d, e declaradas no programa
#		a = 10;
#		b = 20;
#		c = a+b;
#		d = 2;
#		e = c * d;
#		...
#
.data
prompt: .asciiz		"Escreva o valor de a: " 		# determina o testo do prompt;
.text
	la $a0, prompt		# faz o prompt aparecer no terminal;
	li $v0, 4
	syscall
	
	li $v0, 5        	# Código da syscall para ler inteiro, a = x;
	syscall          	# Lê valor do terminal
	move $t0, $v0 
			
	li $t1, 20		# b = 20;
	add $t2, $t0, $t1	# c = a + b;
	
	li $t3, 2		# d = 2;
	mul $t4, $t2, $t3	# e = c * d; 
	
	move $a0, $t4		# coloca o valor de e (resultado final) em $a0
	li $v0, 1		# código para imprimir inteiro
	syscall
	
	li $v0, 10		# syscall: encerrar programa
	syscall
