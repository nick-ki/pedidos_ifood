#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "pedido.h"
#include "fila.h"
#include "lista.h"
#include "pilha.h"

// CARDAPIO COM PREÇOS =--------------------------------------------------------------------

typedef struct {
    const char *nome;
    float preco;
} ItemCardapio;

#define NUM_PRODUTOS    5
#define NUM_ADICIONAIS  5
#define OPCAO_ADICIONAIS (NUM_PRODUTOS + 1)   //adicionais - 6
#define QTD_MIN 1
#define QTD_MAX 10

static const ItemCardapio PRODUTOS[NUM_PRODUTOS] = {
    {"Hamburguer",   19.99f},
    {"Batata frita", 11.50f},
    {"Refrigerante",  5.00f},
    {"Suco",          7.00f},
    {"Agua",          2.50f}
};

static const ItemCardapio ADICIONAIS[NUM_ADICIONAIS] = {
    {"Queijo", 2.00f},
    {"Bacon",  2.50f},
    {"Molho",  2.50f},
    {"Salada", 1.00f},
    {"Picles", 2.00f}
};

//entrada de dados ---------------------------------------------------------------------------------------------

static int ler_linha(char *dest, size_t tam) {
    if (fgets(dest, (int) tam, stdin) == NULL) return 0;
    char *nl = strchr(dest, '\n');
    if (nl != NULL) *nl = '\0';
    else { int c; while ((c = getchar()) != '\n' && c != EOF) ; }  //descarta o excesso
    return 1;
}

static int ler_texto(const char *msg, char *dest, size_t tam) {
    do {
        printf("%s", msg);
        if (!ler_linha(dest, tam)) return 0;
    } while (dest[0] == '\0');
    return 1;
}

//NOME VALIDO: apenas letras, nada de virgula, numeros, etc...---------------------------
static int nome_valido(const char *s) {
    int tem_letra = 0;

    for (; *s != '\0'; s++) {
        unsigned char c = (unsigned char) *s;
        if (isalpha(c) || c >= 128)
            tem_letra = 1;
        else if (c != ' ' && c != '-' && c != '\'')
            return 0;
    }
    return tem_letra;
}

static int ler_nome(const char *msg, char *dest, size_t tam) {
    while (1) {
        if (!ler_texto(msg, dest, tam)) return 0;
        if (nome_valido(dest)) return 1;
        printf("  Nome invalido: use apenas letras (sem numeros ou simbolos).\n");
    }
}

static int ler_int(const char *msg, int *valor) {
    char buf[32];
    char *fim;
    while (1) {
        printf("%s", msg);
        if (!ler_linha(buf, sizeof buf)) return 0;
        long v = strtol(buf, &fim, 10);
        if (fim != buf && *fim == '\0') { *valor = (int) v; return 1; }
        printf("  Valor invalido, digite um numero inteiro.\n");
    }
}

//Le um inteiro e so aceita se estiver entre MIN E MAX --------------------------------------------------------------------------------
static int ler_faixa(const char *msg, int min, int max, int *valor) {
    while (1) {
        if (!ler_int(msg, valor)) return 0;
        if (*valor >= min && *valor <= max) return 1;
        printf("  Digite um numero entre %d e %d.\n", min, max);
    }
}

//Le um CEP: exatamente 8 digitos, sem hifen. Repete ate ser valido--------------------------------------------------------

static int ler_cep(const char *msg, char *dest) {
    char buf[32];

    while (1) {
        printf("%s", msg);
        if (!ler_linha(buf, sizeof buf)) return 0;

        size_t tam = strlen(buf);
        int so_digitos = 1;
        for (size_t i = 0; i < tam; i++)
            if (!isdigit((unsigned char) buf[i])) so_digitos = 0;

        if (tam == 8 && so_digitos) {
            memcpy(dest, buf, 8);      //8digitos
            dest[8] = '\0';
            return 1;
        }
        printf("  CEP invalido: digite exatamente 8 numeros (sem hifen nem espacos).\n");
    }
}

