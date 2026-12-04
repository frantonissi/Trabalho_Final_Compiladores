# Guia de estudo do compilador Simples

O trabalho acrescenta funções tipadas à linguagem Simples. Uma chamada avalia os argumentos por valor e funciona como uma expressão. Quando a execução encontra `retorne expressão`, a função entrega o valor ao chamador e encerra aquela chamada imediatamente.

## Compilar e executar

Na pasta do projeto, com Flex, Bison, GCC e Make instalados:

```bash
make
./simples teste1
./simples teste1.simples
```

As duas últimas linhas compilam o mesmo arquivo de entrada e gravam a tradução em `teste1.mvs`. Para executar a tradução, use a Máquina Virtual Simples. Na organização de pastas usada na validação, o comando foi:

```bash
../Compiladores/Parte3/mvs teste1.mvs
```

Use `make limpa` para remover o executável e os arquivos que Flex e Bison geram. Em seguida, `make` recompila o projeto a partir dos quatro arquivos do ZIP.

## Um programa completo

Salve o código abaixo em `teste1.simples`. A execução escreve `20`.

```text
programa teste1
fn inteiro maior(inteiro a inteiro b)
inicio
    se a > b
        entao retorne a
        senao retorne b
    fimse
fimfn
inicio
    escreva maior(10 20)
fimprograma
```

As funções aparecem entre as declarações globais e o `inicio` do programa principal. Cada declaração tem tipo de retorno, nome e lista de parâmetros. O corpo pode declarar variáveis locais antes de seu próprio `inicio`. Use `nome()` para funções sem parâmetros. A declaração e a chamada exigem o nome colado ao `(`. Os parâmetros são pares de tipo e nome separados por espaço. Os argumentos são expressões justapostas, como em `maior(x + 1 y * 2)`.

## O que cada arquivo faz

| Arquivo | Responsabilidade |
| --- | --- |
| `lexico.l` | Reconhece palavras reservadas, identificadores, números e operadores. Entrega tokens e valores ao Bison. |
| `sintatico.y` | Define a gramática, executa as verificações semânticas e emite a tradução MVS durante as reduções. Também contém o ponto de entrada do compilador. |
| `utils.c` | Mantém a tabela de símbolos e reúne as rotinas de consulta, verificação de tipos e geração de instruções. |
| `makefile` | Gera `lexico.c` com Flex e `sintatico.c`, `sintatico.h` e `sintatico.output` com Bison. O GCC compila o C gerado e produz `simples`. |

### 1. Análise léxica

O Flex lê caracteres e reconhece `fn`, `fimfn` e `retorne` como palavras reservadas. Quando reconhece um identificador, verifica se o caractere imediatamente seguinte é `(`. Se for, devolve `T_NOME_FUNCAO`. Caso contrário, devolve `T_IDENTIF`. A ação `yyless` devolve o parêntese à entrada para que a leitura seguinte produza `T_ABRE`.

A classificação consulta as palavras reservadas antes de classificar o identificador. Isso preserva expressões como `NAO(V)` e comandos como `escreva(3)`. O scanner também preenche `yylval` com o texto do identificador ou o valor numérico. Cada token guarda seu próprio valor na pilha do Bison, o que permite consultar um nome mesmo depois de ler a expressão que vem em seguida.

### 2. Análise sintática

O Bison organiza os tokens em construções da linguagem. A regra `funcao` agrupa o cabeçalho, as declarações locais e os comandos entre `inicio` e `fimfn`. A regra `retorno` reconhece `retorne expressao` e consulta o contexto atual para exigir uma função. Como `retorno` é um comando, ele também cabe nas listas de comandos de um `se` ou `enquanto`.

A regra `termo` admite uma `chamada`. Por isso o resultado pode aparecer em uma atribuição, em uma operação, em `escreva`, em outro `retorne` ou como argumento de outra função. Os operadores mantêm a precedência da linguagem base. Por exemplo, o parser agrupa `a + b * c` como `a + (b * c)`.

Nas ações do Bison, `$1`, `$2` e `$3` referenciam valores de símbolos da regra e `$$` define o valor da redução. Uma expressão carrega seu tipo. A regra `argumentos` carrega a função chamada e a quantidade já lida. Cada chamada aninhada tem seu próprio registro na pilha do parser, inclusive quando duas chamadas usam a mesma função.

