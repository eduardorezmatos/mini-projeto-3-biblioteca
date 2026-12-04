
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

// Descarta o que sobrou na linha digitada (ex.: letras no lugar de numero)
void limparentrada() {
    int c;

    while ((c = getchar()) != '\n' && c != EOF);
}

// Garante espaco para mais um livro no vetor dinamico.
// Quando o vetor esta cheio, dobra a capacidade com realloc.
// Retorna 1 se ha espaco e 0 se faltou memoria.
int aumentarcapacidade(struct livro **livros, int qtd, int *capacidade) {

    if (qtd < *capacidade) {
        return 1;
    }

    int novacapacidade = *capacidade * 2;

    // realloc em variavel temporaria: se falhar, o vetor antigo continua valido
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

    // fclose tambem pode falhar (ex.: disco cheio ao descarregar o buffer)
    if (fclose(arquivo) != 0 || gravados != qtd) {
        printf("Erro ao gravar os dados no arquivo!\n");
        return;
    }

    printf("Dados salvos com sucesso!\n");
}

// Carrega os livros do arquivo, um por vez, aumentando o vetor quando preciso.
// Retorna 1 se deu certo e 0 se houve erro (leitura ou memoria).
int carregar(struct livro **livros, int *qtd, int *capacidade) {
    FILE *arquivo;
    struct livro lido;

    *qtd = 0;

    arquivo = fopen("livros.dat", "rb");

    // arquivo inexistente: primeira execucao, comeca sem livros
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

void adicionar(struct livro **livros, int *qtd, int *capacidade) {

    if (!aumentarcapacidade(livros, *qtd, capacidade)) {
        printf("livro nao adicionado.\n");
        return;
    }

    // ponteiro para a proxima posicao livre do vetor
    struct livro *novo = &(*livros)[*qtd];

    printf("titulo:\n");
    getchar();

    fgets(novo->titulo, 100, stdin);
    novo->titulo[strcspn(novo->titulo, "\n")] = '\0';

    printf("autor:\n");

    fgets(novo->autor, 100, stdin);
    novo->autor[strcspn(novo->autor, "\n")] = '\0';

    printf("ano de publicacao:\n");

    if (scanf("%d", &novo->ano) != 1) {
        limparentrada();
        printf("ano invalido! livro nao adicionado.\n");
        return;
    }

    novo->disponivel = 1;

    (*qtd)++;

    printf("livro adicionado!\n");
}

void buscar(struct livro livros[], int qtd) {

    char busca[100];
    int encontrado = 0;

    getchar();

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

    for (int i = 0; i < qtd; i++) {

        if (livros[i].disponivel) {

            printf("titulo: %s | autor: %s | ano: %d\n",
                   livros[i].titulo,
                   livros[i].autor,
                   livros[i].ano);
        }
    }
}

void emprestarlivro(struct livro livros[], int qtd) {

    char busca[100];
    int encontrado = 0;

    getchar();

    printf("digite o titulo do livro: ");

    fgets(busca, 100, stdin);
    busca[strcspn(busca, "\n")] = '\0';

    for (int i = 0; i < qtd; i++) {

        if (strcmp(livros[i].titulo, busca) == 0) {

            if (livros[i].disponivel) {

                livros[i].disponivel = 0;

                printf("livro emprestado!\n");

            } else {

                printf("livro ja emprestado!\n");
            }

            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("livro nao encontrado\n");
    }
}

void devolverlivro(struct livro livros[], int qtd) {

    char busca[100];

    getchar();

    printf("digite o titulo do livro: ");

    fgets(busca, 100, stdin);
    busca[strcspn(busca, "\n")] = '\0';

    for (int i = 0; i < qtd; i++) {

        if (strcmp(livros[i].titulo, busca) == 0) {

            if (!livros[i].disponivel) {

                livros[i].disponivel = 1;

                printf("livro devolvido!\n");

            } else {

                printf("livro ja estava disponivel!\n");
            }

            return;
        }
    }

    printf("livro nao encontrado\n");
}

int main() {

    int qtd = 0;
    int capacidade = capacidadeinicial;
    int opcao;
    int lido;

    // Reserva memoria inicial para o vetor de livros
    struct livro *livros = malloc(capacidade * sizeof(struct livro));

    if (livros == NULL) {
        printf("Erro: memoria insuficiente!\n");
        return 1;
    }

    // Recupera os dados salvos anteriormente.
    // Se falhar, encerra sem salvar para nao sobrescrever o arquivo com dados incompletos.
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
        printf("6. sair\n");

        printf("escolha uma opcao: ");

        lido = scanf("%d", &opcao);

        if (lido == EOF) {
            // fim da entrada: sai salvando
            opcao = 6;
        } else if (lido != 1) {
            // digitou algo que nao e numero
            limparentrada();
            opcao = 0;
        }

        switch (opcao) {

            case 1:
                adicionar(&livros, &qtd, &capacidade);
                salvar(livros, qtd);
                break;

            case 2:
                buscar(livros, qtd);
                break;

            case 3:
                listardisponiveis(livros, qtd);
                break;

            case 4:
                emprestarlivro(livros, qtd);
                salvar(livros, qtd);
                break;

            case 5:
                devolverlivro(livros, qtd);
                salvar(livros, qtd);
                break;

            case 6:
                salvar(livros, qtd);
                printf("saindo...\n");
                break;

            default:
                printf("opcao invalida!\n");
                break;
        }

    } while (opcao != 6);

    // Libera a memoria alocada
    free(livros);

    return 0;
}
