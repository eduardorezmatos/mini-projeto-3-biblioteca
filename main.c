
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define capacidadeinicial 10

struct livro {
    char titulo[100];
    char autor[100];
    int ano;
    int disponivel;
};

void limparentrada() {
    int c;

    while ((c = getchar()) != '\n' && c != EOF);
}

int aumentarcapacidade(struct livro **livros, int qtd, int *capacidade) {

    if (qtd < *capacidade) {
        return 1;
    }

    int novacapacidade = *capacidade * 2;

    struct livro *novo = realloc(*livros, novacapacidade * sizeof(struct livro));

    if (novo == NULL) {
        printf("Erro: memoria insuficiente!\n");
        return 0;
    }

    *livros = novo;
    *capacidade = novacapacidade;

    return 1;
}

// Salva os livros no arquivo
void salvar(struct livro livros[], int qtd) {
    FILE *arquivo;

    arquivo = fopen("livros.dat", "wb");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para salvar!\n");
        return;
    }

    int gravados = fwrite(livros, sizeof(struct livro), qtd, arquivo);

    if (fclose(arquivo) != 0 || gravados != qtd) {
        printf("Erro ao gravar os dados no arquivo!\n");
        return;
    }

    printf("Dados salvos com sucesso!\n");
}

// Carrega os livros do arquivo
int carregar(struct livro **livros, int *qtd, int *capacidade) {
    FILE *arquivo;
    struct livro lido;

    *qtd = 0;

    arquivo = fopen("livros.dat", "rb");

    if (arquivo == NULL) {
        return 1;
    }

    while (fread(&lido, sizeof(struct livro), 1, arquivo) == 1) {

        if (!aumentarcapacidade(livros, *qtd, capacidade)) {
            fclose(arquivo);
            return 0;
        }

        (*livros)[*qtd] = lido;
        (*qtd)++;
    }

    if (ferror(arquivo)) {
        printf("Erro ao ler o arquivo!\n");
        fclose(arquivo);
        return 0;
    }

    fclose(arquivo);

    printf("%d livro(s) carregado(s)!\n", *qtd);

    return 1;
}

int adicionar(struct livro **livros, int *qtd, int *capacidade) {

    if (!aumentarcapacidade(livros, *qtd, capacidade)) {
        printf("livro nao adicionado.\n");
        return 0;
    }

    struct livro *novo = &(*livros)[*qtd];

    printf("titulo:\n");

    fgets(novo->titulo, 100, stdin);
    novo->titulo[strcspn(novo->titulo, "\n")] = '\0';

    printf("autor:\n");

    fgets(novo->autor, 100, stdin);
    novo->autor[strcspn(novo->autor, "\n")] = '\0';

    printf("ano de publicacao:\n");

    if (scanf("%d", &novo->ano) != 1) {
        limparentrada();
        printf("ano invalido! livro nao adicionado.\n");
        return 0;
    }

    limparentrada();

    novo->disponivel = 1;

    (*qtd)++;

    printf("livro adicionado!\n");

    return 1;
}