### 3. Análise semântica

A tabela registra nome, categoria, tipo e endereço. Para cada função, guarda também seu rótulo de entrada e os tipos dos parâmetros na ordem da declaração. O endereço de uma variável global é absoluto e o de um parâmetro ou de uma variável local é relativo à base da chamada.

A assinatura é preenchida antes de compilar o corpo. Isso permite chamar a própria função durante a compilação desse corpo. A busca também permite chamar funções declaradas anteriormente. A ordem das declarações importa para chamadas entre funções porque a análise percorre o código uma vez.

Cada função abre um escopo para seus parâmetros e variáveis locais. A busca começa pelo símbolo inserido mais recentemente, de modo que um nome local pode encobrir um global. É erro declarar o mesmo nome duas vezes no mesmo escopo. Ao terminar a função, o compilador descarta suas entradas locais e mantém a assinatura disponível para outras chamadas.

Na chamada, cada tipo é comparado ao parâmetro da mesma posição, e o fechamento do parêntese verifica a quantidade final. No `retorne`, o tipo da expressão deve coincidir com o tipo do cabeçalho. Uma função `logico` pode retornar `a > b`, cujo resultado é lógico. Usar uma variável como função ou uma função como variável gera erro.

Para evitar chegar a `fimfn` sem produzir um valor, o compilador analisa o fluxo de comandos. Um `retorne` direto encerra o caminho. Uma seleção garante o retorno quando os dois ramos garantem. Uma repetição pode executar zero vezes segundo essa análise. Se o único `retorne` estiver no laço, escreva também o retorno que corresponde ao caminho após o laço.

## Como a MVS executa funções

O compilador escreve `INPP`, reserva as variáveis globais com `AMEM` quando necessário e usa `DSVS L0` para iniciar no bloco principal. Os corpos das funções ficam antes de `L0` e cada um começa em seu próprio rótulo com `ENSP`.

### Sequência de chamada e retorno

1. **Chamador** executa `AMEM 1` para reservar uma célula para o resultado, depois avalia os argumentos da esquerda para a direita. Cada expressão deposita seu valor na pilha.
2. **Chamador** executa `SVCP` para salvar o endereço da instrução seguinte ao salto. `DSVS Lx` transfere a execução para o rótulo da função.
3. **Função** executa `ENSP`, que guarda a base anterior e estabelece a base da chamada atual. Se houver variáveis locais, `AMEM` reserva as células correspondentes.
4. **Função** avalia a expressão de `retorne` e grava o valor na célula do resultado com `ARZL`. Se houver locais, `DMEM` libera esse espaço.
5. **Função** executa `RTSP n`, onde `n` é a quantidade de parâmetros. A MVS restaura a base e o endereço de retorno e retira da pilha os argumentos e os dados de controle. O resultado fica no topo e passa a compor a expressão que continha a chamada.

Para `maior(10 20)`, após `ENSP` o quadro tem a seguinte disposição. Os deslocamentos são relativos à base `d` estabelecida para essa chamada.

| Deslocamento | Conteúdo |
| --- | --- |
| `-5` | Célula reservada pelo chamador para o resultado |
| `-4` | Primeiro argumento, `a = 10` |
| `-3` | Último argumento, `b = 20` |
| `-2` | Endereço de retorno |
| `-1` | Base anterior |
| `0` em diante | Células das variáveis locais, quando declaradas |

A fórmula do parâmetro de índice `i`, começando em zero, é `i - n - 2`. A da célula de retorno é `-n - 3`. Com um parâmetro, como em `quadrado`, o parâmetro ocupa `-3` e o resultado ocupa `-4`. Sem parâmetros, o resultado ocupa `-3`.

### Leitura do código de `maior`

A comparação carrega `a` com `CRVL -4`, carrega `b` com `CRVL -3` e compara com `CMMA`. `DSVF L2` consome o resultado lógico e salta para o início do `senao` se a condição for falsa. Com `a = 10` e `b = 20`, esse ramo carrega `b`, grava `20` com `ARZL -5` e executa `RTSP 2`. De volta ao bloco principal, `ESCR` consome o `20` do topo da pilha.

