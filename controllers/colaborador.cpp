#include "../models/colaborador.h"
#include "../models/funcoesData.h"
#include "../view/cor.h"
#include <iostream>
#include <algorithm> //Para usar std::find
#include <limits> 
#include <vector>
#include <map>
#include <cstdlib>

void pressionarEnter() {
    std::cout << "\nPressione Enter para continuar...";
    system("pause > nul");
    system("cls");
}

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

// Validar data, verificando o requisito de Fim de Semana
bool validarDataControl(int dia, int mes, int ano, bool ignorarFimDeSemana) {
    
    //Validar Dia, Mês, Ano e Bissexto
    if (!validarDiaMesAno(dia, mes, ano)) { //Função do funcoesData.cpp
        std::cout << VERMELHO << "Data invalida (" << dia << "/" << mes << "/" << ano << "). Verifique o dia ou ano bissexto.\n\n" << RESET;
        return false;
    }

    //Validação Fim de Semana
    if (ignorarFimDeSemana) { 
        int dia_da_semana = diaSemana(dia, mes, ano);
        if (dia_da_semana == 0 || dia_da_semana == 6) { // 0=Dom, 6=Sáb
            std::cout << VERMELHO << "Impossivel marcar ao Fim de Semana.\n\n" << RESET;
            return false;
        }
    }
    return true;
}

//Funcionalidades
//Adicionar Colaborador
void adicionarColaborador(SistemaRH &sistema) {
    system("cls");
    std::cout << AMARELO << "Calendario -----\n\n" << RESET;

    //gera id
    int novo_id = sistema.empty() ? 1 : sistema.back().id + 1;

    //nome
    std::string nome;
    std::cout << "Nome do colaborador: ";
    std::cin.ignore();
    std::getline(std::cin, nome);

    // Evita duplicados
    if (encontrarColaborador(sistema, nome) != -1) { 
        std::cout << VERMELHO << "Colaborador " << nome << " existente.\n\n" << RESET;
        pressionarEnter();
        return;
    }

    //depart.
    std::string departamento;
    std::cout << "Departamento do colaborador: ";
    std::getline(std::cin, departamento); 


    sistema.emplace_back(novo_id, nome, departamento);

    std::cout << VERDE << "\nColaborador adicionado com sucesso!\n\n" << RESET;
    pressionarEnter();
}

void listarColaboradores(const SistemaRH &sistema) {
    system("cls");
    std::cout << AMARELO << "Lista de Colaboradores -----\n\n" << RESET;
    
    if (sistema.empty()) {
        std::cout << AMARELO << "Nenhum colaborador registado.\n" << RESET;
        pressionarEnter();
        return;
    }

    for (size_t i = 0; i < sistema.size(); ++i) {
        std::cout << "ID." << sistema[i].id << "\nNome." << sistema[i].nome <<"\n\n"; 
    }
    pressionarEnter();
}

