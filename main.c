// Herick Victor Rodrigues | SC3038904
#include<stdio.h>
#include<stdlib.h>
#include"binary_tree.h"

int main(int argc, char const *argv[]) {
    (void) argc;
    (void) argv;

    t_binary_tree *tree = create_tree();
    if (tree == NULL) {
        return 1;
    }

    destroy_tree(tree);
    return 0;
}
