#ifndef FUNCOESDATA_H
#define FUNCOESDATA_H

#include <string>
#include <iostream>
#include <cctype>

//Cifra de César
std::string encriptar(const std::string &texto, int chave);
std::string desencriptar(const std::string &texto, int chave);

//Calendário
bool validarDiaMesAno(int dia, int mes, int ano);
int diaSemana(int dia, int mes, int ano);
int diasNoMes(int mes, int ano); //Trata do ano bissexto 
std::string nomeMes(int mes);

#endif 