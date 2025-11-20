#include "../models/colaborador.h"
#include "../models/funcoesData.h"
#include "../view/cor.h"
#include <iostream>
#include <algorithm> //Para usar std::find
#include <limits> 
#include <vector>

//Funçoes auxiliares de validação e Busca
int encontrarColaborador(const SistemaRH &sistema, const std::string &nome) {
    for (size_t i = 0; i < sistema.size(); ++i) 
    {
        if (sistema[i].nome == nome) 
        { 
            return i; 
        }
    }
    return -1;
}
// Validar data, verificando o requisito de Fim de Semana
bool validarDataControl(int dia, int mes, int ano, bool ignorarFimDeSemana) {
    
    //Validar Dia, Mês, Ano e Bissexto
    if (!validarDiaMesAno(dia, mes, ano)) { //Função do funcoesData.cpp
        std::cout << VERMELHO << "ERRO" << RESET << ": Data invalida (" << dia << "/" << mes << "/" << ano << "). Verifique o dia ou ano bissexto.\n\n";
        return false;
    }

    //Validação Fim de Semana
    if (ignorarFimDeSemana) { 
        int dia_da_semana = diaSemana(dia, mes, ano);
        if (dia_da_semana == 0 || dia_da_semana == 6) { // 0=Dom, 6=Sáb
            std::cout << VERMELHO << "ERRO" << RESET << ": Impossivel marcar ao Fim de Semana.\n\n";
            return false;
        }
    }
    return true;
}

//Funcionalidades
//Adicionar Colaborador
void adicionarColaborador(SistemaRH &sistema) {
    
    //gera id
    int novo_id = sistema.empty() ? 1 : sistema.back().id + 1;

    //nome
    std::string nome;
    std::cout << "Nome do colaborador: ";
    std::cin.ignore();
    std::getline(std::cin, nome);

    // Evita duplicados
    if (encontrarColaborador(sistema, nome) != -1) { 
        std::cout << VERMELHO << "ERRO" << RESET << ": Colaborador '" << nome << "' ja existe.\n\n";
        return;
    }

    //depart.
    std::string departamento;
    std::cout << "Departamento do colaborador: ";
    std::cin.ignore(); //std::numeric_limits<std::streamsize>::max(), '\n'
    std::getline(std::cin, departamento);

    sistema.emplace_back(novo_id, nome, departamento);

    std::cout << VERDE << "Colaborador adicionado com sucesso!\n\n" << RESET;
}

//Marcar e Desmarcar férias ou faltas
void marcarDesmarcar(SistemaRH &sistema, const std::string &nome, int dia, int mes, int ano, int acao, bool isFerias) 
{
    int ind = encontrarColaborador(sistema, nome);
    if (ind == -1) 
    { 
        std::cout << VERMELHO << "ERRO" << RESET << ": Colaborador nao encontrado.\n\n"; 
        return; 
    }
    //Valida data e verifica se não é fim de semana
    if (!validarDataControl(dia, mes, ano, true)) 
    { 
        return; 
    }

    Colaborador &colab = sistema[ind]; //Cria referência para o objeto Colaborador o que permite modificar os dados do colaborador
    MapaMarcacoes &mapa = isFerias ? colab.ferias : colab.faltas; // Usa operador ternário para selecionar qual mapa de marcações (ferias ou faltas)
    MapaMarcacoes &outroMapa = isFerias ? colab.faltas : colab.ferias; //Regra de validação que impede marcar Férias E Faltas no mesmo dia criando um mapa de marcações oposto
    MarcacoesMes &diasMes = mapa[mes - 1]; //Lista da categoria que o utilizador quer marcar
    MarcacoesMes &outrosDiasMes = outroMapa[mes - 1]; //Consultada para verificar se o dia já está marcado na categoria oposta.

    auto it = std::find(diasMes.begin(), diasMes.end(), dia); //Procura o dia no vetor de marcaçoes
    
    // Marcar
    if (acao == 1) 
    {
        //Impossível marcar Férias E Faltas no mesmo dia
        if (std::find(outrosDiasMes.begin(), outrosDiasMes.end(), dia) != outrosDiasMes.end()) 
        {
             std::cout << VERMELHO << "ERRO" << RESET << ": O dia ja se encontra marcado como " << (isFerias ? "Falta (X)" : "Ferias (F)") << ".\n\n";
             return;
        }
        if (it == diasMes.end())
        { 
            diasMes.push_back(dia); std::cout << VERMELHO << "ERRO" << RESET << ": Marcacao efetuada.\n\n"; 
        }
        else 
        { 
            std::cout << VERMELHO << "ERRO" << RESET << ": Marcacao ja efetuada.\n\n"; 
        }

    } else if (acao == 2) 
    { // Desmarcar
        if (it != diasMes.end())
        { 
            diasMes.erase(it); std::cout << VERDE << "Desmarcacao efetuada.\n\n" << RESET; 
        }
        else 
        { 
            std::cout << "Sem marcacao para desmarcar.\n\n"; 
        }
    }
}

