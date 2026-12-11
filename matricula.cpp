#include <iostream>
#include <string>
#include <SWI-cpp2.h>

int main(int argc, char **argv) {

    // Verifica se o nome do aluno foi informado
    if (argc < 2) {
        std::cerr << "Uso: " << argv[0]
                  << " <nome_aluno> [--teste-erro]\n";
        return 1;
    }

    try {

        // 1. Inicializa o SWI-Prolog (sem banner e sem repassar os argumentos do usuario)
        char *pl_argv[] = { argv[0], (char *)"--quiet", nullptr };
        PlEngine e(2, pl_argv);

        // 2. Carrega a base de conhecimento
        if (!PlCall("consult", PlTermv(PlTerm_atom("matricula.pl")))) {
            std::cerr << "Erro: nao foi possivel carregar matricula.pl\n";
            return 1;
        }

        // 3. Teste opcional de captura de excecoes
        if (argc >= 3 && std::string(argv[2]) == "--teste-erro") {

            std::cout << "\nExecutando teste de excecao...\n";

            predicate_t pred = PL_predicate("teste_erro", 0, "user");
            qid_t q = PL_open_query(nullptr,
                                    PL_Q_CATCH_EXCEPTION | PL_Q_NODEBUG,
                                    pred, 0);

            int ok = PL_next_solution(q);

            if (!ok) {
                term_t ex = PL_exception(q);

                if (ex) {
                    char *msg = nullptr;
                    if (PL_get_chars(ex, &msg, CVT_WRITE | BUF_MALLOC)) {
                        std::cout << "[Excecao capturada com sucesso]: "
                                  << msg << "\n";
                        PL_free(msg);
                    } else {
                        std::cout << "[Excecao capturada com sucesso]\n";
                    }
                } else {
                    std::cout << "O predicado apenas falhou (sem excecao).\n";
                }
            } else {
                std::cout << "A excecao nao foi lancada.\n";
            }

            PL_close_query(q);
        }

        // Nome do aluno informado na execucao
        std::string aluno = argv[1];

        // 4. Regra 1: pode_cursar(Aluno, Disc)
        PlTermv args_cursar(2);

        if (!args_cursar[0].unify_atom(aluno)) {
            std::cerr << "Erro ao definir o nome do aluno.\n";
            return 1;
        }

        PlQuery q_cursar("pode_cursar", args_cursar);

        std::cout << "\nDisciplinas liberadas para " << aluno << ":\n";

        bool encontrou = false;

        while (q_cursar.next_solution()) {
            std::cout << "  - " << args_cursar[1].as_string() << "\n";
            encontrou = true;
        }

        if (!encontrou) {
            std::cout << "  (nenhuma disciplina encontrada)\n";
        }

        // 5. Regra 2: depende_de(Disc, Req)
        PlTermv args_dep(2);

        if (!args_dep[0].unify_atom("aed2")) {
            std::cerr << "Erro ao definir a disciplina.\n";
            return 1;
        }

        PlQuery q_dep("depende_de", args_dep);

        std::cout << "\nCadeia de pre-requisitos de aed2:\n";

        while (q_dep.next_solution()) {
            std::cout << "  - " << args_dep[1].as_string() << "\n";
        }

    }
    catch (const PlExceptionBase &ex) {
        std::cerr << "\n[Erro Prolog capturado em C++]: "
                  << ex.what() << "\n";
        return 1;
    }

    return 0;
}