A estrutura da seleção inclui um salto e um rótulo de junção. Se o ramo já executou `RTSP`, a execução voltou ao chamador antes de alcançar esse salto.

### Passagem por valor, aninhamento e recursão

- Em `f(x)`, `CRVG` ou `CRVL` carrega o valor de `x` para a pilha. Alterar o parâmetro com `ARZL` muda a célula desse argumento na chamada. O `x` do chamador mantém seu valor.
- Em `quadrado(quadrado(x))`, a chamada externa reserva sua célula de resultado primeiro. A chamada interna reserva outra célula, executa e deixa seu resultado como argumento da chamada externa. Para `x = 3`, a interna produz `9` e a externa produz `81`.
- Em `fatorial(a - 1)`, o salto volta ao mesmo rótulo. Cada `ENSP` estabelece uma base nova, com sua própria cópia de `a`, endereço de retorno e célula de resultado. Cada retorno restaura o quadro anterior, que pode então multiplicar seu `a` pelo resultado da chamada recursiva. Para `a = 3`, os resultados na volta são `1`, `1`, `2` e `6`.

## Diagnósticos e arquivos de saída

O compilador informa a linha e a causa nos erros léxicos, sintáticos e semânticos. Os erros de sintaxe informam também o token encontrado e os esperados. O código sai primeiro em um arquivo temporário no diretório de destino. Após uma compilação bem-sucedida, esse arquivo é renomeado para `.mvs`. Em caso de erro, o temporário é removido e uma tradução anterior fica disponível. A execução retorna `0` em caso de sucesso, `10` em caso de erro de compilação e `20` em caso de erro de uso ou de arquivo.

Os literais inteiros fora do intervalo são rejeitados no léxico. Em valores com mais de cinco dígitos, o gerador usa uma sequência de constantes menores, multiplicações e somas para respeitar o formato lido pela MVS usada na validação.

## Casos verificados

As traduções dos quatro exemplos foram comparadas com as listagens do PDF, incluindo instruções, operandos e rótulos, e executadas na MVS.

| Exemplo | Entrada | Saída |
| --- | --- | --- |
| `maior(10 20)` | Sem leitura | `20` |
| `maior(x y)` com variável local | `17, 4` e `3, 12` | `17` e `12` |
| `quadrado(quadrado(x))` | `3` | `81` |
| `fatorial(x)` | `5` e `0` | `120` e `1` |

Também foram executadas funções sem parâmetros, retorno lógico, leitura de variável local, alteração de parâmetro por valor, retorno dentro de laço e recursão com variável local. Entre os erros verificados estão quantidade incorreta de argumentos, troca de tipo, espaço antes de `(`, retorno fora de função, retorno incompatível e nomes fora do seu escopo.

## Perguntas para a prova

1. **Como o compilador distingue uma variável de uma chamada?** O léxico consulta o caractere seguinte ao nome e produz um token próprio quando encontra `(` imediatamente.
2. **Por que a assinatura é registrada antes do corpo?** Quando a função chama a si mesma, seu rótulo, tipo de retorno e tipos de parâmetros já estão disponíveis.
3. **O que faz `AMEM 1` imediatamente antes dos argumentos?** Reserva a célula na qual a função chamada gravará seu resultado.
4. **Por que `DMEM` vem antes de `RTSP` quando há locais?** A MVS espera que o topo da pilha esteja na base anterior salva por `ENSP`. `DMEM` retira as células locais e expõe a base salva.
5. **Onde fica o resultado de uma função com três parâmetros?** Em `-6`, pela fórmula `-n - 3`. Os parâmetros ocupam `-5`, `-4` e `-3`.
6. **Como a execução sabe qual das chamadas recursivas deve continuar?** Cada quadro guarda seu próprio endereço de retorno. `RTSP` restaura o endereço guardado no quadro atual.
7. **Por que o compilador rejeita `maior(10 V)`?** O segundo argumento é lógico e o segundo parâmetro foi declarado inteiro.
8. **Por que uma saída no meio do corpo encerra a função?** Cada `retorne` gera sua própria sequência de gravação do resultado, liberação de locais e `RTSP`.
