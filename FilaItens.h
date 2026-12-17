#ifndef FILAITENS_H
#define FILAITENS_H

#include <string>
#include "Item.h"

// Fila de itens (o mais antigo sai primeiro), feita com uma lista ligada simples e sem colecoes da
// biblioteca standard: so ocupa memoria para os itens que la estao. Cada no (NoItem) guarda o ponteiro
// para o item e o instante em que entrou, para um item nunca andar mais de uma posicao por instante.
// A fila e dona dos itens que tem: apaga os que ainda la estiverem quando e destruida.
// Usada pela Perfuradora, pelo Transportador e pela Oficina.
class FilaItens {
private:
    struct NoItem {
        Item* item;
        int instante;      // instante em que entrou
        NoItem* proximo;
    };

    NoItem* primeiro;      // o item que la esta ha mais tempo
    NoItem* ultimo;
    int numero;

    FilaItens(const FilaItens&);               // nao se pode copiar (usa-se copiaDe)
    FilaItens& operator=(const FilaItens&);

public:
    FilaItens();
    ~FilaItens();

    void copiaDe(const FilaItens& outra);      // acrescenta copias dos itens de outra, pela mesma ordem e instantes
    void acrescenta(Item* item, int instante); // fica no fim da fila (a fila passa a ser dona do item)
    Item* retira();                            // tira o mais antigo e entrega-o a quem chama (so com a fila nao vazia)
    void esvazia();                            // apaga todos os itens

    bool vazia() const { return primeiro == 0; }
    int tamanho() const { return numero; }
    int quantos(char simbolo) const;           // quantos itens deste tipo tem
    const Item* primeiroItem() const { return primeiro->item; }       // so com a fila nao vazia
    int instantePrimeiro() const { return primeiro->instante; }       // so com a fila nao vazia
    std::string itens() const;                 // os carateres, do mais antigo para o mais recente
};

#endif
