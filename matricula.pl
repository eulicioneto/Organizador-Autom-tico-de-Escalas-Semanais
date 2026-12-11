% Fatos: Grade curricular e histórico dos alunos

% pre_requisito(Requisito, Disciplina): É preciso cursar Pré-requisito(Requisito) antes de cursar Disciplina(Disciplina)
pre_requisito(algoritmos, aed1).
pre_requisito(aed1, aed2).
pre_requisito(logica, ia).

% cursou(Aluno, Disciplina): para cadastrar novos alunos, basta adicionar novas linhas com o nome do aluno(Primeiro Parâmetro) e a disciplina cursada(Segundo Parâmetro)
cursou(ana, algoritmos).
cursou(ana, logica).
cursou(bruno, algoritmos).
cursou(bruno, aed1).


% Regra 1: Inferência composta (Elegibilidade)

% O aluno pode cursar Disciplina(Disc) se cumpriu o pré-requisito e ainda não cursou Disciplina(Disc)
% \+ corresponde a "não" e é verdadeiro quando cursou(Aluno, Disc) não é provável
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

% Lança um erro, de forma deliberada, para o C++ capturar
teste_erro :-
    throw(error(teste_de_erro, _)).