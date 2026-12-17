#include "Ecra.h"
#include <iostream>

Ecra::Ecra() : cursorLinha(0), cursorColuna(0) {
    limpa();
}

bool Ecra::dentro(int linha, int coluna) const {
    return linha >= 0 && linha < MAX_LINHAS && coluna >= 0 && coluna < MAX_COLUNAS;
}

void Ecra::limpa() {
    for (int i = 0; i < MAX_LINHAS; ++i)
        for (int j = 0; j < MAX_COLUNAS; ++j)
            buffer[i][j] = ' ';
}

void Ecra::posiciona(int linha, int coluna) {
    cursorLinha = linha;
    cursorColuna = coluna;
}

// Escreve na posicao do cursor e avanca. No fim da linha passa para a de baixo;
// fora dos limites o carater e ignorado.
void Ecra::escreveCarater(char c) {
    if (dentro(cursorLinha, cursorColuna))
        buffer[cursorLinha][cursorColuna] = c;
    ++cursorColuna;
    if (cursorColuna >= MAX_COLUNAS) {
        cursorColuna = 0;
        ++cursorLinha;
    }
}

void Ecra::escreveTexto(const std::string& texto) {
    for (char c : texto)
        escreveCarater(c);
}

void Ecra::escreveNaCaixa(int linha, int coluna, int largura, int ultimaLinha, const std::string& texto) {
    int l = linha;
    int c = 0;
    for (char ch : texto) {
        if (ch == '\n') {          // mudanca de linha pedida no texto
            ++l;
            c = 0;
        } else {
            if (c == largura) {    // a caixa encheu: linha de baixo
                ++l;
                c = 0;
            }
            if (l <= ultimaLinha && dentro(l, coluna + c))
                buffer[l][coluna + c] = ch;
            ++c;
        }
    }
}

// Moldura: '+' nos cantos, '-' em cima e em baixo, '|' dos lados
void Ecra::desenhaMoldura(int linha, int coluna, int altura, int largura) {
    for (int i = 0; i < altura; ++i) {
        for (int j = 0; j < largura; ++j) {
            bool horizontal = (i == 0 || i == altura - 1);
            bool vertical = (j == 0 || j == largura - 1);
            char c = ' ';
            if (horizontal && vertical) c = '+';
            else if (horizontal)        c = '-';
            else if (vertical)          c = '|';
            if (dentro(linha + i, coluna + j))
                buffer[linha + i][coluna + j] = c;
        }
    }
}

// Envia as primeiras 'linhas' x 'colunas' do buffer para a consola, de uma so vez
void Ecra::mostra(int linhas, int colunas) const {
    if (linhas > MAX_LINHAS) linhas = MAX_LINHAS;
    if (colunas > MAX_COLUNAS) colunas = MAX_COLUNAS;

    std::string saida;
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j)
            saida += buffer[i][j];
        saida += '\n';
    }
    std::cout << saida;
}