//Marcar e Desmarcar férias ou faltas
void marcarDesmarcarFerias(SistemaRH &sistema, int dia, int mes, int ano) 
{
    system("cls");
    std::cout << AMARELO << "Marcar/Desmarcar Ferias ou Faltas\n" << RESET;

    std::string nome;
    std::cout << "Nome do colaborador: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //Limpa o buffer
    std::getline(std::cin, nome);

    int tipo_marcacao; // 1 Ferias, 2 Faltas

    std::cout << "Pretende Ferias(1), Faltas(2): "; 

    if (!(std::cin >> tipo_marcacao) || (tipo_marcacao < 1 || tipo_marcacao > 2)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << VERMELHO << "Tipo de marcacao invalida.\n" << RESET;
        pressionarEnter();
        return;
    }

    int acao;

    std::cout << "Pretende Marcar(1), Desmarcar(2): "; 

    if (!(std::cin >> acao) || (acao < 1 || acao > 2)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << VERMELHO << "Tipo de marcacao invalida.\n" << RESET;
        pressionarEnter();
        return;
    }
     
    std::cout << "Dia: "; 
    std::cin >> dia;
    std::cout << "Mes: "; 
    std::cin >> mes;
    std::cout << "Ano: "; 
    std::cin >> ano;

    int ind = encontrarColaborador(sistema, nome);

    if (ind == -1) 
    { 
        std::cout << VERMELHO << "Colaborador nao encontrado.\n" << RESET; 
        pressionarEnter(); 
        return; 
    }
    //Valida data e verifica se não é fim de semana
    if (!validarDataControl(dia, mes, ano, true)) 
    { 
        pressionarEnter(); 
        return; 
    }

    bool isFerias = (tipo_marcacao == 1);

    Colaborador &colab = sistema[ind]; //Cria referência para o objeto Colaborador o que permite modificar os dados do colaborador
    MapaMarcacoes &mapa = isFerias ? colab.ferias : colab.faltas; // Usa operador ternário para selecionar qual mapa de marcações (ferias ou faltas)
    MapaMarcacoes &outroMapa = isFerias ? colab.faltas : colab.ferias; //Regra de validação que impede marcar Férias E Faltas no mesmo dia criando um mapa de marcações oposto
    MarcacoesMes &diasMes = mapa[mes - 1]; //Lista da categoria que o utilizador quer marcar
    MarcacoesMes &outrosDiasMes = outroMapa[mes - 1]; //Verificar se o dia já está marcado na categoria oposta.

    auto it = std::find(diasMes.begin(), diasMes.end(), dia); //Procura o dia no vetor de marcaçoes
    

    // aviso de conflito só precisa ser verificado se a Ação MARCAR e o Tipo for FÉRIAS true
    if(acao == 1 && isFerias == true){

        for(const auto &colega : sistema){

            //ignora o si mesmo
            if(colab.nome == nome) continue;

            //Verificação dentro do departamento
            if(colega.departamento == colab.departamento){
                
                //Verificar se o dia já está marcado por algum colega
                if(std::find(colega.ferias[mes - 1].begin(), colega.ferias[mes - 1].end(), dia) != colega.ferias[mes - 1].end()){

                    std::cout << VERMELHO << "\nConflito de ferias ! O colaborador " << colega.nome << " (" << colega.departamento << ") já marcou o dia " << dia << ".\n" << RESET;
                }
            }
        }
    }

    // Marcar
    if (acao == 1) 
    {
        //Impossível marcar Férias E Faltas no mesmo dia
        if (std::find(outrosDiasMes.begin(), outrosDiasMes.end(), dia) != outrosDiasMes.end()) 
        {
             std::cout << VERMELHO << "O dia ja se encontra marcado como " << (isFerias ? "Falta (X)" : "Ferias (F)") << ".\n\n" << RESET;
             pressionarEnter();
             return;
        }
        else if (std::find(outrosDiasMes.begin(), outrosDiasMes.end(), dia) != outrosDiasMes.end())
        {

        }

        if (it == diasMes.end())
        { 
            diasMes.push_back(dia); std::cout << VERDE << "Marcacao efetuada.\n" << RESET; 
        }
        else 
        { 
            std::cout << AMARELO << "Marcacao ja efetuada.\n\n" << RESET; 
        }


    } else if (acao == 2) 
    { // Desmarcar
        if (it != diasMes.end())
        { 
            diasMes.erase(it); std::cout << VERDE << "Desmarcacao efetuada.\n\n" << RESET; 
        }
        else 
        { 
            std::cout << AMARELO << "Sem marcacao para desmarcar.\n\n" << RESET; 
        }
    }
    pressionarEnter();
}

//Guardar dados 
void guardarDados(const SistemaRH &sistema) {
    std::ofstream ofs(FICHEIRO_DADOS);
    if (!ofs.is_open()) 
    { 
        std::cout << VERMELHO << "Falha ao abrir ficheiro para guardar dados.\n" << RESET; 
        pressionarEnter(); 
        return; 
    }
    
    for (const auto &colab : sistema) {
        std::string nome_cifrado = encriptar(colab.nome, CHAVE_CIFRA); //cifra antes de guardar
        
        ofs << colab.id << ";" << nome_cifrado << ";F"; //F= dados de ferias
        for (int m = 0; m < 12; ++m) {
            for (int dia : colab.ferias[m]) ofs << "," << m + 1 << "-" << dia;
        }
        ofs << ";X"; //X= dados de faltas
        for (int m = 0; m < 12; ++m) {
            for (int dia : colab.faltas[m]) ofs << "," << m + 1 << "-" << dia;
        }
        ofs << ";" << colab.departamento << "\n";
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
        std::cout << VERMELHO << "Ficheiro de dados nao encontrado.\n" << RESET; 
        pressionarEnter(); 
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

        // 5 segmentos
        if (segmentos.size() < 5) continue;

        try{
            int id_lido = std::stoi(segmentos[0]); // ID está no Segmento 0
            std::string nome_cifrado = segmentos[1]; // Nome Cifrado está no Segmento 1
            std::string depto_lido = segmentos[4]; // Departamento está no Segmento 4 (ÚLTIMO)

            std::string nome = desencriptar(nome_cifrado, CHAVE_CIFRA); // Desencriptar nome
            
            sistema.emplace_back(id_lido, nome, depto_lido);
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

            if (segmentos[2].size() > 1 && segmentos[2][0] == 'F') 
            processar_marcacoes(segmentos[2], colab.ferias);

            if (segmentos[3].size() > 1 && segmentos[3][0] == 'X') 
            processar_marcacoes(segmentos[3], colab.faltas);

        }
        catch (const std::exception& e) {
            std::cout << VERMELHO << "Linha de dados corrompida.\n" << RESET;
            continue;
        }
    }
    ifs.close();
}

