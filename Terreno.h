#ifndef TERRENO_H
#define TERRENO_H

#include <string>

class Item;

// O terreno de uma posicao da fabrica: solo, cratera ou deposito de materia-prima.
// Terreno e a classe base (abstrata); cada tipo de terreno e uma classe derivada.
// Terreno::cria() devolve um terreno novo (new): quem o pede e dono dele (a Fabrica apaga-o).
class Terreno {
public:
    virtual ~Terreno() {}

    // '.' solo, '#' cratera, '%' deposito de ferro, '$' de silicio, '~' de gelo; 0 se o carater for outro
    static Terreno* cria(char carater);

    virtual Terreno* duplica() const = 0;                  // copia deste terreno (para o grava)
    virtual char simbolo() const = 0;                      // como aparece no ecra
    virtual std::string descricao() const = 0;             // usado no lposicao
    virtual bool ehSolo() const { return false; }          // posicao livre para a criacao aleatoria
    virtual bool permiteMaquina() const { return true; }   // so a cratera nao deixa
    virtual Item* extrai() { return 0; }                   // retira 1 unidade de materia-prima, como item novo (0 se nao houver)
    virtual bool esgotado() const { return false; }        // so um deposito sem materia-prima (a Fabrica troca-o por solo)
};

// Posicao normal: qualquer maquina pode ser colocada. Representada por um espaco.
class Solo : public Terreno {
public:
    Terreno* duplica() const { return new Solo(*this); }
    char simbolo() const { return ' '; }
    std::string descricao() const { return "solo"; }
    bool ehSolo() const { return true; }
};

// Nao se pode colocar nada. Representada por #.
class Cratera : public Terreno {
public:
    Terreno* duplica() const { return new Cratera(*this); }
    char simbolo() const { return '#'; }
    std::string descricao() const { return "cratera"; }
    bool permiteMaquina() const { return false; }
};

// Quantidade finita de uma materia-prima: 'f' ferro (%), 's' silicio ($) ou 'g' gelo (~).
// A quantidade inicial e sorteada no construtor (entre os valores de Settings).
class Deposito : public Terreno {
private:
    char materia;
    int quantidade;

public:
    Deposito(char materia);
    Terreno* duplica() const { return new Deposito(*this); }
    char simbolo() const;
    std::string descricao() const;
    Item* extrai();                                  // cria o item da materia (f, s ou g) ou 0 se ja nao ha
    bool esgotado() const { return quantidade == 0; }
};

#endif
