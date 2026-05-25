-- Mateus Correa Poddis - 202320565
-- Arthur Catarino de Oliveira - 202320555
-- Grupo 01

-- -------------------------------------------------------------------------------------------------------------------------

-- conta quantos numeros tem na lista
nmrElementos :: [t] -> Int
nmrElementos (_:r) = 1 + nmrElementos r
nmrElementos [] = 0

-- retorna o maior elemento da lista 
maior :: Ord t => [t] -> t
maior [a] = a
maior (c:r)
  | c > (maior r) = c
  | otherwise     = maior r


-- -------------------------------------------------------------------------------------------------------------------------]
{- 1. insere_no_fim: recebe um elemento e uma lista e insere o elemento no final da lista.
ex.: insere_no_fim 3 [1,2] [1,2,3] -}

insere_no_fim :: t -> [t] -> [t]
insere_no_fim a [] = [a]
insere_no_fim a (c:r) = c : insere_no_fim a r

-- -------------------------------------------------------------------------------------------------------------------------
{- 4. concatena: recebe duas listas quaisquer e retorna uma terceira lista com os elementos da
primeira no início e os elementos da segunda no fim.
ex.: concatena [] [] [] ⇒
concatena [1,2] [3,4] [1,2,3,4] -}

concatena :: [t] -> [t] -> [t]
concatena [] r = r 
concatena (c:cs) r = c : concatena cs r

-- -------------------------------------------------------------------------------------------------------------------------
{- 7. remover_repetidos: recebe uma lista e retorna outra lista sem repetição de elementos.
  ex.: remover_repetidos [7,4,3,5,7,4,4,6,4,1,2] [7,4,3,5,6,1,2] -} 

-- remover elemento 
remove :: Eq a => a -> [a] -> [a]
remove elemento (c:r) 
  | elemento == c = remove elemento r 
  | otherwise = c:remove elemento r 

remove _ [] = []  

-- Conta quantos elementos iguais
conta_elementos_iguais :: Eq a => a -> [a] -> Int
conta_elementos_iguais elemento (c:r)
  | elemento == c = 1 + conta_elementos_iguais elemento r 
  | otherwise = 0 + conta_elementos_iguais elemento r

conta_elementos_iguais _ [] = 0

-- Remove repetidos 
remove_repetidos :: Eq a => [a] -> [a]
remove_repetidos (c:r) 
  |conta_elementos_iguais c r > 0 = c : remove_repetidos (remove c r)
  |otherwise = c: remove_repetidos r  

remove_repetidos [] = []

-- -------------------------------------------------------------------------------------------------------------------------
{- 10. variacoes: recebe uma lista de números e retorna outra, com as variações de cada valor para
o próximo.
ex.: variacoes [1,3,3,7,3,0] [2,0,4,-4,-3]  -}

variacoes :: [Int] -> [Int]
variacoes []  = []
variacoes [_] = []
variacoes (c1:c2:r) = (c2 - c1) : variacoes (c2:r)

-- -------------------------------------------------------------------------------------------------------------------------
{- 13. sequencia: recebe dois números naturais n e m, e retorna uma lista com n elementos, onde o
primeiro é m, o segundo é m+1, etc…
ex.: sequencia 0 2 [] ⇒
    sequencia 3 4 [4,5,6] -}

sequencia :: Int -> Int ->[Int]

sequencia a b
  | a > 0 = b: sequencia(a-1)(b+1)
  | otherwise = []

-- -------------------------------------------------------------------------------------------------------------------------
{- 16. uniao: recebe duas listas que não contenham elementos repetidos e retorna uma nova com
todos os elementos das duas listas originais (sem repetição).
ex.: uniao [3,6,5,7] [2,9,7,5,1] [3,6,5,7,2,9,1]  -}

uniao :: Eq t => [t] -> [t] -> [t]
uniao [] l2 = l2
uniao (c:r) l2 = c: uniao r (filtro l2 (\ x -> x /= c) ) 

-- recebe uma lista e retorna a soma dos elementos da lista
soma :: Num t => [t] -> t
soma (c:r) = c + soma r
soma [] = 0

-- filtra uma lista de acordo com a função indicada
filtro :: [t] -> (t -> Bool) -> [t]
filtro (c:r) p
    | p c       = c: filtro r p
    | otherwise = filtro r p
filtro []_ = []   

-- -------------------------------------------------------------------------------------------------------------------------
{-  19. insere_ordenado: recebe um item e uma lista em ordem crescente, retorna a lista em ordem
crescente com todos os itens da lista inicial mais o item inserido.
ex.: insere_ordenado 2 [1,5,9] [1,2,5,9] -}

insere_ordenado :: Ord t => t -> [t] -> [t]
insere_ordenado a [] = [a]
insere_ordenado a (c:r) 
  | a <= c    = a : c : r
  | otherwise = c : insere_ordenado a r

