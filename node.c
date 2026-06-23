#include <stdio.h>
#include <stdlib.h>

#include "node.h"

tNode *node_construct(data_type value, tNode *next)
{
    tNode *n = (tNode *)malloc(sizeof(tNode));
    if (n == NULL)
    {
        printf("ERRO: ao aloca memoria de node!\n");
        exit(1);
    }

    n->value = value;
    n->next = next;
    return n;
}
void node_destroy(tNode *n)
{
    if (n != NULL)
    {
        free(n);
    }
}
