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
    std::cout << AMARELO << "5. " << RESET << "Procurar colaborador por nome ou ID;\n"; 
    std::cout << AMARELO << "6. " << RESET << "Gerir formacoes/cursos de um colaborador;\n"; 
    std::cout << AMARELO << "7. " << RESET << "Gerir notas/observacoes de um colaborador;\n"; 
    std::cout << AMARELO << "8. " << RESET << "Relatorios Mensais;\n"; 
    std::cout << AMARELO << "9. " << RESET << "Estatiscticas por departamento;\n"; 
    std::cout << AMARELO << "10. " << RESET << "Dashboard resumido;\n";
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
            //Add colaborador
            case 1: adicionarColaborador(sistema); 
                break;

            //listar colaboradores
            case 2: listarColaboradores_view(sistema);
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

            case 5: //Buscar colaborador por ID ou nome
                std::cout << AMARELO << "\n--- Procurar Colaborador ---\n\n" << RESET;

                int opcao;
                std::cout << "Pretende procurar por nome (1), ou por ID (2) ? ";
                std::cin >> opcao;

                if(opcao == 1)procurarColaboradorNome(sistema);
                else procurarColaboradorID(sistema);
    
                break;
            
            case 6: //Gerir formações/cursos de um colaborador
                break;

            case 7: //Gerir notas/observações de um colaborador
                break;
            
            //Relatórios mensais
            case 8: relatorioMensal(sistema, mes, ano);
                break;
                
            case 9: //Estatísticas por departamento
                break;

            case 10: //Dashboard resumido
                break;

            //Sair
            case 0: guardarDados(sistema);
                break;

            default: std::cout << "Opção invalida.\n";
                break;
        }
    }

    return 0;
}