//Guardar dados 
void guardarDados(const SistemaRH &sistema) {
    std::ofstream ofs(FICHEIRO_DADOS);
    if (!ofs.is_open()) 
    { 
        std::cout << VERMELHO << "ERRO" << RESET << ": Falha ao abrir ficheiro para guardar dados.\n"; 
        return; 
    }
    
    for (const auto &colab : sistema) {
        std::string nome_cifrado = encriptar(colab.nome, CHAVE_CIFRA); //cifra antes de guardar
        ofs << nome_cifrado << ";F"; //F= dados de ferias
        for (int m = 0; m < 12; ++m) {
            for (int dia : colab.ferias[m]) ofs << "," << m + 1 << "-" << dia;
        }
        ofs << ";X"; //X= dados de faltas
        for (int m = 0; m < 12; ++m) {
            for (int dia : colab.faltas[m]) ofs << "," << m + 1 << "-" << dia;
        }
        ofs << "\n";
    }
    ofs.close();

    std::cout << VERDE << "Dados guardados com sucesso em '" << FICHEIRO_DADOS << "'.\n" << RESET;
    std::cout << AMARELO << "Saiu do programa\n\n" << RESET;
}

//Carregar dados - lê o ficheiro de armazenamento
void carregarDados(SistemaRH &sistema) {
    std::ifstream ifs(FICHEIRO_DADOS);
    if (!ifs.is_open()) 
    { 
        std::cout << "Aviso: Ficheiro de dados nao encontrado.\n"; 
        return; 
    }
    
    sistema.clear();
    std::string linha;

    while (std::getline(ifs, linha)) 
    {
        std::stringstream ss(linha);
        std::string segmento;
        std::vector<std::string> segmentos;
        while (std::getline(ss, segmento, ';')) segmentos.push_back(segmento); //Lê cada linha, divide-a pelo delimitador ";"

        if (segmentos.size() < 3) continue;

        std::string nome = desencriptar(segmentos[0], CHAVE_CIFRA); // Desencriptar nome
        sistema.emplace_back(0, nome, "Não Atribuido");
        Colaborador &colab = sistema.back();

        //função recebe a string de dados e referência ao MapaMarcacoes (mapa de ferias ou faltas)
        auto processar_marcacoes = [&](const std::string &data, MapaMarcacoes &mapa) {
            std::stringstream ds(data);
            std::string item;
            std::getline(ds, item, ','); 
            while (std::getline(ds, item, ',')) {
                size_t pos = item.find('-');
                if (pos == std::string::npos) continue;
                try {
                    int mes = std::stoi(item.substr(0, pos));
                    int dia = std::stoi(item.substr(pos + 1));
                    if (mes >= 1 && mes <= 12) mapa[mes - 1].push_back(dia);
                } catch (...) {}
            }
        };

        if (segmentos[1].size() > 1 && segmentos[1][0] == 'F') 
        processar_marcacoes(segmentos[1], colab.ferias);

        if (segmentos[2].size() > 1 && segmentos[2][0] == 'X') 
        processar_marcacoes(segmentos[2], colab.faltas);
    }
    ifs.close();
}

