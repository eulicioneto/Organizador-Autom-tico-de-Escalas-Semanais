% --- FATOS: Grade curricular e historico dos alunos ---

pre_requisito(algoritmos, aed1).
pre_requisito(aed1, aed2).
pre_requisito(logica, ia).

cursou(ana, algoritmos).
cursou(ana, logica).
cursou(bruno, algoritmos).
cursou(bruno, aed1).


% --- REGRA 1: Inferencia composta (Elegibilidade) ---

pode_cursar(Aluno, Disc) :-
    pre_requisito(Req, Disc),
    cursou(Aluno, Req),
    \+ cursou(Aluno, Disc).


% --- REGRA 2: Inferencia recursiva (Cadeia de dependencias) ---

depende_de(Disc, Req) :-
    pre_requisito(Req, Disc).

depende_de(Disc, Req) :-
    pre_requisito(Intermediaria, Disc),
    depende_de(Intermediaria, Req).


% --- TESTE DE EXCECAO (usado por --teste-erro) ---

teste_erro :-
    throw(error(teste_de_erro, _)).