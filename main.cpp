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
    std::cout << AMARELO << "3. " << RESET << "Marcar/Desmarcar Ferias ou Faltas;\n"; 
    std::cout << AMARELO << "4. " << RESET << "Ver Calendario Mensal;\n"; 
    std::cout << AMARELO << "5. " << RESET << "Procurar colaborador por nome ou ID;\n"; 
    std::cout << AMARELO << "6. " << RESET << "Gerir cursos de um colaborador;\n"; 
    std::cout << AMARELO << "7. " << RESET << "Gerir notas de um colaborador;\n"; 
    std::cout << AMARELO << "8. " << RESET << "Relatorios Mensais;\n"; 
    std::cout << AMARELO << "9. " << RESET << "Estatisticas por departamento;\n"; 
    std::cout << AMARELO << "10. " << RESET << "Dashboard resumido;\n";
    std::cout << AMARELO << "11. " << RESET << "Exportar Relatorio;\n";
    std::cout << "0. Sair e guardar dados\n";
    std::cout << "--------------------------------------------\n";
    std::cout << "Introduza uma opcao: ";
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
            case 2: listarColaboradores(sistema);
                break;
            
            // Marcar/Desmarcar
            case 3:{ marcarDesmarcarFerias(sistema, dia, mes, ano);
                break;
            }
            case 4:{ //mostrar calendario
                    std::cout << "\n--- Calendario ---\n";
                    std::string nome;
                    std::cout << "Nome do colaborador: ";
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::getline(std::cin, nome);
                    int mes, ano;
                    std::cout << "Mes (1-12): "; 
                    std::cin >> mes;
                    std::cout << "Ano: "; 
                    std::cin >> ano;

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
                std::cout << "Pretende procurar por nome (1), ou por ID (2) ? ";
                std::cin >> opcao;

                if(opcao == 1) procurarColaboradorNome(sistema);
                else procurarColaboradorID(sistema);
    
                break;
            
            //Gerir formações/cursos de um colaborador
            case 6: gerirCursos(sistema);
                break;

            //Gerir notas/observações de um colaborador
            case 7: gerirNotas(sistema);
                break;
            
            //Relatórios mensais
            case 8: relatorioMensal(sistema, mes, ano);
                break;
                
            //Estatísticas por departamento
            case 9: geradorEstatisticasDepartamento(sistema);
                break;

            //Dashboard resumido
            case 10: mostrarDashboardResumido(sistema);
                break;

            case 11: exportarRelatorio(sistema);
                break;
        
            //Sair
            case 0: guardarDados(sistema);
                break;

            default: std::cout << VERMELHO << "Opção invalida.\n" << RESET;
                break;
        }
    }

    return 0;
}