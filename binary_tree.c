// Herick Victor Rodrigues | SC3038904
#include<stdio.h>
#include<stdlib.h>
#include"binary_tree.h"

t_binary_tree* create_tree() {
    t_binary_tree *tree = malloc(sizeof(t_binary_tree));
    if (tree == NULL) {
        return NULL;
    }
    tree->root = NULL;
    return tree;
}

t_node* create_node(char item) {
    t_node *node = malloc(sizeof(t_node));
    if (node == NULL) {
        return NULL;
    }
    node->item = item;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void destroy_nodes(t_node *node) {
    if (node == NULL) {
        return;
    }
    destroy_nodes(node->left);
    destroy_nodes(node->right);
    free(node);
}

void destroy_tree(t_binary_tree *tree) {
    if (tree == NULL) {
        return;
    }
    destroy_nodes(tree->root);
    free(tree);
}

void skip_spaces(char *expressao, int *posicao) {
    while (expressao[*posicao] == ' ') {
        (*posicao)++;
    }
}

int consume(char *expressao, int *posicao, char esperado) {
    skip_spaces(expressao, posicao);
    if (expressao[*posicao] != esperado) {
        return 0;
    }
    (*posicao)++;
    return 1;
}

int parse_item(char *expressao, int *posicao, char *item) {
    skip_spaces(expressao, posicao);
    char c = expressao[*posicao];
    if (c == '\0' || c == '(' || c == ')' || c == ',') {
        return 0;
    }
    *item = c;
    (*posicao)++;
    return 1;
}

int parse_children(char *expressao, int *posicao, t_node *node) {
    return consume(expressao, posicao, ',') && parse_node(expressao, posicao, &node->left)
        && consume(expressao, posicao, ',') && parse_node(expressao, posicao, &node->right);
}

// O nó já fica ligado ao pai antes de ler os filhos, porque se a expressão quebrar no meio dá pra liberar tudo a partir da raiz.
int parse_node(char *expressao, int *posicao, t_node **node) {
    *node = NULL;
    if (!consume(expressao, posicao, '(')) {
        return 0;
    }
    if (consume(expressao, posicao, ')')) {
        return 1;
    }
    char item;
    if (!parse_item(expressao, posicao, &item)) {
        return 0;
    }
    *node = create_node(item);
    if (*node == NULL) {
        return 0;
    }
    if (!parse_children(expressao, posicao, *node)) {
        return 0;
    }
    return consume(expressao, posicao, ')');
}

// A árvore antiga só é trocada quando a expressão é válida, assim um create errado não perde a árvore que já existia.
int build_tree(t_binary_tree *tree, char *expressao) {
    int posicao = 0;
    t_node *raiz;
    int valida = parse_node(expressao, &posicao, &raiz);
    skip_spaces(expressao, &posicao);
    if (!valida || expressao[posicao] != '\0') {
        destroy_nodes(raiz);
        return 0;
    }
    destroy_nodes(tree->root);
    tree->root = raiz;
    return 1;
}

void print_tree_rec(t_node *node, int nivel) {
    if (node == NULL) {
        return;
    }
    print_tree_rec(node->right, nivel + 1);
    for (int i = 0; i < nivel; i++) {
        printf("   ");
    }
    printf("%c\n", node->item);
    print_tree_rec(node->left, nivel + 1);
}

void print_tree(t_binary_tree *tree) {
    print_tree_rec(tree->root, 0);
}

// O contador existe só pra não sobrar espaço no começo da linha, já que a saída tem que bater com a do enunciado.
void visit(t_node *node, int *contador) {
    if (*contador > 0) {
        printf(" ");
    }
    printf("%c", node->item);
    (*contador)++;
}

void pre_order(t_node *node, int *contador) {
    if (node == NULL) {
        return;
    }
    visit(node, contador);
    pre_order(node->left, contador);
    pre_order(node->right, contador);
}

void in_order(t_node *node, int *contador) {
    if (node == NULL) {
        return;
    }
    in_order(node->left, contador);
    visit(node, contador);
    in_order(node->right, contador);
}

void post_order(t_node *node, int *contador) {
    if (node == NULL) {
        return;
    }
    post_order(node->left, contador);
    post_order(node->right, contador);
    visit(node, contador);
}

void print_pre_order(t_binary_tree *tree) {
    int contador = 0;
    pre_order(tree->root, &contador);
    printf("\n");
}

void print_in_order(t_binary_tree *tree) {
    int contador = 0;
    in_order(tree->root, &contador);
    printf("\n");
}

void print_post_order(t_binary_tree *tree) {
    int contador = 0;
    post_order(tree->root, &contador);
    printf("\n");
}

t_node* find_node(t_node *node, char item) {
    if (node == NULL || node->item == item) {
        return node;
    }
    t_node *encontrado = find_node(node->left, item);
    if (encontrado != NULL) {
        return encontrado;
    }
    return find_node(node->right, item);
}

// A altura conta arestas, então a árvore vazia fica com -1 e a folha com 0.
int height(t_node *node) {
    if (node == NULL) {
        return -1;
    }
    int esquerda = height(node->left);
    int direita = height(node->right);
    return 1 + (esquerda > direita ? esquerda : direita);
}

int node_height(t_binary_tree *tree, char item, int *altura) {
    t_node *node = find_node(tree->root, item);
    if (node == NULL) {
        return 0;
    }
    *altura = height(node);
    return 1;
}
