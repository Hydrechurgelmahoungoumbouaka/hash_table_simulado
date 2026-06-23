#ifndef _NODE_H
#define _NODE_H

typedef void *data_type;

typedef struct Node
{
    data_type value;
    struct Node *next;

} tNode;

tNode *node_construct(data_type value, tNode *next);
void node_destroy(tNode *n);
#endif