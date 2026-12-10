%Alunos: Eulício Batista Neto e Gabriel Iossef Vilar
%Curso: Sistemas de Informação
% ORGANIZADOR AUTOMÁTICO DE ESCALAS SEMANAIS

% Os fatos funcionario/1, nome_funcionario/2, preferencia/2
% e disponivel/3 sao gerados pelo programa C++.


:- dynamic funcionario/1.
:- dynamic nome_funcionario/2.
:- dynamic preferencia/2.
:- dynamic disponivel/3.

% Carrega os fatos que foram escritos pelo programa C++.
:- consult('dados_funcionarios.pl').

% Dias e turnos que compoem a semana.
dia(segunda).
dia(terca).
dia(quarta).
dia(quinta).
dia(sexta).
dia(sabado).
dia(domingo).

turno(manha).
turno(tarde).
turno(noite).

% Regra: um funcionario pode ser escalado em um turno quando
% existe um fato informando que ele esta disponivel nesse dia
% e nesse turno.

pode_trabalhar(Funcionario, Dia, Turno) :-
    funcionario(Funcionario),
    disponivel(Funcionario, Dia, Turno).

% Regra: impede que o mesmo funcionario seja colocado em dois
% turnos diferentes do mesmo dia.

nao_trabalhou_no_dia(Funcionario, Dia, EscalaParcial) :-
    \+ member(trabalho(Funcionario, Dia, _), EscalaParcial).

% Regra: conta quantos turnos o funcionario ja recebeu.
% Cada turno possui seis horas; o limite semanal de 30 horas
% equivale a, no maximo, cinco turnos.

quantidade_turnos(Funcionario, Escala, Quantidade) :-
    findall(
        1,
        member(trabalho(Funcionario, _, _), Escala),
        Lista
    ),
    length(Lista, Quantidade).

respeita_limite_semanal(Funcionario, Escala) :-
    quantidade_turnos(Funcionario, Escala, Quantidade),
    Quantidade < 5.

% Preferencia é um critério de prioridade, não uma obrigacão.
% O valor 0 significa que o turno combina com a preferencia;
% o valor 1 significa que é um turno diferente.

prioridade(Funcionario, Turno, 0) :-
    preferencia(Funcionario, Turno),
    !.

prioridade(_, _, 1).

% Gera a lista com os 21 horários da semana:
% 7 dias multiplicados por 3 turnos.

todos_os_horarios(Horarios) :-
    findall(
        (Dia, Turno),
        (dia(Dia), turno(Turno)),
        Horarios
    ).

% Para cada horário, seleciona um funcionario disponível.
% A lista de candidatos é ordenada pela preferência.
% member/2 permite que o Prolog tente outras possibilidades quando uma escolha impede completar a escala.
% Esse processo utiliza backtracking.

distribuir([], Escala, Escala).

distribuir([(Dia, Turno)|Restantes], EscalaParcial, EscalaFinal) :-
    findall(
        Prioridade-Funcionario,
        (
            pode_trabalhar(Funcionario, Dia, Turno),
            nao_trabalhou_no_dia(Funcionario, Dia, EscalaParcial),
            respeita_limite_semanal(Funcionario, EscalaParcial),
            prioridade(Funcionario, Turno, Prioridade)
        ),
        Candidatos
    ),

    keysort(Candidatos, CandidatosOrdenados),

    member(_-Escolhido, CandidatosOrdenados),

    distribuir(
        Restantes,
        [trabalho(Escolhido, Dia, Turno)|EscalaParcial],
        EscalaFinal
    ).

% Predicado principal.
% Somente tem êxito se conseguir atribuir um funcionario a cada um dos 21 horários respeitando todas as regras.

gerar_escala :-
    todos_os_horarios(Horarios),
    distribuir(Horarios, [], Escala),
    reverse(Escala, EscalaOrdenada),
    nl,
    writeln('========== ESCALA SEMANAL ENCONTRADA =========='),
    imprimir_escala(EscalaOrdenada),
    nl,
    writeln('Legenda: cada turno corresponde a 6 horas.'),
    writeln('Limite individual: 5 turnos (30 horas) por semana.').

% Exibe a escala encontrada, agrupada por dia.

imprimir_escala([]).

imprimir_escala([trabalho(Funcionario, Dia, Turno)|Restantes]) :-
    format('~n~w:~n', [Dia]),
    imprimir_turnos_do_dia(Dia,
        [trabalho(Funcionario, Dia, Turno)|Restantes],
        RestanteDoDia),
    imprimir_escala(RestanteDoDia).

imprimir_turnos_do_dia(_, [], []).

imprimir_turnos_do_dia(Dia, [trabalho(F, Dia, T)|Restantes], Saida) :-
    !,
    nome_funcionario(F, Nome),
    horario(T, Faixa),
    format('  ~w - ~s (~w)~n', [T, Nome, Faixa]),
    imprimir_turnos_do_dia(Dia, Restantes, Saida).

imprimir_turnos_do_dia(_Dia, Lista, Lista).

horario(manha, '06:00-12:00').
horario(tarde, '12:00-18:00').
horario(noite, '18:00-00:00').
