#include <stdio.h>
#include <stdlib.h>

#include "hash.h"
#include "list.h"
#include "node.h"
#include "vector.h"

tHashTable *hash_Table_construct(int table_size, HashFunction hash_fn, cmpFunction cmp_fn)
{
    tHashTable *h = malloc(sizeof(tHashTable));
    if (h == NULL)
    {
        printf("ERRO: ao alocar tabela hash\n");
        exit(1);
    }

    h->table_size = table_size;
    h->n_elements = 0;
    h->hash_fn = hash_fn;
    h->cmp_fn = cmp_fn;

    h->listaBuckets = (ForwardList **)malloc(table_size * sizeof(ForwardList *));

    if (h->listaBuckets == NULL)
    {
        printf("ERRO: ao alocar buckets\n");
        exit(1);
    }

    for (int i = 0; i < table_size; i++)
    {
        h->listaBuckets[i] = forward_list_construct();
    }

    return h;
}

void *hash_table_get(tHashTable *h, void *key)
{
    int hash_val = h->hash_fn(h, key);
    ForwardList *list = h->listaBuckets[hash_val];
    tNode *n = list->head;

    while (n != NULL)
    {
        tHashTableItem *item = (tHashTableItem *)n->value;
        if (!h->cmp_fn(key, item->key))
        {
            return item->val;
        }
        n = n->next;
    }

    return NULL;
}

void *hash_table_set(tHashTable *h, void *key, void *val)
{
    int hash_val = h->hash_fn(h, key);
    ForwardList *list = h->listaBuckets[hash_val];
    tNode *n = list->head;

    while (n != NULL)
    {
        tHashTableItem *item = (tHashTableItem *)n->value;

        if (!h->cmp_fn(key, item->key))
        {
            void *old_val = item->val;
            item->val = val;
            return old_val;
        }

        n = n->next;
    }

    tHashTableItem *new_item = (tHashTableItem *)malloc(sizeof(tHashTableItem));

    if (new_item == NULL)
    {
        printf("ERRO: ao alocar item\n");
        exit(1);
    }
    new_item->key = key;
    new_item->val = val;

    forward_list_push_front(list, new_item);
    h->n_elements++;

    return NULL;
}

void *hash_table_pop(tHashTable *h, void *key)
{
    int hash_val = h->hash_fn(h, key);
    ForwardList *list = h->listaBuckets[hash_val];

    if (list->head == NULL)
    {
        return NULL;
    }

    tHashTableItem *item = (tHashTableItem *)list->head->value;

    if (!h->cmp_fn(item->key, key))
    {
        void *value_removed = item->val;
        tNode *tmp = list->head;
        list->head = tmp->next;

        free(item);
        node_destroy(tmp);
        list->size--;
        h->n_elements--;
        return value_removed;
    }

    tNode *prev = list->head;
    tNode *cur = list->head->next;

    while (cur != NULL)
    {
        item = (tHashTableItem *)cur->value;

        if (!h->cmp_fn(item->key, key))
        {
            void *value_removed = item->val;

            prev->next = cur->next;

            free(item);
            node_destroy(cur);

            list->size--;
            h->n_elements--;
            return value_removed;
        }

        prev = cur;
        cur = cur->next;
    }

    return NULL;
}

int hash_table_size(tHashTable *h)
{
    return h->table_size;
}

int hash_table_num_elems(tHashTable *h)
{
    return h->n_elements;
}

void hash_table_destroy(tHashTable *h)
{
    if (h == NULL)
        return;

    for (int i = 0; i < h->table_size; i++)
    {
        ForwardList *list = h->listaBuckets[i];

        tNode *n = list->head;

        while (n != NULL)
        {
            tNode *next = n->next;

            tHashTableItem *item =
                (tHashTableItem *)n->value;

            free(item->key);
            free(item->val);

            free(item);
            free(n);

            n = next;
        }

        free(list);
    }

    free(h->listaBuckets);
    free(h);
}

tHashTableIterator *hash_table_iterator(tHashTable *h)
{
    tHashTableIterator *it = (tHashTableIterator *)malloc(sizeof(tHashTableIterator));

    if (it == NULL)
    {
        printf("ERRO: ao alocar memoria de Iterator!\n");
        exit(1);
    }

    it->hash_table = h;
    it->bucket_index = 0;
    it->cur_element = 0;

    it->cur_node = h->listaBuckets[0]->head;
    return it;
}

int hash_table_iterator_is_over(tHashTableIterator *it)
{
    return (it->cur_element == it->hash_table->n_elements);
}

tHashTableItem *hash_table_iterator_next(tHashTableIterator *it)
{
    if (it->cur_node != NULL)
    {
        tHashTableItem *item = (tHashTableItem *)it->cur_node->value;
        it->cur_node = it->cur_node->next;
        it->cur_element++;
        return item;
    }

    while (it->bucket_index < it->hash_table->table_size)
    {
        ForwardList *list = it->hash_table->listaBuckets[it->bucket_index];
        it->bucket_index++;

        if (list->head != NULL)
        {
            tHashTableItem *item = (tHashTableItem *)list->head->value;
            it->cur_node = list->head->next;
            it->cur_element++;
            return item;
        }
    }

    return NULL;
}

void hash_table_iterator_destroy(tHashTableIterator *it)
{
    free(it);
}

Vector *hash_to_vector(tHashTable *h)
{
    Vector *v = vector_construct();
    tHashTableIterator *it = hash_table_iterator(h);
    while (!hash_table_iterator_is_over(it))
    {
        tHashTableItem *item = hash_table_iterator_next(it);
        vector_push_back(v, item);
    }
    hash_table_iterator_destroy(it);
    return v;
}