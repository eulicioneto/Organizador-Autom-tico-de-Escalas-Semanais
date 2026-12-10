#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>
#include <SWI-Prolog.h>

using namespace std;

const string DIAS[7] = {
    "segunda", "terca", "quarta", "quinta",
    "sexta", "sabado", "domingo"
};

const string TURNOS[3] = {"manha", "tarde", "noite"};

struct Funcionario {
    string nome;
    vector<int> diasDisponiveis;
    vector<int> turnosDisponiveis;
    int turnoPreferido;
};

// Escapa caracteres especiais para gravar o nome como string Prolog.
string escaparStringProlog(const string& texto) {
    string resultado;

    for (char c : texto) {
        if (c == '\\' || c == '"')
            resultado += '\\';

        if (c == '\n' || c == '\r')
            resultado += ' ';
        else
            resultado += c;
    }

    return resultado;
}

int lerInteiro(const string& mensagem, int minimo, int maximo) {
    int valor;

    while (true) {
        cout << mensagem;

        if (cin >> valor && valor >= minimo && valor <= maximo) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }

        cout << "Valor invalido. Tente novamente.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void mostrarOpcoesDias() {
    cout << "\nDias da semana:\n";
    for (int i = 0; i < 7; i++)
        cout << i + 1 << " - " << DIAS[i] << '\n';
}

void mostrarOpcoesTurnos() {
    cout << "\nTurnos:\n"
         << "1 - Manha (06:00 - 12:00)\n"
         << "2 - Tarde (12:00 - 18:00)\n"
         << "3 - Noite (18:00 - 00:00)\n";
}

void cadastrarFuncionarios(vector<Funcionario>& funcionarios) {
    int quantidade = lerInteiro(
        "Quantidade de funcionarios: ", 1, 100
    );

    for (int i = 0; i < quantidade; i++) {
        Funcionario f;

        cout << "\n========== FUNCIONARIO " << i + 1 << " ==========\n";
        cout << "Nome: ";
        getline(cin, f.nome);

        while (f.nome.empty()) {
            cout << "O nome nao pode ficar vazio. Digite novamente: ";
            getline(cin, f.nome);
        }

        mostrarOpcoesDias();
        int qtdDias = lerInteiro(
            "Quantos dias da semana este funcionario pode trabalhar? ", 1, 7
        );

        for (int j = 0; j < qtdDias; j++) {
            int dia = lerInteiro("Escolha o numero do dia: ", 1, 7) - 1;

            bool repetido = false;
            for (int escolhido : f.diasDisponiveis)
                if (escolhido == dia) repetido = true;

            if (repetido) {
                cout << "Esse dia ja foi escolhido. Escolha outro.\n";
                j--;
            } else {
                f.diasDisponiveis.push_back(dia);
            }
        }

        mostrarOpcoesTurnos();
        int qtdTurnos = lerInteiro(
            "Quantos turnos este funcionario pode trabalhar? ", 1, 3
        );

        for (int j = 0; j < qtdTurnos; j++) {
            int turno = lerInteiro("Escolha o numero do turno: ", 1, 3) - 1;

            bool repetido = false;
            for (int escolhido : f.turnosDisponiveis)
                if (escolhido == turno) repetido = true;

            if (repetido) {
                cout << "Esse turno ja foi escolhido. Escolha outro.\n";
                j--;
            } else {
                f.turnosDisponiveis.push_back(turno);
            }
        }

        mostrarOpcoesTurnos();
        f.turnoPreferido = lerInteiro(
            "Qual e o turno preferido deste funcionario? ", 1, 3
        ) - 1;

        funcionarios.push_back(f);
    }
}

// O C++ transforma os dados digitados em fatos que o Prolog consegue consultar.

bool gerarArquivoDeFatos(const vector<Funcionario>& funcionarios) {
    ofstream arquivo("dados_funcionarios.pl");

    if (!arquivo.is_open()) {
        cerr << "Erro: nao foi possivel criar dados_funcionarios.pl\n";
        return false;
    }

    arquivo << "% Arquivo gerado automaticamente pelo programa C++.\n";

    // Primeiro: grava todos os funcionarios.
    for (size_t i = 0; i < funcionarios.size(); i++) {
        arquivo << "funcionario(funcionario" << i + 1 << ").\n";
    }

    // Segundo: grava todos os nomes.
    for (size_t i = 0; i < funcionarios.size(); i++) {
        const Funcionario& f = funcionarios[i];

        arquivo << "nome_funcionario(funcionario" << i + 1 << ", \""
                << escaparStringProlog(f.nome) << "\").\n";
    }

    // Terceiro: grava todas as preferencias.
    for (size_t i = 0; i < funcionarios.size(); i++) {
        const Funcionario& f = funcionarios[i];

        arquivo << "preferencia(funcionario" << i + 1 << ", "
                << TURNOS[f.turnoPreferido] << ").\n";
    }

    // Quarto: grava todas as disponibilidades.
    for (size_t i = 0; i < funcionarios.size(); i++) {
        const Funcionario& f = funcionarios[i];

        for (int dia : f.diasDisponiveis) {
            for (int turno : f.turnosDisponiveis) {
                arquivo << "disponivel(funcionario" << i + 1 << ", "
                        << DIAS[dia] << ", "
                        << TURNOS[turno] << ").\n";
            }
        }
    }

    arquivo.close();
    return true;
}


bool executarProlog() {
    // Carrega a base de conhecimento com os fatos gerados pelo C++.
    term_t consulta = PL_new_term_ref();

    if (!PL_chars_to_term("consult('organizador.pl').", consulta)) {
        cerr << "Erro ao interpretar a consulta de carregamento.\n";
        return false;
    }

    if (!PL_call(consulta, NULL)) {
        cerr << "Erro ao carregar organizador.pl.\n";
        return false;
    }

    // Executa o predicado que procura uma escala usando as regras Prolog.
    term_t objetivo = PL_new_term_ref();

    if (!PL_chars_to_term("gerar_escala.", objetivo)) {
        cerr << "Erro ao interpretar o objetivo Prolog.\n";
        return false;
    }

    return PL_call(objetivo, NULL);
}

int main(int argc, char* argv[]) {
    cout << "=========================================\n";
    cout << "       ORGANIZADOR DE ESCALAS\n";
    cout << "=========================================\n";

    vector<Funcionario> funcionarios;
    cadastrarFuncionarios(funcionarios);

    if (!gerarArquivoDeFatos(funcionarios))
        return 1;

    cout << "\nDados cadastrados. Inicializando o Prolog...\n";

    // Inicializa o mecanismo SWI-Prolog dentro da aplicacao C++.
    char nomePrograma[] = "organizador_escalas";
    char opcaoSilenciosa[] = "-q";
    char* argumentos[] = {nomePrograma, opcaoSilenciosa};

    if (!PL_initialise(2, argumentos)) {
        cerr << "Nao foi possivel inicializar o SWI-Prolog.\n";
        return 1;
    }

    bool sucesso = executarProlog();

    if (!sucesso) {
        cout << "\nNao foi encontrada uma escala que respeite todas as regras.\n";
        cout << "Verifique se ha funcionarios suficientes e disponibilidade "
             << "para todos os turnos.\n";
    }

    PL_cleanup(0);
    return sucesso ? 0 : 0;
}