//calendário
void mostrarCalendario(const Colaborador &colaborador, int mes, int ano) {

    if (!validarDiaMesAno(1, mes, ano)) { 
        std::cerr << VERMELHO << "Mes ou ano invalido para visualizacao.\n" << RESET;
        pressionarEnter();
        return;
    }
    system("cls");
    std::cout << AMARELO << "\nCalendario de " << nomeMes(mes) << " de " << colaborador.nome << " -----\n" << RESET;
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
    system("cls");
    std::cout << AMARELO << "\nRelatorio Mensal ----\n\n" << RESET;
    std::cout << "Introduza o mes: ";
    std::cin >> mes;

    if (mes < 1 || mes > 12) {
        std::cout << VERMELHO << "Dado invalido.\n" << RESET;
        pressionarEnter();
        return;
    }

    std::cout << "Introduza o ano: ";
    std::cin >> ano;
    system("cls");
    std::cout << AMARELO << "\nRelatorio Mensal (" << nomeMes(mes) << " de " << ano << ") -----\n\n" << RESET;

    for (const auto &colab : sistema){
        size_t total_ferias = colab.ferias[mes - 1].size();
        size_t total_faltas = colab.faltas[mes - 1].size();

        std::cout << colab.nome << " (ID: " << colab.id << ") [" << colab.departamento << "]: \n";
        std::cout << "Ferias(F) = " << total_ferias << "dias \n";
        std::cout << "Faltas(X) = " << total_faltas << "dias \n\n";
    }
    pressionarEnter();
}

//Procurar colaborador por nome
void procurarColaboradorNome(const SistemaRH &sistema){

    if (sistema.empty()) {
        std::cout << AMARELO << "Nenhum colaborador registado.\n" << RESET;
        pressionarEnter();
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
        std::cout << VERMELHO << "Colaborador '" << nome << "' nao encontrado no sistema.\n" << RESET;
    }
    pressionarEnter();
}

void procurarColaboradorID(const SistemaRH &sistema){

    if (sistema.empty()) {
        std::cout << AMARELO << "Nenhum colaborador registado.\n" << RESET;
        pressionarEnter();
        return;
    }

    int id;
    std::cout << "Introduza o ID que pretende procurar: ";

    if(!(std::cin >> id)){
        std::cout << VERMELHO << "ID invalido\n" << RESET;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        pressionarEnter();
        return;
    }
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
        std::cout << AMARELO << "Colaborador " << id << " nao encontrado no sistema.\n" << RESET;
    }
    pressionarEnter();
}

