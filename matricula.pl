% --- FATOS: Grade curricular e histórico dos alunos ---
pre_requisito(algoritmos, aed1).
pre_requisito(aed1, aed2).
pre_requisito(logica, ia).

cursou(ana, algoritmos).
cursou(ana, logica).
cursou(bruno, algoritmos).
cursou(bruno, aed1).

% --- REGRA 1: Inferência composta (Elegibilidade) ---
% O aluno pode cursar Disc se já cursou o pré-requisito e ainda não cursou Disc.
pode_cursar(Aluno, Disc) :-
    pre_requisito(Req, Disc),
    cursou(Aluno, Req),
    \+ cursou(Aluno, Disc).

% --- REGRA 2: Inferência recursiva (Cadeia de dependências) ---
% Verifica pré-requisitos diretos e indiretos de uma disciplina.
depende_de(Disc, Req) :-
    pre_requisito(Req, Disc).
depende_de(Disc, Req) :-
    pre_requisito(Intermediaria, Disc),
    depende_de(Intermediaria, Req).
