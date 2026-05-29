#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int matricula;      // Numérico 1
    char nome[50];      // Textual 1
    float nota;         // Numérico 2
    int idade;          // Numérico 3
    char curso[30];     // Textual 2
    int ativo;          // Lógico
} Aluno;

Aluno alunos[100];
int total = 0;

// Carrega os dados do arquivo mantendo a persistência
void carregar() {
    FILE *fp = fopen("alunos.txt", "r");
    total = 0;
    if (fp == NULL) {
        // Se o arquivo não existir, apenas retorna sem erro crítico
        return;
    }
    // Lendo todos os 6 campos separados por ponto e vírgula
    while (fscanf(fp, "%i;%49[^;];%f;%i;%29[^;];%i\n", 
           &alunos[total].matricula, 
           alunos[total].nome, 
           &alunos[total].nota,
           &alunos[total].idade,
           alunos[total].curso,
           &alunos[total].ativo) == 6) {
        total++;
    }
    fclose(fp);
}

// Salva os dados no arquivo de texto automaticamente
void salvar() {
    FILE *fp = fopen("alunos.txt", "w");
    if (fp == NULL) {
        printf("Erro ao salvar.\n");
        return;
    }
    for (int i = 0; i < total; i++) {
        fprintf(fp, "%d;%s;%.2f;%d;%s;%d\n", 
                alunos[i].matricula, 
                alunos[i].nome, 
                alunos[i].nota,
                alunos[i].idade,
                alunos[i].curso,
                alunos[i].ativo);
    }
    fclose(fp);
}

// 1. Funcionalidade de Cadastro
void cadastrar() {
    carregar();
    if (total >= 100) {
        printf("Limite de vagas atingido.\n");
        return;
    }

    printf("Digite a matricula: ");
    scanf("%i", &alunos[total].matricula);
    getchar();

    printf("Digite o nome: ");
    fgets(alunos[total].nome, 50, stdin);
    alunos[total].nome[strcspn(alunos[total].nome, "\n")] = 0;

    printf("Digite a nota: ");
    scanf("%f", &alunos[total].nota);

    printf("Digite a idade: ");
    scanf("%d", &alunos[total].idade);
    getchar();

    printf("Digite o curso: ");
    fgets(alunos[total].curso, 30, stdin);
    alunos[total].curso[strcspn(alunos[total].curso, "\n")] = 0;

    printf("Status (1 - Ativo / 0 - Inativo): ");
    scanf("%i", &alunos[total].ativo);
    getchar();

    total++;
    salvar();
    printf("Aluno cadastrado com sucesso!\n"); 
}

// Helper para exibir os dados de um único aluno de forma organizada
void exibirAluno(Aluno a) {
    printf("\nMatricula: %i | Nome: %s | Nota: %.2f | Idade: %d | Curso: %s | Status: %s", 
           a.matricula, a.nome, a.nota, a.idade, a.curso, a.ativo ? "Ativo" : "Inativo");
}

// 2. Listagem completa (Apenas registros ATIVOS)
void listar() {
    carregar();
    int encontrou = 0;
    printf("\n--- LISTAGEM DE ALUNOS ATIVOS ---");
    for (int i = 0; i < total; i++) {
        if (alunos[i].ativo == 1) { // Apenas os ativos configurados
            exibirAluno(alunos[i]);
            encontrou = 1;
        }
    }
    if (!encontrou) {
        printf("\nNenhum aluno ativo encontrado.\n");
    }
    printf("\n");
}

