#include "funcoesData.h" 
#include <iostream>
#include <string>
#include <cctype>

// Função simples de encriptação (Cifra de César)
std::string encriptar(const std::string &texto, int chave) {
    std::string resultado = texto;
    for (size_t i = 0; i < texto.size(); ++i) { 
        char c = texto[i];
        if (std::isalpha(c)) { 
            char base = std::isupper(c) ? 'A' : 'a';
            resultado[i] = char((c - base + chave) % 26 + base); 
        } else {
            resultado[i] = c; 
        }
    }
    return resultado;
}

// Função de desencriptação (reverte o processo)
std::string desencriptar(const std::string &texto, int chave) {
    return encriptar(texto, 26 - (chave % 26)); 
}

// Função para calcular o dia da semana
int diaSemana(int dia, int mes, int ano) {
    if (mes < 3) { mes += 12; ano--; }
    int k = ano % 100;
    int j = ano / 100;
    int h = (dia + 13 * (mes + 1) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;
    int d = (h + 6) % 7; // 0 = Domingo, 6 = Sábado
    return d;
}

// Função para calcular o número de dias num mês
int diasNoMes(int mes, int ano) {
    switch (mes) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12: return 31;
        case 4: case 6: case 9: case 11: return 30;
        case 2: return ((ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0)) ? 29 : 28;
        default: return 30; 
    }
}

// Função auxiliar para o nome do mês
std::string nomeMes(int mes) {
    const std::string meses[] = {"Janeiro", "Fevereiro", "Março", "Abril", "Maio", "Junho",
                                 "Julho", "Agosto", "Setembro", "Outubro", "Novembro", "Dezembro"};
    if (mes >= 1 && mes <= 12) {
        return meses[mes - 1];
    }
    return "Mes Invalido";
}

// Função de validação de Dia/Mês/Ano
bool validarDiaMesAno(int dia, int mes, int ano) {
    //Valida Mês e Ano
    if (mes < 1 || mes > 12 || ano < 2024 || ano > 2025) { 
        return false; 
    }
    
    //Valida Dia no Mês 
    int maxDias = diasNoMes(mes, ano);
    if (dia < 1 || dia > maxDias) { 
        return false; 
    }
    
    return true;
}