//Le uma selecao multipla, como "1,3" ou "2, 4, 5".----------------------------
static int ler_selecao(const char *msg, int max, int sel[]) {
    char buf[64];

    while (1) {
        for (int i = 0; i <= max; i++) sel[i] = 0;

        printf("%s", msg);
        if (!ler_linha(buf, sizeof buf)) return -1;

        int total = 0;
        int tem_zero = 0;
        int valido = 1;

        char *token = strtok(buf, ", ;");
        while (token != NULL && valido) {
            char *fim;
            long n = strtol(token, &fim, 10);

            if (*fim != '\0' || n < 0 || n > max) {
                printf("  Opcao invalida: \"%s\". Use numeros de 0 a %d separados por virgula.\n",
                       token, max);
                valido = 0;
            } else if (n == 0) {
                tem_zero = 1;
            } else if (!sel[n]) {          //se repetida ("1,1") conta uma vez so
                sel[n] = 1;
                total++;
            }
            token = strtok(NULL, ", ;");
        }

        if (!valido) continue;
        if (total == 0 && !tem_zero) { printf("  Digite pelo menos uma opcao.\n"); continue; }
        if (total > 0 && tem_zero)   { printf("  O 0 deve ser digitado sozinho.\n"); continue; }

        return total;
    }
}

//menus=------------------------------------------------------------------------------------------

static void imprime_menu_produtos(void) {
    printf("\n===== MENU =====\n");
    for (int i = 0; i < NUM_PRODUTOS; i++) {
        char preco[24];
        formata_reais(PRODUTOS[i].preco, preco, sizeof preco);
        printf("%d - %-14s R$ %6s\n", i + 1, PRODUTOS[i].nome, preco);
    }
    printf("%d - adicionais\n", OPCAO_ADICIONAIS);
    printf("0 - cancelar\n");
    printf("(varios itens: separe por virgula, ex: 1,3)\n");
}

static void imprime_menu_adicionais(void) {
    printf("\n====== ADICIONAIS ======\n");
    for (int i = 0; i < NUM_ADICIONAIS; i++) {
        char preco[24];
        formata_reais(ADICIONAIS[i].preco, preco, sizeof preco);
        printf("%d - %-8s R$ %5s\n", i + 1, ADICIONAIS[i].nome, preco);
    }
    printf("0 - cancelar\n");
    printf("(varios itens: separe por virgula, ex: 1,3)\n");
}

//acrescenta "2x Hamburguer" ao texto dos itens--------------------------------------
static void anexa_item(char *itens, size_t tam, int qtd, const char *nome, const char *sufixo) {
    size_t len = strlen(itens);
    if (len >= tam - 1) return;
    snprintf(itens + len, tam - len, "%s%dx %s%s", len > 0 ? ", " : "", qtd, nome, sufixo);
}

// Imprime o texto "2x Hamburguer, 1x Suco" com um item por linha-------------------------------------------------------
static void imprime_itens_em_linhas(const char *itens) {
    const char *inicio = itens;
    int primeira = 1;

    while (*inicio != '\0') {
        const char *sep = strstr(inicio, ", ");
        int tam = (sep != NULL) ? (int) (sep - inicio) : (int) strlen(inicio);

        printf("%s%.*s\n", primeira ? "  Pedido: " : "          ", tam, inicio);
        primeira = 0;

        if (sep == NULL) break;
        inicio = sep + 2;
    }
}

//operação--------------------------------------------------

