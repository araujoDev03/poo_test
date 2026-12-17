#ifndef ECRA_H
#define ECRA_H

#include <string>
#include "Settings.h"

// Ecra virtual: guarda os carateres num buffer e so os envia para a consola quando
// mostra() e chamada. Nao sabe nada de fabricas nem de maquinas (e um utilitario generico).
class Ecra {
private:
    static const int MAX_LINHAS = Settings::ecra_max_linhas;
    static const int MAX_COLUNAS = Settings::ecra_max_colunas;

    char buffer[MAX_LINHAS][MAX_COLUNAS];
    int cursorLinha;
    int cursorColuna;

    bool dentro(int linha, int coluna) const;

public:
    Ecra();

    void limpa();
    void posiciona(int linha, int coluna);
    void escreveCarater(char c);
    void escreveTexto(const std::string& texto);

    // Escreve o texto numa caixa com 'largura' colunas; quando enche (ou aparece '\n'),
    // passa para a linha de baixo, sem passar de 'ultimaLinha'
    void escreveNaCaixa(int linha, int coluna, int largura, int ultimaLinha, const std::string& texto);

    void desenhaMoldura(int linha, int coluna, int altura, int largura);
    void mostra(int linhas = MAX_LINHAS, int colunas = MAX_COLUNAS) const;
};

#endif
