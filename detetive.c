#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 20

// ------------------ ESTRUTURA DA MANSÃO (ÁRVORE BINÁRIA) -------------------

typedef struct Sala {
    char nome[50];
    char pista[50]; // pode estar vazia
    struct Sala *esq, *dir;
} Sala;

Sala* criarSala(char *nome, char *pista, Sala *esq, Sala *dir) {
    Sala *nova = (Sala*) malloc(sizeof(Sala));
    strcpy(nova->nome, nome);
    strcpy(nova->pista, pista);
    nova->esq = esq;
    nova->dir = dir;
    return nova;
}

// ------------------ ÁRVORE BST PARA PISTAS COLETADAS -----------------------

typedef struct BST {
    char pista[50];
    struct BST *esq, *dir;
} BST;

BST* inserirBST(BST *root, char *p) {
    if(root == NULL) {
        root = (BST*) malloc(sizeof(BST));
        strcpy(root->pista, p);
        root->esq = root->dir = NULL;
    } else if(strcmp(p, root->pista) < 0)
        root->esq = inserirBST(root->esq, p);
    else if(strcmp(p, root->pista) > 0)
        root->dir = inserirBST(root->dir, p);
    return root;
}

void emOrdem(BST *root) {
    if(root != NULL) {
        emOrdem(root->esq);
        printf("- %s\n", root->pista);
        emOrdem(root->dir);
    }
}

// ------------------ TABELA HASH (PISTA → SUSPEITO) -------------------------

typedef struct HashNode {
    char pista[50];
    char suspeito[50];
    struct HashNode *next;
} HashNode;

HashNode* hashTable[HASH_SIZE];

int hash(char *key) {
    int sum = 0;
    for(int i=0; key[i]; i++) sum += key[i];
    return sum % HASH_SIZE;
}

void inserirHash(char *pista, char *suspeito) {
    int h = hash(pista);
    HashNode *novo = (HashNode*) malloc(sizeof(HashNode));
    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);
    novo->next = hashTable[h];
    hashTable[h] = novo;
}

char* buscarSuspeito(char *pista) {
    int h = hash(pista);
    HashNode *aux = hashTable[h];
    while(aux) {
        if(strcmp(aux->pista, pista)==0)
            return aux->suspeito;
        aux = aux->next;
    }
    return NULL;
}

// ------------------ FUNÇÃO PRINCIPAL (EXPLORAÇÃO) --------------------------

int main() {

    // Mapa automático da mansão
    Sala *s5 = criarSala("Biblioteca", "Copo de veneno", NULL, NULL);
    Sala *s6 = criarSala("Jardim", "Luvas sujas de terra", NULL, NULL);
    Sala *s3 = criarSala("Escritório", "Bilhete ameaçador", s5, s6);

    Sala *s4 = criarSala("Cozinha", "Faca ensanguentada", NULL, NULL);
    Sala *s2 = criarSala("Sala de Estar", "Relógio quebrado", NULL, s4);

    Sala *hall = criarSala("Hall de Entrada", "Pegadas molhadas", s2, s3);

    // Liga pistas → suspeitos
    inserirHash("Pegadas molhadas", "Sr. Black");
    inserirHash("Relógio quebrado", "Dona Rose");
    inserirHash("Faca ensanguentada", "Sr. Black");
    inserirHash("Bilhete ameaçador", "Srta. Violet");
    inserirHash("Copo de veneno", "Dona Rose");
    inserirHash("Luvas sujas de terra", "Dona Rose");

    BST *pistasColetadas = NULL;
    Sala *atual = hall;
    char op;

    printf("\n===== DETECTIVE QUEST =====\n");
    printf("Investigue a mansão em busca de pistas!\n\n");

    // exploração
    while(atual != NULL) {
        printf("\nVocê está em: *** %s ***\n", atual->nome);

        if(strlen(atual->pista) > 0) {
            printf("🔎 Pista encontrada: %s\n", atual->pista);
            pistasColetadas = inserirBST(pistasColetadas, atual->pista);
        }

        if(atual->esq == NULL && atual->dir == NULL) {
            printf("\nFim do caminho!\n");
            break;
        }

        printf("\nEscolha o caminho:\n");
        printf("(e) Esquerda | (d) Direita | (s) Sair\n> ");
        scanf(" %c", &op);

        if(op=='e') atual = atual->esq;
        else if(op=='d') atual = atual->dir;
        else if(op=='s') break;
        else printf("Opção inválida!\n");
    }

    // Exibir pistas coletadas
    printf("\n===== PISTAS COLETADAS =====\n");
    emOrdem(pistasColetadas);

    // acusação
    char acusado[50];
    int count = 0;

    printf("\nQuem é o culpado? ");
    scanf(" %[^\n]", acusado);

    // contar quantas pistas apontam para ele
    void contar(BST *node) {
        if(node) {
            char *sus = buscarSuspeito(node->pista);
            if(sus && strcmp(sus, acusado)==0) count++;
            contar(node->esq);
            contar(node->dir);
        }
    } contar(pistasColetadas);

    printf("\n===== VEREDICTO =====\n");
    if(count >= 2)
        printf("🎉 Você acertou! %s foi o culpado com %d evidências.\n", acusado, count);
    else
        printf("❌ Acusação fraca. %s não possui provas suficientes.\n", acusado);

    return 0;
}
