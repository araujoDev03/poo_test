#ifndef MAQUINA_H
#define MAQUINA_H

#include <string>
#include "Settings.h"
#include "Item.h"
#include "FilaItens.h"

class Fabrica;

// Classe base de todas as maquinas. Guarda o que todas tem em comum: posicao,
// direcao de saida, nome, simbolo e custo. Cada tipo de maquina e uma classe derivada
// que muda o comportamento (atua, aceita, recebe) quando for preciso.
class Maquina {
protected:
    int linha;
    int coluna;
    char direcao;   // c, b, e, d

    // Duracao de uma operacao com os engenheiros associados: menos 1 por engenheiro, nunca abaixo do minimo
    int duracao(int base) const;
    // "perfuradora cb": o inicio das mensagens desta maquina
    std::string onde() const;
    // Entrega o item mais antigo da fila a maquina vizinha (so se ja la estava antes deste instante);
    // se a vizinha nao o aceitar, a maquina esta parada
    void entregaDaFila(Fabrica& f, FilaItens& fila);

private:
    std::string nomeMaq;
    char simboloMaq;
    int custoMaq;
    int engenheiros;   // quantos engenheiros estao associados a esta maquina

public:
    Maquina(int l, int c, char dir, const std::string& nome, char simbolo, int custo)
        : linha(l), coluna(c), direcao(dir), nomeMaq(nome), simboloMaq(simbolo), custoMaq(custo), engenheiros(0) {}
    virtual ~Maquina() {}

    // Cria uma maquina do tipo indicado (p, t, r, o, s, l); devolve 0 se o tipo nao existir
    static Maquina* cria(char tipo, int l, int c, char dir);

    int getLinha() const { return linha; }
    int getColuna() const { return coluna; }
    char getDirecao() const { return direcao; }
    void setDirecao(char dir) { direcao = dir; }
    std::string nome() const { return nomeMaq; }
    int custo() const { return custoMaq; }
    void acrescentaEngenheiro() { ++engenheiros; }
    void retiraEngenheiro() { --engenheiros; }

    virtual Maquina* duplica() const = 0;                  // copia da maquina, com os itens (para o grava)
    virtual char simbolo() const { return simboloMaq; }
    virtual void atua(Fabrica&) {}                         // o que faz em cada instante
    virtual bool aceita(const Item*) const { return false; }   // aceita este item agora?
    virtual void recebe(Item*, int) {}                         // fica com o item (passa a ser o dono) e com o instante em que chegou
    virtual int custoMelhoria() const { return -1; }       // -1: nao e melhoravel (ou ja esta no maximo)
    virtual void melhora() {}
    virtual std::string detalhe() const { return ""; }     // itens e configuracao
};

// Tira materia-prima do deposito onde esta e entrega-a a maquina vizinha. Nao aceita itens.
class Perfuradora : public Maquina {
private:
    FilaItens itens;   // itens extraidos por entregar (no maximo a capacidade de Settings)
    int espera;        // instantes desde a ultima extracao
    int probPerda;     // % de o item extraido se perder
    int melhorias;

public:
    Perfuradora(int l, int c, char dir);
    Maquina* duplica() const;
    void atua(Fabrica& f);
    int custoMelhoria() const;
    void melhora();
    std::string detalhe() const;
};

// Transforma materias-primas em produtos refinados (cada tipo de item sabe em que se transforma)
class Refinaria : public Maquina {
private:
    Item* materia;          // a materia-prima que esta a transformar (0 se nao tem)
    Item* produto;          // o produto refinado por entregar (0 se nao tem)
    int instanteMateria;    // instante em que a materia-prima entrou
    int instanteProduto;    // instante em que o produto ficou pronto
    int progresso;          // instantes de transformacao ja feitos

    Refinaria(const Refinaria&);               // nao se pode copiar
    Refinaria& operator=(const Refinaria&);

public:
    Refinaria(int l, int c, char dir);
    ~Refinaria();
    Maquina* duplica() const;
    void atua(Fabrica& f);
    bool aceita(const Item* item) const;
    void recebe(Item* item, int instante);
    std::string detalhe() const;
};

// Produz kits de habitat segundo a receita de Settings (placas de ferro, silicio puro e agua)
class Oficina : public Maquina {
private:
    static const int NUM_INGREDIENTES = 3;

    FilaItens ingredientes;      // os ingredientes que ja tem (placas de ferro, silicio puro, agua)
    FilaItens produtos;          // kits produzidos por entregar
    bool produzindo;
    int progresso;               // instantes de producao ja feitos
    int instanteInicio;          // instante em que a producao comecou
    int melhorias;

    static char ingrediente(int k);              // o caracter do ingrediente k
    static int necessarios(int k);               // a quantidade da receita
    static int indiceIngrediente(char item);     // -1 se nao for ingrediente
    int tem(int k) const;                        // quantos do ingrediente k ja tem
    int duracaoBase() const;                     // duracao com as melhorias (sem engenheiros)

public:
    Oficina(int l, int c, char dir);
    Maquina* duplica() const;
    void atua(Fabrica& f);
    bool aceita(const Item* item) const;
    void recebe(Item* item, int instante);
    int custoMelhoria() const;
    void melhora();
    std::string detalhe() const;
};

// Envia itens para a Terra, de N em N instantes: o valor do item soma-se aos creditos da fabrica
class Lancador : public Maquina {
private:
    Item* item;          // o item por lancar (0 se nao tem)
    int instanteItem;    // instante em que entrou
    int contador;        // instantes desde o ultimo lancamento
    int probPerda;       // % de o item se perder no lancamento
    int melhorias;

    Lancador(const Lancador&);                 // nao se pode copiar
    Lancador& operator=(const Lancador&);

public:
    Lancador(int l, int c, char dir);
    ~Lancador();
    Maquina* duplica() const;
    void atua(Fabrica& f);
    bool aceita(const Item*) const { return item == 0; }
    void recebe(Item* novo, int instante);
    int custoMelhoria() const;
    void melhora();
    std::string detalhe() const;
};

// Quando vazio, o transportador mostra a seta da sua direcao; com um item, o caracter desse item
class Transportador : public Maquina {
private:
    FilaItens itens;

public:
    Transportador(int l, int c, char dir);
    Maquina* duplica() const;
    char simbolo() const;
    void atua(Fabrica& f);
    bool aceita(const Item*) const;
    void recebe(Item* item, int instante);
    std::string detalhe() const;
};

// Silo (completo no CP2): guarda itens por ordem de chegada numa lista ligada,
// por isso so ocupa memoria para os itens que tem.
class Silo : public Maquina {
private:
    struct NoItem {
        Item* item;        // o silo e dono do item enquanto o guarda
        int instante;      // instante em que entrou no silo
        NoItem* proximo;
    };

    NoItem* primeiro;      // o item guardado ha mais tempo
    NoItem* ultimo;
    int numero;
    int probPerda;         // % de perder o item mais antigo em cada instante

    Item* retiraPrimeiro();   // tira o no mais antigo e devolve o item (quem chama passa a ser dono dele)
    void apagaPrimeiro();     // tira o no mais antigo e apaga o item

    Silo(const Silo&);               // nao se pode copiar
    Silo& operator=(const Silo&);

public:
    Silo(int l, int c, char dir);
    ~Silo();

    Maquina* duplica() const;
    void atua(Fabrica& f);
    bool aceita(const Item*) const { return true; }   // aceita qualquer item, sem limite
    void recebe(Item* item, int instante);
    int custoMelhoria() const;
    void melhora();
    std::string detalhe() const;
};

#endif
