# Sistema de Gestão de Recursos Humanos
Este é um projeto simples de um sistema de gestão de Recursos Humanos desenvolvido em C++. A aplicação, executada na consola, permite gerir as férias e faltas dos colaboradores.

## Funcionalidades

*   **Adicionar Colaborador**: Permite registar novos colaboradores no sistema.
*   **Listar Colaboradores**: Mostra uma lista de todos os colaboradores registados.
*   **Marcar/Desmarcar Férias e Faltas**: Permite adicionar ou remover registos de férias ou faltas para um colaborador numa data específica.
    *   O sistema valida as datas e impede marcações em fins de semana.
    *   Não é possível marcar férias e faltas no mesmo dia para o mesmo colaborador.
*   **Visualizar Calendário Mensal**: Mostra um calendário para um determinado mês e ano de um colaborador, com as seguintes legendas:
    *   `F`: Férias
    *   `X`: Falta
    *   `#`: Fim de semana
*   **Persistência de Dados**: Todas as informações são guardadas automaticamente num ficheiro `ficheiroData.txt` ao sair do programa. Os dados são carregados aquando do início da execução do programa.
*   **Encriptação**: Os nomes dos colaboradores são encriptados no ficheiro de dados através de uma Cifra de César para garantir a privacidade.

## Estrutura do Projeto

O projeto está organizado na seguinte estrutura de pastas:

-   `controllers/`: Contém a lógica principal da aplicação e as funções que manipulam os dados.
    -   `Colaborador.cpp`: Implementação das funcionalidades como adicionar colaborador, marcar/desmarcar ausências, etc.
-   `models/`: Contém as estruturas de dados e funções de suporte.
    -   `Colaborador.h`: Definição da `struct Colaborador` e outras estruturas de dados.
    -   `FuncoesData.h` / `FuncoesData.cpp`: Funções utilitárias para manipulação e validação de datas, e para a encriptação/desencriptação de nomes.
-   `view/`: Responsável pela interface com o utilizador.
    -   `cor.h`: Definições para adicionar cores à interface da consola.
-   `main.cpp`: O ponto de entrada da aplicação. Gere o menu principal e o fluxo de interação com o utilizador.

## Como Compilar e Executar

Para compilar o projeto, pode utilizar um compilador C++ como o g++. Certifique-se de que está na pasta raiz do projeto (`UC00607`) e execute o seguinte comando:

```bash
g++ main.cpp controllers/Colaborador.cpp models/FuncoesData.cpp -o sistemaRH