static void novo_pedido(Fila *fila, int *proximo_id) {
    Pedido p;
    int sel_prod[OPCAO_ADICIONAIS + 1];
    int sel_adic[NUM_ADICIONAIS + 1];
    int qtd_prod[NUM_PRODUTOS + 1] = {0};
    int qtd_adic[NUM_ADICIONAIS + 1] = {0};
    char msg[80];

    p.id = *proximo_id;
    p.cep[0] = '\0';
    if (!ler_nome("Nome do cliente: ", p.cliente, sizeof p.cliente)) return;

    //escolha dos itens--------------------------------------
    while (1) {
        memset(sel_adic, 0, sizeof sel_adic);

        imprime_menu_produtos();
        int n = ler_selecao("Opcao: ", OPCAO_ADICIONAIS, sel_prod);
        if (n <= 0) {
            printf("Pedido cancelado.\n");
            return;
        }

        int n_adic = 0;
        if (sel_prod[OPCAO_ADICIONAIS]) {
            imprime_menu_adicionais();
            n_adic = ler_selecao("Opcao: ", NUM_ADICIONAIS, sel_adic);
            if (n_adic < 0) return;
        }

        int n_produtos = n - (sel_prod[OPCAO_ADICIONAIS] ? 1 : 0);
        if (n_produtos + n_adic > 0) break;

        printf("Nenhum item foi escolhido. Voltando ao menu.\n");
    }

    //quantidade de cada item escolhido ----------------------------------------
    printf("\n");
    for (int i = 1; i <= NUM_PRODUTOS; i++) {
        if (!sel_prod[i]) continue;
        snprintf(msg, sizeof msg, "Quantidade de %s (%d a %d): ", PRODUTOS[i - 1].nome, QTD_MIN, QTD_MAX);
        if (!ler_faixa(msg, QTD_MIN, QTD_MAX, &qtd_prod[i])) return;
    }
    for (int i = 1; i <= NUM_ADICIONAIS; i++) {
        if (!sel_adic[i]) continue;
        snprintf(msg, sizeof msg, "Quantidade de %s (adicional) (%d a %d): ", ADICIONAIS[i - 1].nome, QTD_MIN, QTD_MAX);
        if (!ler_faixa(msg, QTD_MIN, QTD_MAX, &qtd_adic[i])) return;
    }

    //calcula o total-------------------------------------
    float total = 0.0f;
    p.itens[0] = '\0';

    printf("\n--- Resumo do pedido ---\n");
    printf("  Cliente: %s\n", p.cliente);
    for (int i = 1; i <= NUM_PRODUTOS; i++) {
        if (qtd_prod[i] == 0) continue;
        float subtotal = qtd_prod[i] * PRODUTOS[i - 1].preco;
        total += subtotal;
        char preco_txt[24], sub_txt[24];
        formata_reais(PRODUTOS[i - 1].preco, preco_txt, sizeof preco_txt);
        formata_reais(subtotal, sub_txt, sizeof sub_txt);
        printf("  %2dx %-14s R$ %6s cada = R$ %7s\n",
               qtd_prod[i], PRODUTOS[i - 1].nome, preco_txt, sub_txt);
        anexa_item(p.itens, sizeof p.itens, qtd_prod[i], PRODUTOS[i - 1].nome, "");
    }
    for (int i = 1; i <= NUM_ADICIONAIS; i++) {
        if (qtd_adic[i] == 0) continue;
        float subtotal = qtd_adic[i] * ADICIONAIS[i - 1].preco;
        total += subtotal;
        char preco_txt[24], sub_txt[24];
        formata_reais(ADICIONAIS[i - 1].preco, preco_txt, sizeof preco_txt);
        formata_reais(subtotal, sub_txt, sizeof sub_txt);
        printf("  %2dx %-14s R$ %6s cada = R$ %7s\n",
               qtd_adic[i], ADICIONAIS[i - 1].nome, preco_txt, sub_txt);
        anexa_item(p.itens, sizeof p.itens, qtd_adic[i], ADICIONAIS[i - 1].nome, " (adic.)");
    }
    char total_txt[24];
    formata_reais(total, total_txt, sizeof total_txt);
    printf("  TOTAL: R$ %s\n\n", total_txt);
    p.valor = total;

    //coloca na fila--------------------------------------------------------------------------------
    if (fila_enfileira(fila, p)) {
        printf("Pedido #%03d registrado e colocado na fila (%d aguardando).\n",
               p.id, fila->tamanho);
        (*proximo_id)++;
    } else {
        printf("Erro: memoria insuficiente.\n");
    }
}

static void preparar_pedido(Fila *fila, Lista *concluidos) {
    if (fila_vazia(fila)) {
        printf("Nao ha pedidos aguardando preparo.\n");
        return;
    }

    //pede o CEP ANTES de tirar o pedido da fila: se der erro na leitura, nada se perde -----------------------------------------------------
    char cep[9];
    printf("====== ENDERECO DE ENTREGA ======\n");
    if (!ler_cep("Cep: ", cep)) return;

    Pedido p;
    fila_desenfileira(fila, &p);
    snprintf(p.cep, sizeof p.cep, "%s", cep);
    lista_insere_final(concluidos, p);

    printf("\n====== ENTREGA EM ATE 40 MINUTOS ======\n");
    printf("Pedido #%03d\n", p.id);
    printf("  Cliente: %s\n", p.cliente);
    printf("  CEP: %s\n", p.cep);
    imprime_itens_em_linhas(p.itens);
    printf("\nPedido #%03d preparado e movido para os concluidos.\n", p.id);
}