//Gerir cursos de um colaborador
void listarCursos(const std::vector<Curso> &listar_cursos) {
    system("cls");
    std::cout << AMARELO << "\nLista de Cursos ---\n" << RESET;

    if (listar_cursos.empty()) {
        system("cls");
        std::cout << AMARELO << "\nNao existem cursos registados.\n" << RESET;
        pressionarEnter();
        return;
    }
    
    system("cls");
    std::cout << AMARELO << "\nLista de Cursos -----\n" << RESET;
    for (size_t i = 0; i < listar_cursos.size(); ++i) {
        std::cout << i + 1 << " | " 
                  << listar_cursos[i].data_conclusao << " | " 
                  << listar_cursos[i].nome_curso << "\n";
    }
}
void gerirCursos(SistemaRH &sistema){ 
    system("cls");
    std::cout << AMARELO << "\nGestao de Cursos -----\n" << RESET;
    
    std::string nome = "";
    int id = 0;
    int ind = -1; 
    int opcao; 
    
    std::cout << "Pretende procurar o colaborador por nome (1), ou por ID (2)? ";
    if (!(std::cin >> opcao) || (opcao < 1 || opcao > 2)) {
        std::cout << VERMELHO << "Opcao de busca invalida.\n" << RESET;
        pressionarEnter();
        return;
    }
    
    // Buscar por nome
    if (opcao == 1) { 
        std::cout << "Introduza o nome do colaborador: ";
        std::cin.ignore();
        std::getline(std::cin, nome);
        ind = encontrarColaborador(sistema, nome); //encontrarColaborador por nome
    } 
    // Buscar por ID
    else { 
        std::cout << "Introduza o ID do colaborador: ";
        if (!(std::cin >> id)) {
            std::cin.clear(); std::cin.ignore();
            std::cout << VERMELHO << "ID invalido.\n" << RESET;
            pressionarEnter();
            return;
        }
        ind = encontrarColaboradorID(sistema, id); // encontrarColaboradorID por ID
    }
    
    if (ind == -1) {
        std::cout << VERMELHO << "Colaborador nao encontrado.\n" << RESET;
        pressionarEnter();
        return;
    }
    
    //Referencia pretendida (Colaborador e Lista de Notas)
    Colaborador &colab = sistema[ind];
    std::vector<Curso> &listar_cursos = colab.cursos;

    int tarefa; 
    std::cout << "(1) Adicionar curso \n(2) Editar dados do curso \n(3) Remover curso \n(4) Listar cursos\n(0) Voltar ao menu principal\n";
    std::cout << "\nDefina o que pretende fazer: ";
    if (!(std::cin >> tarefa)) {
        std::cout << VERMELHO << "Opcao invalida.\n" << RESET;
        std::cin.clear(); std::cin.ignore();
        pressionarEnter();
        return;
    }

    switch (tarefa) { 
        //add curso
        case 1: { 
            std::string curso;
            std::cout << "Introduza o novo curso: ";
            std::cin.ignore();
            std::getline(std::cin, curso);
            
            // Adiciona o curso com data  
            listar_cursos.push_back({curso, "2025-11-22"}); 
            std::cout << VERDE << "Curso adicionado com sucesso!\n" << RESET;
            break;
        }
        
        //editar curso
        case 2: { 
            listarCursos(listar_cursos);
            if (listar_cursos.empty()) 
            break; 
            
            int ind_editar;
            std::cout << "Introduza o ID do curso que pretende editar: ";
            if (!(std::cin >> ind_editar) || ind_editar < 1 || ind_editar > listar_cursos.size()) {
                std::cout << VERMELHO << "ID do curso invalido.\n" << RESET; 
                break;
            }
            
            std::string novo_curso;
            std::cout << "Introduza os novos dados do curso: ";
            std::cin.ignore();
            std::getline(std::cin, novo_curso);
            
            // Edição: O índice real do vetor é ind_editar - 1
            listar_cursos[ind_editar - 1].nome_curso = novo_curso;
            listar_cursos[ind_editar - 1].data_conclusao = "2025-11-22 (Editado)";
            std::cout << VERDE << "Curso editado com sucesso!\n" << RESET;
            break;
        }
        
        //Remover curso
        case 3: { 
            listarCursos(listar_cursos);
            if (listar_cursos.empty()) 
            break;
            
            int ind_remover;
            std::cout << "Introduza o ID do curso que pretende remover: ";
            if (!(std::cin >> ind_remover) || ind_remover < 1 || ind_remover > listar_cursos.size()) {
                std::cout << VERMELHO << "ID do curso invalido.\n" << RESET; 
                break;
            }
            
            //Remoção
            listar_cursos.erase(listar_cursos.begin() + (ind_remover - 1));
            std::cout << VERDE << "Curso removido com sucesso!\n" << RESET;
            break;
        }

        //Listar cursos
        case 4: 
            listarCursos(listar_cursos);
            break;
        
        case 0: // Voltar
            break;
            
        default:
            std::cout << VERMELHO << "Opcao invalida.\n" << RESET;
            break;
    } 
    pressionarEnter();
}