// 3. Busca por qualquer campo (Igualdade / Valor Exato)
void buscar() {
    carregar();
    if (total == 0) {
        printf("Nenhum registro para buscar.\n");
        return;
    }

    int opcao;
    printf("\nBuscar por:\n1- Matricula\n2- Nome\n3- Nota\n4- Idade\n5- Curso\n6- Status\nEscolha: ");
    scanf("%i", &opcao);
    getchar();

    int encontrou = 0;

    if (opcao == 1 || opcao == 3 || opcao == 4 || opcao == 6) {
        int buscarInt;
        float buscarFloat;

        if (opcao == 3) {
            printf("Digite o valor exato da nota: ");
            scanf("%f", &buscarFloat);
        } else {
            printf("Digite o valor exato numerico/status: ");
            scanf("%i", &buscarInt);
        }

        for (int i = 0; i < total; i++) {
            if ((opcao == 1 && alunos[i].matricula == buscarInt) ||
                (opcao == 3 && alunos[i].nota == buscarFloat) ||
                (opcao == 4 && alunos[i].idade == buscarInt) ||
                (opcao == 6 && alunos[i].ativo == buscarInt)) {
                exibirAluno(alunos[i]);
                encontrou = 1;
            }
        }
    } else if (opcao == 2 || opcao == 5) {
        char buscarTexto[50];
        printf("Digite o termo exato para busca: ");
        fgets(buscarTexto, 50, stdin);
        buscarTexto[strcspn(buscarTexto, "\n")] = 0;

        for (int i = 0; i < total; i++) {
            if ((opcao == 2 && strcmp(alunos[i].nome, buscarTexto) == 0) ||
                (opcao == 5 && strcmp(alunos[i].curso, buscarTexto) == 0)) {
                exibirAluno(alunos[i]);
                encontrou = 1;
            }
        }
    }

    if (!encontrou) printf("\nNenhum registro encontrado.\n");
    printf("\n");
}

// 4. Filtro por qualquer campo (Intervalos e Correspondencias)
void filtrar() {
    carregar();
    if (total == 0) {
        printf("Nenhum registro para filtrar.\n");
        return;
    }

    int opcao;
    printf("\nFiltrar por:\n1- Matricula (Intervalo)\n2- Nome (Correspondencia/Sufixo/Prefixo)\n3- Nota (Intervalo)\n4- Idade (Intervalo)\n5- Curso (Correspondencia)\n6- Status\nEscolha: ");
    scanf("%i", &opcao);
    getchar();

    int encontrou = 0;

    if (opcao == 1 || opcao == 3 || opcao == 4) {
        float min, max;
        printf("Digite o valor MINIMO do intervalo: ");
        scanf("%f", &min);
        printf("Digite o valor MAXIMO do intervalo: ");
        scanf("%f", &max);

        for (int i = 0; i < total; i++) {
            if ((opcao == 1 && alunos[i].matricula >= min && alunos[i].matricula <= max) ||
                (opcao == 3 && alunos[i].nota >= min && alunos[i].nota <= max) ||
                (opcao == 4 && alunos[i].idade >= min && alunos[i].idade <= max)) {
                exibirAluno(alunos[i]);
                encontrou = 1;
            }
        }
    } else if (opcao == 2 || opcao == 5) {
        char termo[50];
        printf("Digite a palavra ou parte dela para filtrar: ");
        fgets(termo, 50, stdin);
        termo[strcspn(termo, "\n")] = 0;

        for (int i = 0; i < total; i++) {
            if ((opcao == 2 && strstr(alunos[i].nome, termo) != NULL) ||
                (opcao == 5 && strstr(alunos[i].curso, termo) != NULL)) {
                exibirAluno(alunos[i]);
                encontrou = 1;
            }
        }
    } else if (opcao == 6) {
        int statusFiltro;
        printf("Filtrar por (1 - Ativos / 0 - Inativos): ");
        scanf("%i", &statusFiltro);

        for (int i = 0; i < total; i++) {
            if (alunos[i].ativo == statusFiltro) {
                exibirAluno(alunos[i]);
                encontrou = 1;
            }
        }
    }

    if (!encontrou) printf("\nNenhum resultado para o filtro aplicado.\n");
    printf("\n");
}

