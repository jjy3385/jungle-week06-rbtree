#include "rbtree.h"
#include "stdio.h"
int main(int argc, char *argv[]) {
    
    rbtree *t = new_rbtree();
    node_t *p = NULL;
    p = rbtree_insert(t,10);

    printf("%d \n", p->key);
    printf("%s \n", (p->color)?"BLACK":"RED");

    p = rbtree_insert(t,20);

    printf("%d \n", p->key);
    printf("%s \n", (p->color)?"BLACK":"RED");
    
    
    p = rbtree_insert(t,30);

    printf("%d \n", p->key);
    printf("%s \n", (p->color)?"BLACK":"RED");   

    p = rbtree_insert(t,40);

    printf("%d \n", p->key);
    printf("%s \n", (p->color)?"BLACK":"RED");   


}