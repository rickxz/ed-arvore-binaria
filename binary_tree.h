// Herick Victor Rodrigues | SC3038904
#ifndef BINARY_TREE_H
#define BINARY_TREE_H

typedef struct _node {
    char item;
    struct _node *left;
    struct _node *right;
} t_node;

typedef struct {
    t_node *root;
} t_binary_tree;

t_binary_tree* create_tree();
t_node* create_node(char);
void destroy_nodes(t_node*);
void destroy_tree(t_binary_tree*);

void skip_spaces(char*, int*);
t_node* parse_node(char*, int*);
void build_tree(t_binary_tree*, char*);

#endif