// 5. Ordenacao por qualquer campo (Bubble Sort Dinamico)
void ordenar() {
    carregar();
    if (total == 0) {
        printf("Nenhum registro para ordenar.\n");
        return;
    }

    int opcao;
    printf("\nOrdenar por:\n1- Matricula (Crescente)\n2- Nome (Alfabetica)\n3- Nota (Crescente)\n4- Idade (Crescente)\n5- Curso (Alfabetica)\nEscolha: ");
    scanf("%i", &opcao);

    for (int i = 0; i < total - 1; i++) {
        for (int j = 0; j < total - i - 1; j++) {
            int trocar = 0;

            if (opcao == 1 && alunos[j].matricula > alunos[j+1].matricula) trocar = 1;
            else if (opcao == 2 && strcmp(alunos[j].nome, alunos[j+1].nome) > 0) trocar = 1;
            else if (opcao == 3 && alunos[j].nota > alunos[j+1].nota) trocar = 1;
            else if (opcao == 4 && alunos[j].idade > alunos[j+1].idade) trocar = 1;
            else if (opcao == 5 && strcmp(alunos[j].curso, alunos[j+1].curso) > 0) trocar = 1;

            if (trocar) {
                Aluno temp = alunos[j];
                alunos[j] = alunos[j+1];
                alunos[j+1] = temp;
            }
        }
    }

    salvar(); // Persiste a nova ordem no arquivo
    printf("Dados ordenados com sucesso! Use a listagem para visualizar.\n");
}

// 6. Edicao de qualquer campo
void atualizar() {
    carregar();
    int mat;
    printf("Digite a Matricula do aluno que deseja alterar: ");
    scanf("%i", &mat);
    getchar();

    for (int i = 0; i < total; i++) {
        if (alunos[i].matricula == mat) {
            int campo;
            printf("\nQual campo deseja alterar?\n1- Nome\n2- Nota\n3- Idade\n4- Curso\n5- Status\nEscolha: ");
            scanf("%i", &campo);
            getchar();

            switch (campo) {
                case 1:
                    printf("Novo nome: ");
                    fgets(alunos[i].nome, 50, stdin);
                    alunos[i].nome[strcspn(alunos[i].nome, "\n")] = 0;
                    break;
                case 2:
                    printf("Nova nota: ");
                    scanf("%f", &alunos[i].nota);
                    break;
                case 3:
                    printf("Nova idade: ");
                    scanf("%d", &alunos[i].idade);
                    break;
                case 4:
                    printf("Novo curso: ");
                    fgets(alunos[i].curso, 30, stdin);
                    alunos[i].curso[strcspn(alunos[i].curso, "\n")] = 0;
                    break;
                case 5:
                    printf("Novo Status (1-Ativo / 0-Inativo): ");
                    scanf("%i", &alunos[i].ativo);
                    break;
                default:
                    printf("Opcao invalida.\n");
                    return;
            }
            salvar();
            printf("Atualizado com sucesso!\n");
            return;
        }
    }
    printf("Aluno nao encontrado.\n");
}

// 7. Exclusao de registros
void excluir() {
    carregar();
    int mat;
    printf("Matricula do aluno para excluir: ");
    scanf("%i", &mat);
    
    for (int i = 0; i < total; i++) {
        if (alunos[i].matricula == mat) {
            for (int j = i; j < total - 1; j++) {
                alunos[j] = alunos[j+1];
            }
            total--;
            salvar();
            printf("Excluido com sucesso!\n");
            return;
        }
    }
    printf("Aluno nao encontrado\n");
}

// Menu Interativo Principal
int main(int argc, char *argv[]) {
    int opcao;
    do {
        printf("\n================ MENU ================\n");
        printf("1 - Cadastrar aluno\n");
        printf("2 - Listar alunos ativos\n");
        printf("3 - Buscar aluno (qualquer campo)\n");
        printf("4 - Filtrar alunos (intervalos/texto)\n");
        printf("5 - Ordenar alunos (qualquer campo)\n");
        printf("6 - Atualizar dados de um aluno\n");
        printf("7 - Excluir aluno\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%i", &opcao);
        
        switch (opcao) {
            case 1: cadastrar(); break;
            case 2: listar(); break;
            case 3: buscar(); break;
            case 4: filtrar(); break;
            case 5: ordenar(); break;
            case 6: atualizar(); break;
            case 7: excluir(); break;
            case 0: printf("Encerrando...\n"); break;
            default: printf("Opcao invalida!\n");
        }   
    } while (opcao != 0);
    
    return 0;
}