-- -------------------------------------------------------------------------------------------------------------------------
{- 22. mediana: recebe uma lista de números e retorna a mediana deles.
ex.: mediana [6,2,9,0,8,3,0,2] 2.5 -}

mediana :: (Ord t, RealFrac t) => [t] -> t
mediana [] = error "Erro lista vazia não tem mediana"
mediana a
  | odd tamanho  = elementoDaPos lista meio
  | otherwise    = ( elementoDaPos lista meio + elementoDaPos lista (meio - 1) ) / 2
  where 
    lista = ordena a  
    tamanho = nmrElementos lista
    meio = tamanho `div` 2

ordena :: Ord t => [t] -> [t]
ordena (c:r) = insere_ordenado c (ordena r) 
ordena [] = []

-- recebe uma lista e um indice e retona o elemento daquele indice da lista 
elementoDaPos :: [a] -> Int -> a
elementoDaPos (c:_) 0 = c
elementoDaPos (_:r) indice = elementoDaPos r (indice - 1)
elementoDaPos [] 0 = error "Lista Vazia"

-- -------------------------------------------------------------------------------------------------------------------------
{- 25. rodar_direita: recebe um número natural, uma lista e retorna uma nova lista onde a posição
dos elementos mudou como se eles tivessem sido “rodados”.
ex.: rodar_direita 0 [1,2,3,4,5] [1,2,3,4,5] ⇒
rodar_direita 1 [1,2,3,4,5] [5,1,2,3,4] ⇒
rodar_direita 3 [1,2,3,4,5] [3,4,5,1,2] ⇒
rodar_direita 4 [1,2,3,4,5] [2,3,4,5,1]  -}

rodar_direita :: Int -> [a] -> [a] 

rodar_direita _ [] = []
rodar_direita 0 a = a
rodar_direita n a = rodar_direita (n-1) (ultimo_elemento a : remove_ultimo_elemento a)  

-- Encontra o ultimo elemento da lista 
ultimo_elemento :: [a] -> a
ultimo_elemento [a] = a
ultimo_elemento (c:r) = ultimo_elemento r

-- remove o ultimo elemento 
remove_ultimo_elemento :: [a] -> [a]
remove_ultimo_elemento [] = []
remove_ultimo_elemento (c:[]) = []
remove_ultimo_elemento (c:r) = c: remove_ultimo_elemento r

-- auxilia na rotação para direita 
aux_rot :: a -> [a] -> [a]
aux_rot  a (c:r) = (a:c:r) 

-- -------------------------------------------------------------------------------------------------------------------------
{-28. media: Recebe uma lista de números e retorna a média aritmética deles. -}

media :: (Ord t, RealFrac t) => [t] -> t
media [] = error "Lista vazia"
media l = soma l / fromIntegral (nmrElementos l )

-- -------------------------------------------------------------------------------------------------------------------------
{- 31. seleciona: recebe uma lista qualquer e uma lista de posições, retorna uma lista com os
elementos da primeira que estavam nas posições indicadas.
ex.: seleciona [’a’,’b’,’c’,’d’,’e’,’f’] [1,4,3,4] [’a’,’d’,’c’,’d’]  -}

seleciona :: [a] -> [Int] -> [a]
seleciona [] _ = []
seleciona _ [] = []
seleciona a (c:r) = ((seleciona_elemento c a):seleciona a r)


seleciona_elemento :: Int -> [a] -> a
seleciona_elemento n (c:r) 
  |n == 1 = c
  |otherwise = seleciona_elemento (n-1) r 

-- -------------------------------------------------------------------------------------------------------------------------
{- 34. recebe um numero e retorna se ele é primo ou não -}
ehPrimo :: Int -> Bool
ehPrimo 1 = False  
ehPrimo n
  | n <= 1    = False  
  | otherwise = not (temDivisores n 2)

  -- função auxiliar que testa se o número possui algum divisor
temDivisores n i
  | i * i > n = False  
  | n `mod` i == 0 = True 
  | otherwise = temDivisores n (i + 1) 

  -- -------------------------------------------------------------------------------------------------------------------------
  {- 37. compactar: recebe uma lista de números e transforma todas as repetições em sub-listas de
dois elementos: sendo o primeiro elemento o número de repetições encontradas e o segundo
elemento é o número que repete na lista original. Os números que não repetem na lista
original não devem ser alterados.
ex.: compactar [2,2,2,3,4,4,2,9,5,2,4,5,5,5] [[3,2],[3],[2,4],[2],[9],[5],[2],[4],[3,5]]   -}

compactar :: [Int] -> [[Int]]
compactar [] = []
compactar (c:r) = processa_grupo c 1 r
  where
    processa_grupo atual count [] 
      | count > 1 = [[count, atual]] 
      | otherwise = [[atual]]       
    processa_grupo atual count (c:r)
      | atual == c = processa_grupo atual (count + 1) r 
      | count > 1  = [count, atual] : processa_grupo c 1 r 
      | otherwise  = [atual] : processa_grupo c 1 r 