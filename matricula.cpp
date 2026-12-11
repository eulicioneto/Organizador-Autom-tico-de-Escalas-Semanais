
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

        // 1. Inicializa o ambiente SWI-Prolog
        PlEngine e(argv[0]);

        // 2. Carrega a base de conhecimento Prolog
        if (!PlCall("consult", PlTermv(PlTerm_atom("matricula.pl")))) {
            std::cerr << "Erro: nao foi possivel carregar matricula.pl\n";
            return 1;
        }

        std::cout << "Arquivo matricula.pl carregado!\n";

        // 3. Teste opcional para demonstrar captura de excecoes
        // 3. Teste opcional de captura de excecoes
        // 3. Teste opcional de captura de excecoes
        if (argc >= 3 && std::string(argv[2]) == "--teste-erro") {

        std::cout << "\nExecutando teste de excecao...\n";

        try {
        PlCall("throw(error(teste_de_erro, _))");

        std::cout << "A excecao nao foi lancada.\n";
        }
        catch (const PlException &ex) {
        std::cout << "[Excecao capturada com sucesso]: "
                  << ex.as_string() << "\n";
        }
}

        // Recebe o nome do aluno informado na execucao
        std::string aluno = argv[1];

        // 4. Consulta a Regra 1: pode_cursar(Aluno, Disc)

        // Cria dois argumentos:
        // Posicao 0: nome do aluno
        // Posicao 1: variavel livre para receber a disciplina
        PlTermv args_cursar(2);

        if (!args_cursar[0].unify_atom(aluno)) {
            std::cerr << "Erro ao definir o nome do aluno.\n";
            return 1;
        }

        PlQuery q_cursar("pode_cursar", args_cursar);

        std::cout << "\nDisciplinas liberadas para "
                  << aluno << ":\n";

        bool encontrou = false;

        // Backtracking: percorre todas as solucoes encontradas
        while (q_cursar.next_solution()) {

            std::string disc = args_cursar[1].as_string();

            std::cout << "  - " << disc << "\n";

            encontrou = true;
        }

        if (!encontrou) {
            std::cout << "  (nenhuma disciplina encontrada)\n";
        }

        // 5. Consulta a Regra 2: depende_de(Disc, Req)

        // Posicao 0: disciplina consultada
        // Posicao 1: variavel livre para receber os pre-requisitos
        PlTermv args_dep(2);

        if (!args_dep[0].unify_atom("aed2")) {
            std::cerr << "Erro ao definir a disciplina.\n";
            return 1;
        }

        PlQuery q_dep("depende_de", args_dep);

        std::cout << "\nCadeia de pre-requisitos de aed2:\n";

        while (q_dep.next_solution()) {

            std::cout << "  - "
                      << args_dep[1].as_string() << "\n";
        }

    }
    catch (const PlExceptionBase &ex) {

        // Captura excecoes propagadas pelo SWI-Prolog
        std::cerr << "\n[Erro Prolog capturado em C++]: "
                  << ex.what() << "\n";

        return 1;
    }

    return 0;
}