void buscar(struct livro livros[], int qtd) {

    char busca[100];
    int encontrado = 0;

    printf("digite o titulo do livro: ");

    fgets(busca, 100, stdin);
    busca[strcspn(busca, "\n")] = '\0';

    for (int i = 0; i < qtd; i++) {

        if (strcmp(livros[i].titulo, busca) == 0) {

            printf("titulo: %s\n", livros[i].titulo);
            printf("autor: %s\n", livros[i].autor);
            printf("ano: %d\n", livros[i].ano);

            printf("status: %s\n",
                   livros[i].disponivel ? "Disponivel" : "Emprestado");

            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("livro nao encontrado\n");
    }
}

void listardisponiveis(struct livro livros[], int qtd) {

    int encontrados = 0;

    for (int i = 0; i < qtd; i++) {

        if (livros[i].disponivel) {

            printf("titulo: %s | autor: %s | ano: %d\n",
                   livros[i].titulo,
                   livros[i].autor,
                   livros[i].ano);

            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("nenhum livro disponivel\n");
    }
}

int emprestarlivro(struct livro livros[], int qtd) {

    char busca[100];

    printf("digite o titulo do livro: ");

    fgets(busca, 100, stdin);
    busca[strcspn(busca, "\n")] = '\0';

    for (int i = 0; i < qtd; i++) {

        if (strcmp(livros[i].titulo, busca) == 0) {

            if (livros[i].disponivel) {

                livros[i].disponivel = 0;

                printf("livro emprestado!\n");

                return 1;
            }

            printf("livro ja emprestado!\n");

            return 0;
        }
    }

    printf("livro nao encontrado\n");

    return 0;
}

int devolverlivro(struct livro livros[], int qtd) {

    char busca[100];

    printf("digite o titulo do livro: ");

    fgets(busca, 100, stdin);
    busca[strcspn(busca, "\n")] = '\0';

    for (int i = 0; i < qtd; i++) {

        if (strcmp(livros[i].titulo, busca) == 0) {

            if (!livros[i].disponivel) {

                livros[i].disponivel = 1;

                printf("livro devolvido!\n");

                return 1;
            }

            printf("livro ja estava disponivel!\n");

            return 0;
        }
    }

    printf("livro nao encontrado\n");

    return 0;
}

int apagarlivro(struct livro livros[], int *qtd) {

    char busca[100];

    printf("digite o titulo do livro: ");

    fgets(busca, 100, stdin);
    busca[strcspn(busca, "\n")] = '\0';

    for (int i = 0; i < *qtd; i++) {

        if (strcmp(livros[i].titulo, busca) == 0) {

            for (int j = i; j < *qtd - 1; j++) {
                livros[j] = livros[j + 1];
            }

            (*qtd)--;

            printf("livro apagado!\n");

            return 1;
        }
    }

    printf("livro nao encontrado\n");

    return 0;
}

int main() {

    int qtd = 0;
    int capacidade = capacidadeinicial;
    int opcao;
    int lido;

    struct livro *livros = malloc(capacidade * sizeof(struct livro));

    if (livros == NULL) {
        printf("Erro: memoria insuficiente!\n");
        return 1;
    }

    // Recupera os dados salvos anteriormente
    if (!carregar(&livros, &qtd, &capacidade)) {
        printf("Programa encerrado para nao perder os dados do arquivo.\n");
        free(livros);
        return 1;
    }

    do {

        printf("\n===== BIBLIOTECA =====\n");

        printf("1. adicionar novo livro\n");
        printf("2. buscar livro pelo titulo\n");
        printf("3. listar livros disponiveis\n");
        printf("4. marcar livro como emprestado\n");
        printf("5. marcar livro como devolvido\n");
        printf("6. apagar livro\n");
        printf("7. sair\n");

        printf("escolha uma opcao: ");

        lido = scanf("%d", &opcao);

        if (lido == EOF) {
            opcao = 7;
        } else {
            limparentrada();

            if (lido != 1) {
                opcao = 0;
            }
        }

        switch (opcao) {

            case 1:
                if (adicionar(&livros, &qtd, &capacidade)) {
                    salvar(livros, qtd);
                }
                break;

            case 2:
                buscar(livros, qtd);
                break;

            case 3:
                listardisponiveis(livros, qtd);
                break;

            case 4:
                if (emprestarlivro(livros, qtd)) {
                    salvar(livros, qtd);
                }
                break;

            case 5:
                if (devolverlivro(livros, qtd)) {
                    salvar(livros, qtd);
                }
                break;

            case 6:
                if (apagarlivro(livros, &qtd)) {
                    salvar(livros, qtd);
                }
                break;

            case 7:
                printf("saindo...\n");
                break;

            default:
                printf("opcao invalida!\n");
                break;
        }

        if (opcao != 7) {
            printf("\npressione ENTER para voltar ao menu...");
            limparentrada();
        }

    } while (opcao != 7);

    free(livros);

    return 0;
}
