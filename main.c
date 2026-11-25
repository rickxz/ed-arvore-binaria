// Herick Victor Rodrigues | SC3038904
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"binary_tree.h"

void run_create(t_binary_tree *tree, char *argumento) {
    if (!build_tree(tree, argumento)) {
        printf("invalid\n");
    }
}

void run_height(t_binary_tree *tree, char *argumento) {
    int posicao = 0;
    skip_spaces(argumento, &posicao);
    char item = argumento[posicao];
    if (item == '\0') {
        printf("invalid\n");
        return;
    }
    int altura;
    if (!node_height(tree, item, &altura)) {
        printf("not found\n");
        return;
    }
    printf("%d\n", altura);
}

void run_command(t_binary_tree *tree, char *comando) {
    char argumento[1000];
    if (scanf("%999[^\n]", argumento) != 1) {
        argumento[0] = '\0';
    }

    if (strcmp(comando, "create") == 0) {
        run_create(tree, argumento);
    } else if (strcmp(comando, "pre") == 0) {
        print_pre_order(tree);
    } else if (strcmp(comando, "in") == 0) {
        print_in_order(tree);
    } else if (strcmp(comando, "post") == 0) {
        print_post_order(tree);
    } else if (strcmp(comando, "height") == 0) {
        run_height(tree, argumento);
    } else if (strcmp(comando, "print") == 0) {
        print_tree(tree);
    }
}

int main(int argc, char const *argv[]) {
    (void) argc;
    (void) argv;

    t_binary_tree *tree = create_tree();
    if (tree == NULL) {
        return 1;
    }

    char comando[16];
    while (scanf("%15s", comando) == 1 && strcmp(comando, "exit") != 0) {
        run_command(tree, comando);
    }

    destroy_tree(tree);
    return 0;
}
