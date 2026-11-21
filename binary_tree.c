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
