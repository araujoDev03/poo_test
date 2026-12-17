#include "FilaItens.h"

FilaItens::FilaItens() : primeiro(0), ultimo(0), numero(0) {}

FilaItens::~FilaItens() {
    esvazia();
}

void FilaItens::copiaDe(const FilaItens& outra) {
    for (NoItem* p = outra.primeiro; p != 0; p = p->proximo)
        acrescenta(p->item->duplica(), p->instante);
}

// Acrescenta no fim da fila
void FilaItens::acrescenta(Item* item, int instante) {
    NoItem* novo = new NoItem;
    novo->item = item;
    novo->instante = instante;
    novo->proximo = 0;
    if (ultimo != 0) ultimo->proximo = novo;
    else             primeiro = novo;
    ultimo = novo;
    ++numero;
}

Item* FilaItens::retira() {
    NoItem* velho = primeiro;
    Item* item = velho->item;
    primeiro = velho->proximo;
    if (primeiro == 0) ultimo = 0;
    delete velho;
    --numero;
    return item;
}

void FilaItens::esvazia() {
    while (primeiro != 0)
        delete retira();
}

int FilaItens::quantos(char simbolo) const {
    int n = 0;
    for (NoItem* p = primeiro; p != 0; p = p->proximo)
        if (p->item->simbolo() == simbolo) ++n;
    return n;
}

std::string FilaItens::itens() const {
    std::string s;
    for (NoItem* p = primeiro; p != 0; p = p->proximo)
        s += p->item->simbolo();
    return s;
}
