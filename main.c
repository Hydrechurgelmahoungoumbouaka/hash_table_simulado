#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "vector.h"
#include "list.h"
#include "node.h"
#include "hash.h"

int hash_fn(tHashTable *h, void *data)
{
    char *str = (char *)data;

    int hash = 0;
    int base = 127;

    for (int i = 0; str[i] != '\0'; i++)
    {
        hash = (hash * base + str[i]) % hash_table_size(h);
    }

    return hash;
}

int cmp_str(void *a, void *b)
{
    return strcmp((char *)a, (char *)b);
}

int cmp_vector(void *a, void *b)
{
    tHashTableItem *item_a = (tHashTableItem *)a;
    tHashTableItem *item_b = (tHashTableItem *)b;

    return strcmp((char *)item_a->key, (char *)item_b->key);
}

int main(void)
{
    int n;
    scanf("%d", &n);
    tHashTable *h = hash_Table_construct(n, hash_fn, cmp_str);

    for (int i = 0; i < n; i++)
    {
        char *str = (char *)malloc(30 * sizeof(char));
        scanf("%29s", str);
        int *freq = (int *)hash_table_get(h, str);

        if (freq == NULL)
        {
            int *new_freq = malloc(sizeof(int));
            *new_freq = 1;
            hash_table_set(h, str, new_freq);
        }
        else
        {
            (*freq)++;
            free(str);
        }
    }

    Vector *v = hash_to_vector(h);
    vector_sort(v, cmp_vector);
    for (int i = 0; i < vector_size(v); i++)
    {
        tHashTableItem *item = (tHashTableItem *)vector_get(v, i);

        printf("%s %d\n", (char *)item->key, *(int *)item->val);
    }
    vector_destroy(v);
    hash_table_destroy(h);
    return 0;
}