static void cancelar_pedido(Fila *fila, Pilha *cancelados) {
    if (fila_vazia(fila)) {
        printf("Nao ha pedidos na fila para cancelar.\n");
        return;
    }
    printf("Pedidos na fila:\n");
    fila_imprime(fila);

    int id;
    if (!ler_int("ID do pedido a cancelar: ", &id)) return;

    Pedido p;
    if (fila_remove_por_id(fila, id, &p)) {
        pilha_empilha(cancelados, p);
        printf("Pedido #%03d cancelado e registrado no historico.\n", p.id);
    } else {
        printf("Pedido #%03d nao esta na fila (pode ja ter sido preparado).\n", id);
    }
}

static void reverter_cancelamento(Fila *fila, Pilha *cancelados) {
    Pedido p;
    if (!pilha_desempilha(cancelados, &p)) {
        printf("Nao ha cancelamentos para reverter.\n");
        return;
    }
    fila_enfileira(fila, p);   // volta para o FIM da fila
    printf("Cancelamento do pedido #%03d revertido: voltou ao fim da fila.\n", p.id);
}

static void buscar_concluido(const Lista *concluidos) {
    int id;
    if (!ler_int("ID do pedido: ", &id)) return;
    Pedido *p = lista_busca(concluidos, id);
    if (p != NULL) {
        printf("Pedido concluido encontrado:\n");
        pedido_imprime(p);
    } else {
        printf("Pedido #%03d nao esta entre os concluidos.\n", id);
    }
}

static void menu(void) {
    printf("\n===== SISTEMA DE PEDIDOS =====\n");
    printf("1 - Novo pedido\n");
    printf("2 - Preparar proximo pedido\n");
    printf("3 - Cancelar pedido\n");
    printf("4 - Reverter ultimo cancelamento\n");
    printf("5 - Listar fila de espera\n");
    printf("6 - Listar pedidos concluidos\n");
    printf("7 - Listar historico de cancelamentos\n");
    printf("8 - Buscar pedido concluido por ID\n");
    printf("0 - Sair\n");
}

int main(void) {
    Fila  fila;
    Lista concluidos;
    Pilha cancelados;
    int proximo_id = 1;
    int opcao = -1;

    fila_inicializa(&fila);
    lista_inicializa(&concluidos);
    pilha_inicializa(&cancelados);

    while (opcao != 0) {
        menu();
        if (!ler_int("Opcao: ", &opcao)) break;

        printf("\n");
        switch (opcao) {
            case 1: novo_pedido(&fila, &proximo_id);               break;
            case 2: preparar_pedido(&fila, &concluidos);           break;
            case 3: cancelar_pedido(&fila, &cancelados);           break;
            case 4: reverter_cancelamento(&fila, &cancelados);     break;
            case 5:
                printf("--- Fila de espera (%d) ---\n", fila.tamanho);
                fila_imprime(&fila);
                break;
            case 6: {
                char faturado[24];
                formata_reais(lista_total_faturado(&concluidos), faturado, sizeof faturado);
                printf("--- Pedidos concluidos (%d) ---\n", concluidos.tamanho);
                lista_imprime(&concluidos);
                printf("  Total faturado: R$ %s\n", faturado);
                break;
            }
            case 7:
                printf("--- Historico de cancelamentos (%d), do mais recente ---\n",
                       cancelados.tamanho);
                pilha_imprime(&cancelados);
                break;
            case 8: buscar_concluido(&concluidos);                 break;
            case 0: printf("Encerrando...\n");                     break;
            default: printf("Opcao invalida.\n");
        }
    }

    fila_libera(&fila);
    lista_libera(&concluidos);
    pilha_libera(&cancelados);
    return 0;
}
