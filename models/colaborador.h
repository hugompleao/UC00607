#ifndef COLABORADOR_H
#define COLABORADOR_H

#include "../models/funcoesData.h"
#include <string>
#include <vector>
#include <fstream>
#include <sstream>


//Estrutura vetores
//Vetor para dias num mes
using MarcacoesMes = std::vector<int>;
//Vetor com 12 elementos (um para cada mes)
using MapaMarcacoes = std::vector<MarcacoesMes>; 

//Struct Formacao
struct Formacao{
    std::string nome_curso;
    std::string data_conclusao;
};

//Struct Nota
struct Nota{
    int nota;
    std::string data;
};

//Struct Colaborador 
struct Colaborador {
    int id; //novo
    std::string nome;
    std:: string departamento; //novo
    MapaMarcacoes ferias; 
    MapaMarcacoes faltas; 

    std::vector<Formacao> formacoes;
    std::vector<Nota> notas;

    //Construtor
    Colaborador(int i, const std::string& n, const std::string& d) : id(i), nome(n), departamento(d), ferias(12), faltas(12) {}
};

//Guarda os colaboradores do sistema
using SistemaRH = std::vector<Colaborador>;

//Chave Cifra com deslocamento de letra  
const int CHAVE_CIFRA = 3; 
// Ficheiro de armazenamneto
const std::string FICHEIRO_DADOS = "ficheiroData.txt"; 

//Funcionalidades
void adicionarColaborador(SistemaRH &sistema); 
void marcarDesmarcar(SistemaRH &sistema, const std::string &nome, int dia, int mes, int ano, int acao, bool isFerias); 
void guardarDados(const SistemaRH &sistema); 
void carregarDados(SistemaRH &sistema); 
int encontrarColaborador(const SistemaRH &sistema, const std::string &nome);
void mostrarCalendario(const Colaborador &colaborador, int mes, int ano); 

void relatorioMensal(const SistemaRH &sistema, int mes, int ano);
void procurarColaboradorNome(const SistemaRH &sistema);
int encontrarColaboradorID(const SistemaRH &sistema, int id);
void procurarColaboradorID(const SistemaRH &sistema);

#endif 