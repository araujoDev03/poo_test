#ifndef SIMULADOR_H
#define SIMULADOR_H

#include <string>
#include <vector>
#include "Ecra.h"
#include "Fabrica.h"

// Junta a fabrica, o ecra, as copias gravadas e a leitura dos comandos (teclado ou ficheiro).
// E dono da fabrica e das copias: apaga-as no destrutor.
class Simulador {
private:
    static const int LARGURA_PAINEL = 42;
    static const int ALTURA_MINIMA = 12;      // para caber o painel com 4 linhas de resumo
    static const int MAX_PALAVRAS = 8;        // comando + 7 parametros
    static const int MAX_EXECUTA = 5;         // 'executa' dentro de 'executa'

    // Uma copia da fabrica guardada pelo comando 'grava'
    struct Copia {
        std::string nome;
        Fabrica* fabrica;
    };

    Ecra ecra;
    Fabrica* fabrica;
    std::vector<Copia> copias;
    std::string resumo;     // o que aconteceu no ultimo instante / ultima acao
    bool fim;
    int nivelExecuta;

    int alturaDoEcra() const;
    void desenhaPainel(int altura);
    void mostraEcra();

    Simulador(const Simulador&);              // nao se pode copiar
    Simulador& operator=(const Simulador&);

public:
    Simulador();
    ~Simulador();

    bool temFabrica() const { return fabrica != 0; }
    Fabrica& getFabrica() { return *fabrica; }
    void defineFabrica(Fabrica* nova);

    bool gravaCopia(const std::string& nome);      // true se substituiu uma copia com esse nome
    bool recuperaCopia(const std::string& nome);   // false se nao existir copia com esse nome

    void atualiza(const std::string& texto);  // muda o resumo e mostra o ecra
    void avancaUmInstante();
    void termina() { fim = true; }

    void processaLinha(const std::string& linha);
    void executaFicheiro(const std::string& nome);
    void correr();
};

#endif
