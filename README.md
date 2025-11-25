# Sistema de Gestão de Recursos Humanos (RH)

Este projeto é uma aplicação de consola em C++ desenvolvida para facilitar a gestão de recursos humanos. Permite administrar colaboradores, registar ausências (férias e faltas), gerir formação e notas, e gerar relatórios detalhados.

## Funcionalidades Principais

### 1. Gestão de Colaboradores
*   **Adicionar**: Registo de novos colaboradores com validação de duplicados.
*   **Listar**: Visualização rápida de todos os colaboradores registados.
*   **Procurar**: Pesquisa por Nome ou ID, com visualização imediata do calendário do colaborador.

### 2. Gestão de Ausências
*   **Marcar/Desmarcar**: Registo de Férias (F) e Faltas (X).
*   **Validações Inteligentes**:
    *   Impede marcações aos fins-de-semana.
    *   Deteta conflitos (ex: marcar férias num dia que já tem falta).
    *   Avisa sobre conflitos de férias entre colegas do mesmo departamento.

### 3. Formação e Avaliação
*   **Cursos**: Adicionar, editar, remover e listar cursos de formação por colaborador.
*   **Notas**: Gestão de notas e observações individuais.

### 4. Relatórios e Estatísticas
*   **Relatório Mensal**: Resumo de férias e faltas por mês.
*   **Dashboard**: Visão geral com dias de férias gozados e restantes (base 22 dias/ano).
*   **Estatísticas por Departamento**: Análise de absentismo por departamento.
*   **Exportação**: Exportação de dados para ficheiro `relatorio.txt` em formato CSV (compatível com Excel), permitindo filtrar por colaborador ou exportar tudo.

### 5. Segurança e Persistência
*   **Encriptação**: Os nomes dos colaboradores são encriptados (Cifra de César) no ficheiro de dados.
*   **Persistência**: Os dados são guardados automaticamente em `ficheiroData.txt` ao sair.

## Estrutura do Projeto

```
UC00607/
├── main.cpp                 # Ponto de entrada e loop principal
├── controllers/
│   └── colaborador.cpp      # Lógica de negócio (CRUD, Relatórios, etc.)
├── models/
│   ├── colaborador.h        # Estruturas de dados (Colaborador, Curso, Nota)
│   ├── funcoesData.h        # Declaração de funções utilitárias
│   └── funcoesData.cpp      # Implementação de funções de data e encriptação
├── view/
│   ├── menu.h               # Declaração do menu
│   ├── menu.cpp             # Implementação visual do menu
│   └── cor.h                # Códigos de cores ANSI para a consola
├── ficheiroData.txt         # Base de dados 
├── main.cpp                 # Ponto de entrada do projeto
├── README.md                # Documentação do projeto
└── relatorio.txt            # Relatório de ausências
```

## Como Compilar e Executar

Certifique-se de que tem um compilador C++ instalado (ex: g++).

1.  Abra o terminal na pasta raiz do projeto.
2.  Execute o comando de compilação (incluindo todos os ficheiros `.cpp`):

```bash
g++ main.cpp controllers/colaborador.cpp models/funcoesData.cpp view/menu.cpp -o sistemaRH
```

3.  Execute a aplicação:

**Windows:**
```bash
.\sistemaRH.exe
```

**Linux/Mac:**
```bash
./sistemaRH
```

## Formato de Exportação

O ficheiro `relatorio.txt` é criado com a seguinte estrutura (separado por ponto e vírgula):
`ID;Nome;Departamento;Tipo_Evento;Mes;Dia`

Exemplo:
```
1;Joao Silva;TI;FERIAS;11;12
1;Joao Silva;TI;FALTAS;11;15
```
