# Organizador de Escalas Semanais — C++ + SWI-Prolog

## Arquivos

- `main.cpp`: entrada de dados, geração dos fatos e inicialização do SWI-Prolog.
- `organizador.pl`: base de regras e mecanismo de busca da escala.
- `dados_funcionarios.pl`: gerado automaticamente pelo programa C++ após o cadastro.

## Regras implementadas

1. O funcionário só trabalha nos dias e turnos em que está disponível.
2. O funcionário não pode trabalhar em dois turnos no mesmo dia.
3. Cada funcionário pode trabalhar no máximo cinco turnos por semana (30 horas).
4. Cada um dos 21 horários da semana precisa receber um funcionário.
5. O turno preferido é priorizado, mas não é uma restrição obrigatória.

## Dependência

Instale o SWI-Prolog e utilize um terminal em que `swipl-ld` esteja disponível no PATH.
A integração utiliza a interface nativa FLI (`SWI-Prolog.h`) para inicializar o mecanismo Prolog e executar objetivos.

## Compilação

Na pasta que contém `main.cpp` e `organizador.pl`, execute:

```bash
swipl-ld -o organizador main.cpp
```

Em algumas instalações, pode ser necessário acrescentar `-goal true`:

```bash
swipl-ld -o organizador -goal true main.cpp
```

## Execução

Linux/macOS:

```bash
./organizador
```

Windows (terminal com SWI-Prolog configurado):

```powershell
.\organizador.exe
```

Mantenha `organizador.pl` na mesma pasta de execução do programa. O arquivo `dados_funcionarios.pl` será criado pelo C++.

## Observação importante

A aplicação procura uma escala válida, não uma escala matematicamente ótima. A preferência é usada para ordenar as tentativas. Se não existir solução que preencha os 21 horários respeitando as restrições obrigatórias, o Prolog falha e o C++ informa que não encontrou uma escala.

A quantidade de funcionários, isoladamente, não garante uma solução: a disponibilidade de dias e turnos também precisa cobrir todos os horários.
