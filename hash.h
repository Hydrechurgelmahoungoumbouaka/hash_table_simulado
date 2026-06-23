#ifndef _HASH_TABLA_H
#define _HASH_TABLA_H

// Inclui as funções e estruturas da lista encadeada usada nos buckets
#include "list.h"
#include "vector.h"

typedef struct HashTable tHashTable;
typedef struct HashTableIterator tHashTableIterator;

typedef int (*HashFunction)(tHashTable *, void *);
typedef int (*cmpFunction)(void *k1, void *k2);

// Estrutura que representa a tabela hash
struct HashTable
{
    ForwardList **listaBuckets; // Vetor de listas encadeadas, onde cada posição é um bucket
    HashFunction hash_fn;       // Função usada para calcular o índice da chave
    cmpFunction cmp_fn;         // Função usada para comparar duas chaves
    int table_size;             // Quantidade total de buckets existentes na tabela
    int n_elements;             // Quantidade de elementos armazenados na tabela
};
typedef struct HashTableIterator
{
    tHashTable *hash_table;
    int bucket_index;
    tNode *cur_node;
    int cur_element;
} tHashTableIterator;

// Estrutura que representa um elemento armazenado na tabela hash
typedef struct HashTableItem
{
    void *key; // Chave usada para identificar o elemento
    void *val; // Valor associado à chave

} tHashTableItem;

// Função que cria e inicializa uma nova tabela hash
// Recebe o tamanho da tabela, a função hash e a função de comparação
// Retorna um ponteiro para a tabela criada
tHashTable *hash_Table_construct(int table_size, HashFunction hash_fn, cmpFunction cmp_fn);

// Função que busca um elemento na tabela usando uma chave
// Retorna o valor associado à chave ou NULL caso não encontre
void *hash_table_get(tHashTable *h, void *key);

// Função responsável pela inserção de um novo par chave-valor
// Caso a chave já exista, atualiza o valor associado
// Retorna o valor inserido ou atualizado
void *hash_table_set(tHashTable *h, void *key, void *val);

// Função que remove um elemento da tabela
// Remove o par chave-valor e retorna o valor removido
// Retorna NULL caso a chave não exista
void *hash_table_pop(tHashTable *h, void *key);

// Função que retorna a quantidade de buckets existentes na tabela
int hash_table_size(tHashTable *h);

// Função que retorna a quantidade de elementos armazenados na tabela
int hash_table_num_elems(tHashTable *h);

// Função que libera toda a memória alocada pela tabela hash
// Libera buckets, elementos e a própria tabela
void hash_table_destroy(tHashTable *h);
// cria um novo iterador para a tabela hash
tHashTableIterator *hash_table_iterator(tHashTable *h);

// retorna 1 se o iterador chegou ao fim da tabela hash ou 0 caso contrario
int hash_table_iterator_is_over(tHashTableIterator *it);

// retorna o proximo par chave valor da tabela hash
tHashTableItem *hash_table_iterator_next(tHashTableIterator *it);

// desaloca o iterador da tabela hash
void hash_table_iterator_destroy(tHashTableIterator *it);
Vector *hash_to_vector(tHashTable *h);
#endif