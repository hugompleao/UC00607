#include "menu.h"
#include "cor.h"
#include <iostream>

void mostrarMenu(const SistemaRH &sistema) { 
    system("cls");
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
