# Z26a - Analisadores Léxico e Sintático

Implementação em C de analisadores léxico e sintático para a linguagem Z26a, desenvolvida na disciplina de Compiladores.

O projeto implementa as duas primeiras etapas de um processo de compilação: a análise léxica, baseada em um Autômato Finito Determinístico (AFD), e a análise sintática, utilizando um analisador descendente preditivo não recursivo LL(1).

Os dois analisadores trabalham em sequência, comunicando-se por meio de um arquivo intermediário de tokens.

```text
Programa-fonte
      |
      v
Analisador Léxico (AFD)
      |
      v
saida_tokens.txt
      |
      v
Analisador Sintático (LL(1))
      |
      v
saida_sintatico.txt
```

## 🎯 Objetivo

Desenvolver analisadores capazes de reconhecer e verificar programas escritos na linguagem Z26a, identificando erros léxicos e sintáticos.

A implementação busca demonstrar a aplicação de conceitos de teoria da computação e construção de compiladores, incluindo autômatos finitos, gramáticas livres de contexto, conjuntos FIRST e FOLLOW e análise sintática preditiva.

## 📝 Sobre a linguagem Z26a

A Z26a é uma linguagem simples, destinada à descrição de algoritmos básicos com operações aritméticas sobre números inteiros e comandos de entrada e saída.

### Características

- Um único tipo de dado: números inteiros.
- Não exige declaração prévia de variáveis.
- Comandos separados por vírgulas, com vírgula final opcional.
- Estruturas condicionais e de repetição.
- Expressões aritméticas com precedência de operadores.
- Comentários entre colchetes, inclusive em múltiplas linhas.

### Comandos disponíveis

| Comando | Sintaxe | Descrição |
|---|---|---|
| Atribuição | `id := expressão` | Calcula uma expressão e armazena o resultado em uma variável. |
| Leitura | `LEIA id` | Lê um número inteiro do console. |
| Escrita | `ESCREVA expressão` | Exibe um texto ou o resultado de uma expressão. |
| Condicional | `SE condição ENTÃO ... SENÃO ... FIM` | Executa comandos de acordo com uma condição. O bloco `SENÃO` é opcional. |
| Repetição | `FAÇA ... ENQUANTO condição` | Executa um bloco de comandos enquanto a condição for verdadeira. |

### Elementos léxicos

- **Identificadores:** de uma a três letras minúsculas, sem números.
- **Palavras reservadas:** `SE`, `ENTÃO`, `SENÃO`, `FIM`, `FAÇA`, `ENQUANTO`, `LEIA` e `ESCREVA`.
- **Números:** sequências de dígitos inteiros.
- **Textos:** sequências de caracteres entre apóstrofos.
- **Operadores aritméticos:** `+`, `-`, `*` e `/`.
- **Operadores relacionais:** `>` e `=`.
- **Operador de atribuição:** `:=`.

## 🔍 Analisador Léxico

Implementado manualmente em C por meio de um **Autômato Finito Determinístico (AFD)**, codificado diretamente utilizando estruturas de controle `switch-case`, sem o uso de geradores de analisadores, como Lex ou Flex.

O analisador percorre o programa-fonte caractere por caractere e identifica os elementos da linguagem, transformando-os em tokens.

### Principais responsabilidades

- Reconhecer identificadores, números e textos.
- Identificar palavras reservadas.
- Reconhecer operadores e delimitadores.
- Ignorar espaços, tabulações, quebras de linha e comentários.
- Identificar caracteres e construções inválidas.
- Registrar erros léxicos e continuar a análise.

Os tokens são armazenados no arquivo `saida_tokens.txt`, contendo o tipo do token, seu lexema e a linha de origem no programa-fonte.

## 🌳 Analisador Sintático

Implementado como um analisador **descendente preditivo não recursivo LL(1)**, utilizando uma pilha explícita e uma tabela de análise preditiva.

A implementação utiliza uma gramática livre de contexto composta por 28 produções.

### Etapas de construção

- Definição da gramática LL(1).
- Cálculo dos conjuntos FIRST e FOLLOW.
- Construção dos conjuntos de seleção das produções.
- Verificação de conflitos para confirmar a propriedade LL(1).
- Construção da tabela de análise preditiva.
- Implementação do algoritmo de análise utilizando pilha.

### Tratamento e recuperação de erros

O analisador possui mecanismos para identificar e registrar erros sintáticos e léxicos, permitindo continuar a análise e localizar múltiplos problemas em uma mesma execução.

As ações de recuperação incluem:

- **sai:** remove o símbolo esperado do topo da pilha, sem avançar a entrada.
- **varre:** descarta o token atual da entrada, mantendo a pilha.

O processo é registrado no arquivo `saida_sintatico.txt`, no formato:

`<topo_da_pilha, entrada_atual, ação>`

Ao final, o analisador informa se o programa foi aceito ou rejeitado e apresenta a quantidade e as linhas dos erros encontrados.

## 🛠️ Tecnologias e conceitos utilizados

- Linguagem C
- GCC
- Autômato Finito Determinístico (AFD)
- Gramáticas Livres de Contexto
- Análise Sintática LL(1)
- Conjuntos FIRST e FOLLOW
- Tabela de Análise Preditiva
- Estrutura de Dados: Pilha
- Manipulação de arquivos em C

## 📁 Estrutura do projeto

```text
z26a-lexical-syntax-analyzer/
├── README.md
├── .gitignore
│
├── src/
│   ├── lexico.c
│   └── sintatico.c
│
├── examples/
│   ├── entrada_valida.txt
│   └── entrada_com_erro.txt
│
└── docs/
    └── z26a-documentacao.pdf
```

## ▶️ Como compilar e executar

### Pré-requisitos

- GCC
- Terminal com suporte à execução de programas C

### 1. Clone o repositório

```bash
git clone https://github.com/SEU-USUARIO/z26a-lexical-syntax-analyzer.git
```

### 2. Acesse a pasta do projeto

```bash
cd z26a-lexical-syntax-analyzer
```

### 3. Compile os analisadores

```bash
gcc src/lexico.c -o lexico
gcc src/sintatico.c -o sintatico
```

### 4. Execute o analisador léxico

Passe o caminho do programa-fonte como argumento:

```bash
./lexico examples/entrada_valida.txt
```

O programa gera o arquivo `saida_tokens.txt`, que contém os tokens reconhecidos.

### 5. Execute o analisador sintático

```bash
./sintatico
```

O analisador lê automaticamente o arquivo `saida_tokens.txt` e gera o relatório `saida_sintatico.txt`, contendo o passo a passo da análise e o resultado final.

Para testar a recuperação de erros, execute novamente os analisadores utilizando o exemplo com erro:

```bash
./lexico examples/entrada_com_erro.txt
./sintatico
```

## 📚 Documentação

A documentação completa está disponível em [`docs/z26a-documentacao.pdf`](docs/z26a-documentacao.pdf).

O documento apresenta:

- Definição e características da linguagem Z26a.
- Exemplos de programas aceitos e rejeitados.
- Tokens reconhecidos pelo analisador léxico.
- Autômato Finito Determinístico (AFD).
- Gramática livre de contexto LL(1).
- Conjuntos FIRST e FOLLOW.
- Conjuntos de seleção das produções.
- Tabela de análise preditiva.
- Estratégias de tratamento e recuperação de erros.
- Exemplos de execução e resultados dos testes.

---

Projeto desenvolvido como atividade acadêmica da disciplina de Compiladores.
