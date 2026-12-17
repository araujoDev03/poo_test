#ifndef FABRICA_H
#define FABRICA_H

#include <string>
#include <vector>
#include "Settings.h"
#include "Ecra.h"
#include "Item.h"
#include "Maquina.h"
#include "Terreno.h"
#include "Engenheiro.h"

// A fabrica: o terreno, as maquinas, os engenheiros, os creditos e o instante atual.
// E dona do terreno, das maquinas e dos engenheiros: apaga-os no destrutor.
class Fabrica {
public:
    static const int MAX_LINHAS = Settings::fabrica_max_linhas;
    static const int MAX_COLUNAS = Settings::fabrica_max_colunas;

private:
    int linhas;
    int colunas;
    int creditos;
    int instante;
    int proximoId;                     // numero do proximo engenheiro (o primeiro e o 1)
    int enviados[Item::NUM_TIPOS];     // itens enviados com sucesso para a Terra, de cada tipo
    std::string eventos;               // o que aconteceu no ultimo instante (uma linha por acontecimento)
    std::string esgotados;             // os depositos que esgotaram neste instante (uma linha por deposito)

    Terreno* terreno[MAX_LINHAS][MAX_COLUNAS];   // solo, cratera ou deposito de cada posicao
    Maquina* maquinas[MAX_LINHAS][MAX_COLUNAS];
    std::vector<Engenheiro*> engenheiros;        // por ordem de contratacao (ou seja, por numero)

    bool temLivres() const;
    void colocaNoTerreno(char tipo, int n);

    Fabrica(const Fabrica&);                   // nao se pode copiar
    Fabrica& operator=(const Fabrica&);

public:
    Fabrica(int l, int c);
    ~Fabrica();

    // Copia da fabrica e de tudo o que tem (para o grava); os engenheiros ficam livres
    Fabrica* duplica() const;

    // Cria a fabrica a partir de um ficheiro de mapa; se falhar devolve 0 e explica em 'erro'
    static Fabrica* deFicheiro(const std::string& nome, std::string& erro);
    void preencheAleatorio();

    int getLinhas() const { return linhas; }
    int getColunas() const { return colunas; }
    int getCreditos() const { return creditos; }
    int getInstante() const { return instante; }
    const Terreno& getTerreno(int l, int c) const { return *terreno[l][c]; }
    Maquina* getMaquina(int l, int c) const { return maquinas[l][c]; }

    bool dentro(int l, int c) const;
    int numeroMaquinas() const;
    Maquina* vizinha(int l, int c, char dir) const;   // maquina ao lado, na direcao dir (ou 0)

    void ganha(int valor) { creditos += valor; }
    bool gasta(int valor);                            // false se nao houver creditos
    void colocaMaquina(Maquina* m);
    void destroiMaquina(int l, int c);                // os engenheiros dessa maquina ficam livres
    Item* extrai(int l, int c);                       // tira 1 unidade ao deposito dessa posicao, como item novo (0 se nao houver);
                                                      // se o deposito esgotar, a posicao passa a ser solo

    // Engenheiros
    int numeroEngenheiros() const { return engenheiros.size(); }
    const Engenheiro& getEngenheiroNum(int i) const { return *engenheiros[i]; }   // o i-esimo, de 0 a numero - 1
    Engenheiro* procuraEngenheiro(int id) const;      // 0 se nao existir
    Engenheiro* contrata(const std::string& nome);    // o pagamento e feito por quem chama
    void atribui(Engenheiro* e, Maquina* m);
    void despede(Engenheiro* e);
    std::string engenheirosDe(const Maquina* m) const;   // "1, 3" ou "nenhum"
    std::string verificaCreditos();                   // creditos <= 0: os engenheiros saem; devolve o aviso (ou "")

    // Itens enviados para a Terra
    void registaEnvio(char item);
    int getEnviados(int tipo) const { return enviados[tipo]; }

    // Mecanismo de cada instante: todas as maquinas atuam e registam o que fizeram
    void avancaInstante();
    void regista(const std::string& texto);
    std::string getEventos() const { return eventos; }

    static std::string textoPosicao(int l, int c);   // (2, 4) -> "ce"
    void desenha(Ecra& ecra, int altura) const;
};

#endif
