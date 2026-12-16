# Sistema de Elegibilidade de Matrícula (Prolog + C++)

Este projeto demonstra a integração entre **Programação Lógica (SWI-Prolog)** e **Programação Imperativa/Orientada a Objetos (C++)** utilizando a interface nativa `SWI-cpp2.h`. 

O sistema avalia o histórico escolar de alunos e a matriz de pré-requisitos de um curso para inferir quais disciplinas um estudante está apto a cursar, além de resolver cadeias recursivas de dependências entre matérias e tratar exceções lançadas pelo motor lógico.

---

## 📋 Funcionalidades

- **Inferência de Elegibilidade (`pode_cursar/2`)**: Verifica se o aluno cumpriu os pré-requisitos necessários e ainda não cursou a disciplina alvo (utilizando negação por falha `\+`).
- **Resolução Recursiva de Dependências (`depende_de/2`)**: Mapeia toda a árvore de pré-requisitos diretos e indiretos de uma disciplina.
- **Interoperabilidade C++ ↔ SWI-Prolog**: Inicialização embutida da engine do Prolog (`PlEngine`), carregamento dinâmico da base de conhecimento (`consult`) e iteração sobre múltiplas soluções via *backtracking* (`PlQuery::next_solution()`).
- **Tratamento de Exceções**: Captura de erros lançados intencionalmente pelo Prolog (`throw/1`) diretamente no código C++ através da API C/C++ do SWI-Prolog.

---

## 🗂️ Estrutura do Projeto

```text
.
├── matricula.pl    # Base de conhecimento (fatos e regras lógicas em Prolog)
├── matricula.cpp   # Aplicação principal (interface CLI e ponte com SWI-Prolog)
└── README.md       # Documentação do projeto
```

---

## 🧠 Base de Conhecimento (`matricula.pl`)

### Fatos
* `pre_requisito(Requisito, Disciplina)`: Define a grade curricular (ex.: `algoritmos` $\rightarrow$ `aed1` $\rightarrow$ `aed2`; `logica` $\rightarrow$ `ia`).
* `cursou(Aluno, Disciplina)`: Histórico de disciplinas concluídas por cada aluno (`ana` e `bruno`).

### Regras
* **`pode_cursar(Aluno, Disc)`**: Regra composta que retorna verdadeiro se `Disc` exige `Req`, `Aluno` cursou `Req` e `Aluno` ainda não cursou `Disc`.
* **`depende_de(Disc, Req)`**: Regra recursiva que encontra tanto o pré-requisito imediato quanto os pré-requisitos anteriores na cadeia curricular.
* **`teste_erro`**: Predicado auxiliar que dispara `throw(error(teste_de_erro, _))` para validar o tratamento de exceções no C++.

---

## ⚙️ Pré-requisitos

Para compilar e executar o projeto, você precisará de:
1. **SWI-Prolog** (versão 9.0 ou superior, que inclui o cabeçalho `SWI-cpp2.h`).
2. **Compilador C++** com suporte a C++17 ou superior (`g++` ou `clang++`).

### Instalação no Linux (Ubuntu/Debian)
```bash
sudo apt update
sudo apt install swi-prolog g++
```

---

## 🚀 Como Compilar

A forma mais simples e recomendada de compilar aplicações que embutem o SWI-Prolog é utilizando o utilitário **`swipl-ld`**, que resolve automaticamente os caminhos de inclusão (`include`) e bibliotecas de vinculação (`libswipl`):

```bash
swipl-ld -o matricula matricula.cpp -ld g++ -std=c++17
```

*(Alternativa manual usando `pkg-config` e `g++`)*:
```bash
g++ -std=c++17 matricula.cpp -o matricula $(pkg-config --cflags --libs swipl)
```

---

## 💻 Como Executar

> **Importante:** Execute o binário dentro do mesmo diretório onde se encontra o arquivo `matricula.pl`, pois o código carrega a base via caminho relativo.

### Sintaxe
```bash
./matricula <nome_aluno> [--teste-erro]
```

### Exemplos de Uso

#### 1. Consultar disciplinas para a aluna `ana`
```bash
./matricula ana
```
**Saída esperada:**
```text
Disciplinas liberadas para ana:
  - aed1
  - ia

Cadeia de pre-requisitos de aed2:
  - aed1
  - algoritmos
```

#### 2. Consultar disciplinas para o aluno `bruno`
```bash
./matricula bruno
```
**Saída esperada:**
```text
Disciplinas liberadas para bruno:
  - aed2

Cadeia de pre-requisitos de aed2:
  - aed1
  - algoritmos
```

#### 3. Testar a captura de exceções do Prolog no C++
Adicione a flag opcional `--teste-erro` após o nome do aluno:
```bash
./matricula ana --teste-erro
```
**Saída esperada:**
```text
Executando teste de excecao...
[Excecao capturada com sucesso]: error(teste_de_erro,_142)

Disciplinas liberadas para ana:
  - aed1
  - ia

Cadeia de pre-requisitos de aed2:
  - aed1
  - algoritmos
```

---

## 🔧 Como Adicionar Novos Alunos ou Disciplinas

Edite o arquivo `matricula.pl` e adicione novos fatos sem a necessidade de recompilar o código C++:

```prolog
% Adicionar nova disciplina na grade
pre_requisito(aed2, grafos).

% Adicionar histórico de um novo aluno
cursou(carlos, algoritmos).
cursou(carlos, aed1).
cursou(carlos, aed2).
```
Após salvar o arquivo `matricula.pl`, basta executar `./matricula carlos`.