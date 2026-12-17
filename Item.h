#ifndef ITEM_H
#define ITEM_H

#include <string>

// Um item que circula pela fabrica. Cada item tem um nome, um caracter e um valor em creditos
// (de Settings). As materias-primas e os produtos refinados sao classes diferentes (derivam de Item).
// Cada item e um objeto criado com new (Item::cria) e pertence sempre a quem o guarda: a maquina onde esta
// (ou a fila/no que o guarda). Quando passa de uma maquina para a seguinte o dono muda; quem fica com o
// item e que o apaga (delete) quando ele se perde, e transformado ou enviado.
class Item {
private:
    std::string nomeItem;
    char simboloItem;
    int valorItem;

protected:
    Item(const std::string& nome, char simbolo, int valor)
        : nomeItem(nome), simboloItem(simbolo), valorItem(valor) {}

public:
    static const int NUM_TIPOS = 7;

    virtual ~Item() {}

    // f minerio de ferro, s silicio bruto, g gelo, p placa de ferro, i silicio puro, a agua,
    // k kit de habitat; 0 se o caracter nao for nenhum destes
    static Item* cria(char simbolo);
    Item* duplica() const { return cria(simboloItem); }   // outro item igual (para as copias do grava)
    static char tipo(int indice);         // o caracter do tipo numero 'indice' (de 0 a NUM_TIPOS - 1)
    static int indice(char simbolo);      // o inverso de tipo(); -1 se nao existir

    std::string nome() const { return nomeItem; }
    char simbolo() const { return simboloItem; }
    int valor() const { return valorItem; }

    virtual bool ehMateriaPrima() const { return false; }
    virtual char transforma() const { return 0; }   // o caracter do produto em que se transforma
};

// Minerio de ferro, silicio bruto e gelo: saem dos depositos e a refinaria transforma-as
class MateriaPrima : public Item {
private:
    char produto;   // o item em que a refinaria a transforma

public:
    MateriaPrima(const std::string& nome, char simbolo, int valor, char produto)
        : Item(nome, simbolo, valor), produto(produto) {}
    bool ehMateriaPrima() const { return true; }
    char transforma() const { return produto; }
};

// Placa de ferro, silicio puro, agua e kit de habitat: resultam de transformacoes
class ProdutoRefinado : public Item {
public:
    ProdutoRefinado(const std::string& nome, char simbolo, int valor) : Item(nome, simbolo, valor) {}
};

#endif
