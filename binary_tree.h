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
int consume(char*, int*, char);
int parse_item(char*, int*, char*);
int parse_children(char*, int*, t_node*);
int parse_node(char*, int*, t_node**);
int build_tree(t_binary_tree*, char*);

void print_tree_rec(t_node*, int);
void print_tree(t_binary_tree*);

void visit(t_node*, int*);
void pre_order(t_node*, int*);
void in_order(t_node*, int*);
void post_order(t_node*, int*);
void print_pre_order(t_binary_tree*);
void print_in_order(t_binary_tree*);
void print_post_order(t_binary_tree*);

t_node* find_node(t_node*, char);
int height(t_node*);
int node_height(t_binary_tree*, char, int*);

#endif
