#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CONTATOS 100
#define TAM_NOME 128
#define TAM_TEL 32
#define ARQUIVO_CSV "agenda.csv"

typedef struct {
    char nome[TAM_NOME + 1];
    char telefone[TAM_TEL + 1];
} Contato;

int validaTelefone(const char *tel) {
    /* formato esperado tem 16 caracteres
       ex: (021) 99204-1538 */
    if (strlen(tel) != 16) {
        return 0;
    }

    if (tel[0] != '(' ||
        !isdigit((unsigned char)tel[1]) ||
        !isdigit((unsigned char)tel[2]) ||
        !isdigit((unsigned char)tel[3]) ||
        tel[4] != ')' ||
        tel[5] != ' ' ||
        !isdigit((unsigned char)tel[6]) ||
        !isdigit((unsigned char)tel[7]) ||
        !isdigit((unsigned char)tel[8]) ||
        !isdigit((unsigned char)tel[9]) ||
        !isdigit((unsigned char)tel[10]) ||
        tel[11] != '-' ||
        !isdigit((unsigned char)tel[12]) ||
        !isdigit((unsigned char)tel[13]) ||
        !isdigit((unsigned char)tel[14]) ||
        !isdigit((unsigned char)tel[15])) {
        return 0;
    }

    return 1;
}

void limparBufferEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* descarta */
    }
}

void removerQuebraLinha(char *str) {
    size_t len = strlen(str);
    if (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[len - 1] = '\0';
    }
}

void carregarContatos(Contato contatos[], int *qtd) {
    FILE *f = fopen(ARQUIVO_CSV, "r");
    char linha[256];

    *qtd = 0;

    if (!f) {
        /* se o arquivo não existe ainda, começa vazio */
        return;
    }

    while (fgets(linha, sizeof(linha), f) != NULL && *qtd < MAX_CONTATOS) {
        char *nome = strtok(linha, ";");
        char *telefone = strtok(NULL, ";\n\r");

        if (nome && telefone) {
            strncpy(contatos[*qtd].nome, nome, TAM_NOME);
            contatos[*qtd].nome[TAM_NOME] = '\0';

            strncpy(contatos[*qtd].telefone, telefone, TAM_TEL);
            contatos[*qtd].telefone[TAM_TEL] = '\0';

            (*qtd)++;
        }
    }

    fclose(f);
}

void salvarContatos(Contato contatos[], int qtd) {
    FILE *f = fopen(ARQUIVO_CSV, "w");
    int i;

    if (!f) {
        printf("Erro ao abrir arquivo '%s' para escrita.\n", ARQUIVO_CSV);
        return;
    }

    for (i = 0; i < qtd; i++) {
        fprintf(f, "%s;%s\n", contatos[i].nome, contatos[i].telefone);
    }

    fclose(f);
    printf("Contatos salvos em '%s'.\n", ARQUIVO_CSV);
}

void novoContato(Contato contatos[], int *qtd) {
    char buffer[256];
    char tel[TAM_TEL + 1];

    if (*qtd >= MAX_CONTATOS) {
        printf("Agenda cheia (max %d contatos).\n", MAX_CONTATOS);
        return;
    }

    printf("Nome (max %d caracteres): ", TAM_NOME);
    limparBufferEntrada();
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        printf("Erro na leitura do nome.\n");
        return;
    }
    removerQuebraLinha(buffer);

    if ((int)strlen(buffer) == 0) {
        printf("Nome não pode ser vazio.\n");
        return;
    }

    strncpy(contatos[*qtd].nome, buffer, TAM_NOME);
    contatos[*qtd].nome[TAM_NOME] = '\0';

    do {
        printf("Telefone no formato (ddd) xxxxx-xxxx: ");
        if (fgets(tel, sizeof(tel), stdin) == NULL) {
            printf("Erro na leitura do telefone.\n");
            return;
        }
        removerQuebraLinha(tel);

        if (!validaTelefone(tel)) {
            printf("Telefone invalido! Use o formato (ddd) xxxxx-xxxx.\n");
        } else {
            break;
        }
    } while (1);

    strncpy(contatos[*qtd].telefone, tel, TAM_TEL);
    contatos[*qtd].telefone[TAM_TEL] = '\0';

    (*qtd)++;
    printf("Contato adicionado com sucesso.\n");
}

void exibirContatos(Contato contatos[], int qtd) {
    int i;

    if (qtd == 0) {
        printf("Nenhum contato cadastrado.\n");
        return;
    }

    printf("\n--- Lista de Contatos ---\n");
    for (i = 0; i < qtd; i++) {
        printf("%d) %s - %s\n", i + 1, contatos[i].nome, contatos[i].telefone);
    }
}

int menu(void) {
    int opcao;

    printf("\n=== AGENDA ZERO TO HERO ===\n");
    printf("1 - Novo contato\n");
    printf("2 - Exibir contatos\n");
    printf("3 - Salvar em arquivo CSV\n");
    printf("0 - Sair\n");
    printf("Escolha uma opcao: ");

    if (scanf("%d", &opcao) != 1) {
        limparBufferEntrada();
        return -1;
    }

    return opcao;
}

int main(void) {
    Contato contatos[MAX_CONTATOS];
    int qtdContatos = 0;
    int opcao;

    /* carrega contatos do arquivo no inicio do programa */
    carregarContatos(contatos, &qtdContatos);

    do {
        opcao = menu();

        switch (opcao) {
        case 1:
            novoContato(contatos, &qtdContatos);
            break;
        case 2:
            exibirContatos(contatos, qtdContatos);
            break;
        case 3:
            salvarContatos(contatos, qtdContatos);
            break;
        case 0:
            printf("Saindo...\n");
            break;
        case -1:
        default:
            printf("Opcao invalida.\n");
            break;
        }
    } while (opcao != 0);

    return 0;
}

