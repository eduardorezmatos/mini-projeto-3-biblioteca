
#include <stdio.h>
#include <string.h>

#define maximolivros 100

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

// Carrega os livros do arquivo
void carregar(struct livro livros[], int *qtd) {
    FILE *arquivo;

    arquivo = fopen("livros.dat", "rb");

    if (arquivo == NULL) {
        *qtd = 0;
        return;
    }

    *qtd = fread(livros, sizeof(struct livro),
                 maximolivros, arquivo);

    if (ferror(arquivo)) {
        printf("Erro ao ler o arquivo! Foram recuperados apenas os livros lidos.\n");
    }

    fclose(arquivo);

    printf("%d livro(s) carregado(s)!\n", *qtd);
}

void adicionar(struct livro livros[], int *qtd) {

    if (*qtd >= maximolivros) {
        printf("Limite de livros atingido!\n");
        return;
    }

    printf("titulo:\n");
    getchar();

    fgets(livros[*qtd].titulo, 100, stdin);
    livros[*qtd].titulo[strcspn(livros[*qtd].titulo, "\n")] = '\0';

    printf("autor:\n");

    fgets(livros[*qtd].autor, 100, stdin);
    livros[*qtd].autor[strcspn(livros[*qtd].autor, "\n")] = '\0';

    printf("ano de publicacao:\n");

    if (scanf("%d", &livros[*qtd].ano) != 1) {
        limparentrada();
        printf("ano invalido! livro nao adicionado.\n");
        return;
    }

    livros[*qtd].disponivel = 1;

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

    struct livro livros[maximolivros];

    int qtd = 0;
    int opcao;
    int lido;

    // Recupera os dados salvos anteriormente
    carregar(livros, &qtd);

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
                adicionar(livros, &qtd);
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

    return 0;
}
