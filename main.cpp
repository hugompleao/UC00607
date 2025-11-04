#include "models/colaborador.h"
#include "view/cor.h"
#include <iostream>
#include <limits> 
#include <algorithm>

void mostrarMenu(const SistemaRH &sistema) { 
    std::cout << "========================================\n";
    std::cout << AMARELO << "\tSistema Recursos Humanos\n" << RESET;
    std::cout << "========================================\n";
    std::cout << AMARELO << "1. " << RESET << "Adicionar Colaborador;\n"; 
    std::cout << AMARELO << "2. " << RESET << "Listar Colaboradores;\n"; 
    std::cout << AMARELO << "3. " << RESET << "Marcar/Desmarcar " << AMARELO << "Ferias " << RESET << "ou " << AMARELO << "Faltas" << RESET << ";\n"; 
    std::cout << AMARELO << "4. " << RESET << "Ver Calendario Mensal;\n"; 
    std::cout << VERMELHO << "0. " << RESET << "Sair e guardar dados\n";
    std::cout << AMARELO << "--------------------------------------------\n" << RESET;
    std::cout << "Introduza uma opcao: ";
}

void listarColaboradores_view(const SistemaRH &sistema) {
    std::cout << AMARELO << "\n=== Lista de Colaboradores ===\n" << RESET;
    if (sistema.empty()) {
        std::cout << "Nenhum colaborador registado.\n";
        return;
    }
    for (size_t i = 0; i < sistema.size(); ++i) {
        std::cout << i + 1 << ". " << sistema[i].nome << "\n"; 
    }
}


int main() {
    SistemaRH sistema;
    carregarDados(sistema); 

    int opcao = -1;

    while (opcao != 0) {
        mostrarMenu(sistema); 
        
        if (!(std::cin >> opcao)) 
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Opção invalida.\n\n";
            continue; 
        }

        std::string nome;
        int dia, mes, ano, acao;

        switch (opcao) {
            case 1:{ //Add colaborador
                    std::cout << "Nome do colaborador: ";
                    std::cin.ignore();
                    std::getline(std::cin, nome);
                    adicionarColaborador(sistema, nome);
                    }
                break;

            case 2: //listar colaboradores
                    listarColaboradores_view(sistema);
                break;
                
            case 3:{ // Marcar/Desmarcar
                    int tipo_marcacao; // 1 Ferias, 2 Faltas

                    std::cout << "Nome do colaborador: ";
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //Limpa o buffer
                    std::getline(std::cin, nome);
                    
                    std::cout << "1-Ferias, 2-Faltas: "; 
                    if (!(std::cin >> tipo_marcacao) || (tipo_marcacao < 1 || tipo_marcacao > 2)) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "Tipo de marcacao invalida.\n";
                        break;
                    }
                    
                    std::cout << "Dia: "; 
                    std::cin >> dia;
                    std::cout << "Mes (1-12): "; 
                    std::cin >> mes;
                    std::cout << "Ano: "; 
                    std::cin >> ano;

                    std::cout << "1-Marcar, 2-Desmarcar: "; 
                    if (!(std::cin >> acao) || (acao < 1 || acao > 2)) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << VERMELHO << "ERRO" << RESET <<": Invalido (só 1 ou 2).\n";
                        break;
                    }

                    bool isFerias = (tipo_marcacao == 1); 
                    marcarDesmarcar(sistema, nome, dia, mes, ano, acao, isFerias);
                break;
            }
            case 4:{ //mostrar calendario
                    std::cout << "Nome do colaborador: ";
                    std::cin.ignore();
                    std::getline(std::cin, nome);
                    std::cout << "Mes (1-12): "; std::cin >> mes;
                    std::cout << "Ano: "; std::cin >> ano;

                    int ind = encontrarColaborador(sistema, nome);
                        if(ind != -1) {
                            mostrarCalendario(sistema[ind], mes, ano); 
                        } else {
                            std::cout << "Erro: Colaborador nao encontrado.\n";
                        }
                    }
                break;

            case 0:
                    guardarDados(sistema);
                    std::cout << AMARELO << "Saiu do programa\n\n" << RESET;
                break;
            default:
                    std::cout << "Opção invalida.\n";
                break;
        }
    }

    return 0;
}