//mostrar calendário
void mostrarCalendario(const Colaborador &colaborador, int mes, int ano) {
    
    if (!validarDiaMesAno(1, mes, ano)) { 
        std::cerr << VERMELHO << "ERRO" << RESET << ": Mes ou ano invalido para visualizacao.\n";
        return;
    }
    
    std::cout << "\nCalendario de " << nomeMes(mes) << "\n";
    std::cout << "Dom Seg Ter Qua Qui Sex Sab\n";

    int max_dias = diasNoMes(mes, ano);
    int dia_inicial = diaSemana(1, mes, ano);

    for (int i = 0; i < dia_inicial; ++i) 
    { 
        std::cout << "    "; 
    }

    const MarcacoesMes &ferias = colaborador.ferias[mes - 1];
    const MarcacoesMes &faltas = colaborador.faltas[mes - 1];

    for (int dia = 1; dia <= max_dias; ++dia) 
    {
        char codigo = ' ';

        //Férias(F)
        if (std::find(ferias.begin(), ferias.end(), dia) != ferias.end()) 
        { 
            codigo = 'F'; 
        } 
        // Faltas (X)
        else if (std::find(faltas.begin(), faltas.end(), dia) != faltas.end()) 
        { 
            codigo = 'X'; 
        } 
        // Fim de Semana
        else 
        { 
            if (diaSemana(dia, mes, ano) == 0 || diaSemana(dia, mes, ano) == 6) { codigo = '#'; } 
        }

        std::cout << (dia < 10 ? " " : "") << dia;
        std::cout << codigo;
        
        if (diaSemana(dia, mes, ano) == 6) { std::cout << "\n"; } else { std::cout << " "; }
    }
    
    std::cout << AMARELO << "\nLegenda: F=Ferias, X=Faltas, #=Fim-de-Semana\n\n" << RESET;
}

//Relatorio Mensal
void relatorioMensal(const SistemaRH &sistema, int mes, int ano){
    std::cout << "Introduza o mes: ";
    std::cin >> mes;

    if (mes < 1 || mes > 12) {
        std::cout << "ERRO: Dado invalido, tente novamente.\n";
        return;
    }

    std::cout << "Introduza o ano: ";
    std::cin >> ano;

    std::cout << "\n--- Relatorio Mensal (" << nomeMes(mes) << " de " << ano << ") ---\n\n";

    for (const auto &colab : sistema){
        size_t total_ferias = colab.ferias[mes - 1].size();
        size_t total_faltas = colab.faltas[mes - 1].size();

        std::cout << colab.nome << " (ID: " << colab.id << ") [" << colab.departamento << "]: \n";
        std::cout << "Ferias(F) = " << total_ferias << "dias \n";
        std::cout << "Faltas(X) = " << total_faltas << "dias \n\n";
    }
}


void procurarColaboradorNome(const SistemaRH &sistema){

    if (sistema.empty()) {
        std::cout << "Nenhum colaborador registado.\n";
        return;
    }

    std::string nome;
    std::cout << "Introduza o nome que pretende procurar: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, nome);

    int ind = encontrarColaborador(sistema, nome);

    if (ind != -1){
        // Colaborador encontrado
        const Colaborador &colab_encontrado = sistema[ind];
        
        std::cout << "ID: " << colab_encontrado.id << "\n";
        std::cout << "Nome: " << colab_encontrado.nome << "\n";
        std::cout << "Departamento: " << colab_encontrado.departamento;

        // Mostra calendário (Usei uma data de referencia)
        const int mes_atual = 11;
        const int ano_atual = 2025;
        
        mostrarCalendario(colab_encontrado, mes_atual, ano_atual);
    
    }else {
        std::cout << "Colaborador " << nome << "' nao encontrado no sistema.\n";
    }
}
int encontrarColaboradorID(const SistemaRH &sistema, int id) {
    for (size_t i = 0; i < sistema.size(); ++i) 
    {
        if (sistema[i].id == id) 
        { 
            return i; 
        }
    }
    return -1;
}
void procurarColaboradorID(const SistemaRH &sistema){

    if (sistema.empty()) {
        std::cout << "Nenhum colaborador registado.\n";
        return;
    }

    int id;
    std::cout << "Introduza o ID que pretende procurar: ";

    if(!(std::cin >> id)){
        std::cout << "ERRO: ID invalido, introduza apenas numeros.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    //std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    int ind = encontrarColaboradorID(sistema, id);

    if (ind != -1){
        // Colaborador encontrado
        const Colaborador &colab_encontrado = sistema[ind];
        
        std::cout << "ID: " << colab_encontrado.id << "\n";
        std::cout << "Nome: " << colab_encontrado.nome << "\n";
        std::cout << "Departamento: " << colab_encontrado.departamento << "\n";

        // Mostra calendário (Usei uma data de referencia)
        const int mes_atual = 11;
        const int ano_atual = 2025;
        
        mostrarCalendario(colab_encontrado, mes_atual, ano_atual);
    
    }else {
        std::cout << "Colaborador " << id << " nao encontrado no sistema.\n";
    }
}

