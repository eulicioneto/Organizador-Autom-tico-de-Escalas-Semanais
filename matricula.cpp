#include <iostream>
#include <string>
#include <SWI-cpp2.h>

int main(int argc, char **argv) {

    if (argc < 2) {
        std::cerr << "Uso: " << argv[0]
                  << " <nome_aluno> [--teste-erro]\n";
        return 1;
    }

    try {

        PlEngine e(argv[0]);

        // Carrega a base de conhecimento Prolog
        PlTermv args_consulta(1);
        args_consulta[0].unify_term(PlTerm_atom("matricula.pl"));

        PlQuery q_consulta("consult", args_consulta);

        if (!q_consulta.next_solution()) {
        std::cerr << "Erro: nao foi possivel carregar matricula.pl\n";
        return 1;
        }

        std::cout << "Arquivo matricula.pl carregado!\n";

        // Verifica se o usuario solicitou o teste de erro
        if (argc >= 3 && std::string(argv[2]) == "--teste-erro") {

            PlTermv erro_args(PlTerm_atom("teste"));
            PlQuery q_erro("predicado_inexistente", erro_args);

            (void)q_erro.next_solution();
        }

        std::string aluno = argv[1];

        // O restante do seu codigo continua aqui...

        // 2. Consulta à Regra 1: pode_cursar(Aluno, X)
        // Conversão C++ (std::string) -> Prolog (Átomo) e variável livre (PlTerm_var)
        PlTermv args_cursar{PlTerm_atom(aluno), PlTerm_var()};
        PlQuery q_cursar("pode_cursar", args_cursar);

        std::cout << "Disciplinas liberadas para " << aluno << ":\n";
        bool encontrou = false;

        // Backtracking controlado pelo C++ a cada chamada de next_solution()
        while (q_cursar.next_solution()) {
            // Conversão Prolog (Termo unificado) -> C++ (std::string)
            std::string disc = args_cursar[1].as_string();
            std::cout << "  - " << disc << "\n";
            encontrou = true;
        }
        if (!encontrou) std::cout << "  (nenhuma disciplina encontrada)\n";

        // 3. Consulta à Regra 2 (Recursiva): depende_de(aed2, Req)
        PlTermv args_dep{PlTerm_atom("aed2"), PlTerm_var()};
        PlQuery q_dep("depende_de", args_dep);

        std::cout << "\nCadeia de pre-requisitos de aed2:\n";
        while (q_dep.next_solution()) {
            std::cout << "  - " << args_dep[1].as_string() << "\n";
        }

    } catch (const PlExceptionBase &ex) {
        // Tratamento de exceções propagadas da FLI do SWI-Prolog para o C++
        std::cerr << "[Erro Prolog capturado em C++]: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