//Gerir notas de um colaborador
void listarNotas(const std::vector<Nota> &lista_notas) {
    if (lista_notas.empty()) {
        std::cout << AMARELO << "\nNao existem notas registadas.\n" << RESET;
        pressionarEnter();
        return;
    }
    
    std::cout << AMARELO << "\nLista de Notas ---\n" << RESET;
    for (size_t i = 0; i < lista_notas.size(); ++i) {
        std::cout << i + 1 << " | " << lista_notas[i].data << " | " << lista_notas[i].texto << "\n";
    }
}
void gerirNotas(SistemaRH &sistema){ 
    
    std::string nome = "";
    int id = 0;
    int ind = -1; 
    int opcao; 
    
    std::cout << AMARELO <<"\nGestao de Notas ---\n" << RESET;
    std::cout << "Pretende procurar o colaborador por nome (1), ou por ID (2)? ";
    if (!(std::cin >> opcao) || (opcao < 1 || opcao > 2)) {
        std::cout << VERMELHO << "Opcao de busca invalida.\n" << RESET;
        pressionarEnter();
        return;
    }
    
    //Busca por nome
    if (opcao == 1) { 
        std::cout << "Introduza o nome do colaborador: ";
        std::cin.ignore();
        std::getline(std::cin, nome);
        ind = encontrarColaborador(sistema, nome); // Assume encontrarColaborador por nome
    } 
    // Buscar por id
    else {
        std::cout << "Introduza o ID do colaborador: ";
        if (!(std::cin >> id)) {
            std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << VERMELHO << "ID inválido.\n" << RESET;
            pressionarEnter();
            return;
        }
        ind = encontrarColaboradorID(sistema, id); // Assume encontrarColaboradorID por ID
    }
    
    if (ind == -1) {
        std::cout << VERMELHO << "Colaborador nao encontrado.\n" << RESET;
        pressionarEnter();
        return;
    }
    
    //Referencias pretendidas (Colaborador e Lista de Notas)
    Colaborador &colab = sistema[ind]; // REFERÊNCIA para MODIFICAÇÃO
    std::vector<Nota> &lista_notas = colab.notas;
    
    std::cout << AMARELO << "\nNotas do colaborador " << colab.nome << " ---\n" << RESET;

    int tarefa; 
    std::cout << "(1) Adicionar nota \n(2) Editar nota \n(3) Remover nota \n(4) Listar notas\n(0) Voltar ao menu principal\n";
    std::cout << "\nDefina o que pretende fazer: ";
    if (!(std::cin >> tarefa)) {
        std::cerr << VERMELHO << "Opcao invalida.\n" << RESET;
        std::cin.clear(); std::cin.ignore();
        pressionarEnter();
        return;
    }

    switch (tarefa) { 
        //add nota
        case 1: {
            std::string nota;
            std::cout << "Introduza o texto da nova nota: ";
            std::cin.ignore();
            std::getline(std::cin, nota);
            
            //Adiciona a nota com data 
            lista_notas.push_back({nota, "2025-11-25"}); 
            std::cout << VERDE << "Nota adicionada com sucesso!\n" << RESET;
            break;
        }

        //editar nota
        case 2: { 
            listarNotas(lista_notas);
            if (lista_notas.empty()) 
            break; 
            
            int ind_editar;
            std::cout << "Introduza o ID da nota que pretende editar: ";
            if (!(std::cin >> ind_editar) || ind_editar < 1 || ind_editar > lista_notas.size()) {
                std::cout << VERMELHO << "ID da nota invalido.\n" << RESET; 
                break;
            }
            
            std::string nova_nota;
            std::cout << "Introduza a nova nota: ";
            std::cin.ignore();
            std::getline(std::cin, nova_nota);
            
            // Edição: O índice real do vetor é ind_editar - 1
            lista_notas[ind_editar - 1].texto = nova_nota;
            lista_notas[ind_editar - 1].data = "2025-11-25 (Editado)"; // Atualiza data
            std::cout << VERDE << "Nota editada com sucesso!\n" << RESET;
            break;
        }
        
        //Remover nota
        case 3: { 
            listarNotas(lista_notas);
            if (lista_notas.empty()) 
            break;
            
            int ind_remover;
            std::cout << "Introduza o ID da nota que pretende remover: ";
            if (!(std::cin >> ind_remover) || ind_remover < 1 || ind_remover > lista_notas.size()) {
                std::cout << VERMELHO << "ERRO: ID da nota invalido.\n" << RESET; 
                break;
            }
            
            // Remoção
            lista_notas.erase(lista_notas.begin() + (ind_remover - 1));
            std::cout << VERDE << "Nota removida com sucesso!\n" << RESET;
            break;
        }

        //listar notas
        case 4:
            listarNotas(lista_notas);
            break;
        
        case 0: // Voltar
            break;
            
        default:
            std::cout << VERMELHO <<  "Opcao invalida.\n" << RESET;
            break;
    } 
    pressionarEnter();
}

