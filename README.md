# Tabela Hash em C

## Descrição

Este projeto implementa uma estrutura de dados do tipo **Tabela Hash** utilizando a linguagem C.

A tabela hash permite armazenar e buscar dados de forma eficiente utilizando uma função de dispersão (hash), que transforma uma chave em um índice da tabela.

O projeto possui operações de inserção, busca, remoção e tratamento de colisões.

## Funcionalidades

- Criação da tabela hash
- Inserção de elementos
- Busca de elementos pela chave
- Remoção de elementos
- Impressão da tabela
- Tratamento de colisões

## Conceitos utilizados

- Estruturas (`struct`)
- Ponteiros
- Alocação dinâmica de memória (`malloc` e `free`)
- Funções hash
- Listas encadeadas para tratamento de colisões

## Tratamento de colisões

Quando duas chaves diferentes geram o mesmo índice na tabela, ocorre uma colisão.

Neste projeto, as colisões são tratadas utilizando **encadeamento separado**, onde cada posição da tabela possui uma lista ligada de elementos.

Exemplo:
