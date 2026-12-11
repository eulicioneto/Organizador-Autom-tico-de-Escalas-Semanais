% Fatos: Grade curricular e histórico dos alunos

% pre_requisito(Requisito, Disciplina): Requisito deve ser cursado antes de Disciplina
pre_requisito(algoritmos, aed1).
pre_requisito(aed1, aed2).
pre_requisito(logica, ia).

% cursou(Aluno, Disciplina): para cadastrar novos alunos, basta adicionar linhas aqui
cursou(ana, algoritmos).
cursou(ana, logica).
cursou(bruno, algoritmos).
cursou(bruno, aed1).


% Regra 1: Inferência composta (Elegibilidade)

% O aluno pode cursar Disc se cumpriu o pré-requisito e ainda não cursou Disc
% \+ significa "não": é verdadeiro quando cursou(Aluno, Disc) não é provável
pode_cursar(Aluno, Disc) :-
    pre_requisito(Req, Disc),
    cursou(Aluno, Req),
    \+ cursou(Aluno, Disc).


% Regra 2: Inferência recursiva (Cadeia de dependências)

% Caso base: Req é pré-requisito direto de Disc
depende_de(Disc, Req) :-
    pre_requisito(Req, Disc).

% Caso recursivo: Req é pré-requisito de algum pré-requisito de Disc
depende_de(Disc, Req) :-
    pre_requisito(Intermediaria, Disc),
    depende_de(Intermediaria, Req).


% Teste de Exceção (usado por --teste-erro)

% Lança um erro de propósito para o C++ capturar
teste_erro :-
    throw(error(teste_de_erro, _)).