//Estatísticas por departamento
void geradorEstatisticasDepartamento(const SistemaRH &sistema){
    system("cls");
    std::cout << AMARELO << "\nEstatisticas por departamento -----\n\n" << RESET;

    std::map<std::string, int> total_ausencias_depart; // mapa de agregação

    for (const auto &colab : sistema) {
        int total_dias_ausentes = 0;
        
        //12 MESES
        for (int m = 0; m < 12; ++m) {
            //Somar Ferias
            total_dias_ausentes += colab.ferias[m].size();
            
            //Somar Faltas
            total_dias_ausentes += colab.faltas[m].size();
        }
        
        //add ao mapa
        //nome do departamento como a chave e soma o total de dias.
        total_ausencias_depart[colab.departamento] += total_dias_ausentes;

        std::string depart_mais_ausente = "Nenhum";
        int max_dias = -1;

        for(const auto &pair : total_ausencias_depart){
            int dias_totais = pair.second;

            std::cout << "  " << pair.first << ": " << dias_totais << " dias\n";

            if(dias_totais > max_dias){
                max_dias = dias_totais;
                depart_mais_ausente = pair.first;
            }
        }

        std::cout << AMARELO << "\n Departamento com mais faltas : " << depart_mais_ausente << " (" << max_dias << " dias)\n\n" << RESET;
    }
    pressionarEnter();
}

//Dashboard Resumido
void mostrarDashboardResumido(const SistemaRH &sistema){

    std::cout << AMARELO << "\nDashboard Resumido -----\n\n" << RESET;

    //22 dias de ferias anuais
    const int dias_ferias_ano = 22;

    for(const auto &colab : sistema){
        int ferias_gozadas = 0;
        int faltas_gozadas = 0;

        for(int m = 0; m < 12; m++){
            //Soma o número de elementos (dias) em cada vetor de mês
            ferias_gozadas += colab.ferias[m].size();
            faltas_gozadas += colab.faltas[m].size();
        }

        //Ferias restantes
        int dias_restantes = dias_ferias_ano - ferias_gozadas;

        std::cout << "Nome." << colab.nome << " | Ferias." << ferias_gozadas << " | Faltas." << faltas_gozadas << " | Dias Restantes."<< dias_restantes << "\t\t   |\n";
    }
    pressionarEnter();
}

//exportar relatorio
void exportarRelatorio(const SistemaRH &sistema){
    system("cls");
    std::cout << AMARELO << "\n Exportar Relatorio -----\n" << RESET;

    int tipo_export = 0;
    bool exportar_todos = false;
    std::string nome;

    std::cout << "\nDeseja exportar um colaborador Especifico (1) ou de todos os colaboradores (2) ? ";
    
    if (!(std::cin >> tipo_export) || tipo_export < 1 || tipo_export > 2) {
        std::cout << VERMELHO << "Opcao invalida." << RESET;
        std::cin.clear();
        std::cin.ignore();
        pressionarEnter();
        return;
    }

    exportar_todos = (tipo_export == 2);
    std::cin.ignore();

    if (!exportar_todos) {
        std::cout << "Nome do Colaborador a Exportar: "; 
        std::getline(std::cin, nome);

        //verificar se existe
        if (encontrarColaborador(sistema, nome) == -1) {
            std::cout << VERMELHO <<  "Colaborador nao encontrado.\n" << RESET;
            pressionarEnter();
            return;
        }
    }
    
    const std::string Ficheiro = "relatorio.txt";
    std::ofstream ofs(Ficheiro);

    if (!ofs.is_open()) {
        std::cout << VERMELHO << "Nao foi possivel criar o ficheiro de exportação.\n" << RESET;
        pressionarEnter();
        return;
    }

    ofs << "ID;Nome;Departamento;Tipo_Evento;Mes;Dia\n";

    for (const auto &colab : sistema){

        if (!exportar_todos && colab.nome != nome) {
            continue; // Ignora colaboradores que não são o alvo
        }

        for(int i = 0; i < 12; i++){

            for(int dia : colab.ferias[i]){
                ofs << colab.id << ";" << colab.nome << ";" << colab.departamento << ";FERIAS;" << i + 1 << ";" << dia << "\n";
            }

            for(int dia : colab.faltas[i]){
                ofs << colab.id << ";" << colab.nome << ";" << colab.departamento << ";FALTAS;" << i + 1 << ";" << dia << "\n\n";
            }   
        }
    }

    ofs.close();
    std::cout << AMARELO << "\nDados exportados para o ficheiro " << Ficheiro << ".\n" << RESET;
    pressionarEnter();
}


