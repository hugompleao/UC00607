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

//Struct Colaborador 
struct Colaborador {
    std::string nome; 
    MapaMarcacoes ferias; 
    MapaMarcacoes faltas; 

    Colaborador(std::string n) : nome(n), ferias(12), faltas(12) {}
};

//Guarda os colaboradores do sistema
using SistemaRH = std::vector<Colaborador>;

//Chave Cifra com deslocamento de letra  
const int CHAVE_CIFRA = 3; 
// Ficheiro de armazenamneto
const std::string FICHEIRO_DADOS = "ficheiroData.txt"; 

//Funcionalidades
void adicionarColaborador(SistemaRH &sistema, const std::string &nome); 
void marcarDesmarcar(SistemaRH &sistema, const std::string &nome, int dia, int mes, int ano, int acao, bool isFerias); 
void guardarDados(const SistemaRH &sistema); 
void carregarDados(SistemaRH &sistema); 
int encontrarColaborador(const SistemaRH &sistema, const std::string &nome);
void mostrarCalendario(const Colaborador &colaborador, int mes, int ano); 

#endif 