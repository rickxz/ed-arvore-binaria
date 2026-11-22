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

t_node* parse_node(char *expressao, int *posicao) {
    skip_spaces(expressao, posicao);
    if (expressao[*posicao] != '(') {
        return NULL;
    }
    (*posicao)++;
    skip_spaces(expressao, posicao);
    if (expressao[*posicao] == '\0') {
        return NULL;
    }
    if (expressao[*posicao] == ')') {
        (*posicao)++;
        return NULL;
    }
    t_node *node = create_node(expressao[*posicao]);
    if (node == NULL) {
        return NULL;
    }
    printf("debug: no %c\n", node->item);
    (*posicao)++;
    skip_spaces(expressao, posicao);
    if (expressao[*posicao] == ',') {
        (*posicao)++;
    }
    node->left = parse_node(expressao, posicao);
    skip_spaces(expressao, posicao);
    if (expressao[*posicao] == ',') {
        (*posicao)++;
    }
    node->right = parse_node(expressao, posicao);
    skip_spaces(expressao, posicao);
    if (expressao[*posicao] == ')') {
        (*posicao)++;
    }
    return node;
}

void build_tree(t_binary_tree *tree, char *expressao) {
    int posicao = 0;
    destroy_nodes(tree->root);
    tree->root = parse_node(expressao, &posicao);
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
