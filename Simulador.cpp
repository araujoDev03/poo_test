#include "Simulador.h"
#include "Comando.h"
#include <iostream>
#include <fstream>
#include <sstream>

Simulador::Simulador() : fabrica(0), resumo(""), fim(false), nivelExecuta(0) {}

Simulador::~Simulador() {
    delete fabrica;
    for (Copia& c : copias)
        delete c.fabrica;
}

void Simulador::defineFabrica(Fabrica* nova) {
    delete fabrica;
    fabrica = nova;
}

// Guarda uma copia da fabrica com este nome (e apaga a que la estava, se existir)
bool Simulador::gravaCopia(const std::string& nome) {
    Fabrica* nova = fabrica->duplica();
    for (Copia& c : copias)
        if (c.nome == nome) {
            delete c.fabrica;
            c.fabrica = nova;
            return true;
        }
    Copia c;
    c.nome = nome;
    c.fabrica = nova;
    copias.push_back(c);
    return false;
}

// A fabrica passa a ser uma copia da gravada; a gravada fica guardada
bool Simulador::recuperaCopia(const std::string& nome) {
    for (Copia& c : copias)
        if (c.nome == nome) {
            defineFabrica(c.fabrica->duplica());
            return true;
        }
    return false;
}

void Simulador::atualiza(const std::string& texto) {
    resumo = texto;
    mostraEcra();
}

void Simulador::avancaUmInstante() {
    fabrica->avancaInstante();
    std::string texto = fabrica->getEventos();
    if (texto == "") texto = "Nada a assinalar.";
    atualiza(texto);
}

// A fabrica e o painel tem a mesma altura
int Simulador::alturaDoEcra() const {
    int altura = fabrica->getLinhas() + 3;   // moldura (2) + regua (1) + linhas
    if (altura < ALTURA_MINIMA) altura = ALTURA_MINIMA;
    return altura;
}

// Painel de estado, com moldura, ao lado da fabrica
void Simulador::desenhaPainel(int altura) {
    int col = fabrica->getColunas() + 6;
    int largura = LARGURA_PAINEL - 4;
    int ultima = altura - 2;

    ecra.desenhaMoldura(0, col, altura, LARGURA_PAINEL);
    ecra.escreveNaCaixa(1, col + 2, largura, ultima, "Instante: " + std::to_string(fabrica->getInstante()));
    ecra.escreveNaCaixa(2, col + 2, largura, ultima, "Creditos: " + std::to_string(fabrica->getCreditos()));
    ecra.escreveNaCaixa(3, col + 2, largura, ultima, "Maquinas: " + std::to_string(fabrica->numeroMaquinas()));
    ecra.escreveNaCaixa(4, col + 2, largura, ultima, "Engenheiros: " + std::to_string(fabrica->numeroEngenheiros()));
    ecra.escreveNaCaixa(6, col + 2, largura, ultima, "No ultimo instante:");
    ecra.escreveNaCaixa(7, col + 2, largura, ultima, resumo);
}

void Simulador::mostraEcra() {
    int altura = alturaDoEcra();
    ecra.limpa();
    fabrica->desenha(ecra, altura);
    desenhaPainel(altura);
    std::cout << "\n";   // o ecra comeca sempre no inicio de uma linha
    ecra.mostra(altura, fabrica->getColunas() + 6 + LARGURA_PAINEL);
}

// Separa a linha em palavras, cria o comando, valida-o e executa-o.
// Serve para o teclado e para os ficheiros do 'executa'.
void Simulador::processaLinha(const std::string& linha) {
    std::istringstream is(linha);
    std::string palavras[MAX_PALAVRAS];
    std::string palavra;
    int n = 0;
    while (is >> palavra) {
        if (n == MAX_PALAVRAS) {
            std::cout << "Erro de sintaxe: demasiados parametros.\n";
            return;
        }
        palavras[n] = palavra;
        ++n;
    }
    if (n == 0) return;

    Comando* cmd = Comando::cria(palavras[0]);
    if (cmd == 0)
        std::cout << "Comando desconhecido: '" << palavras[0] << "'. Escreva 'ajuda'.\n";
    else if (cmd->requerFabrica() && !temFabrica())
        std::cout << "Primeiro tem de criar a fabrica ('fabrica' ou 'carrega').\n";
    else if (cmd->criaFabrica() && temFabrica())
        std::cout << "A fabrica ja foi criada.\n";
    else
        cmd->executa(*this, palavras + 1, n - 1);
    delete cmd;
}

void Simulador::executaFicheiro(const std::string& nome) {
    if (nivelExecuta == MAX_EXECUTA) {
        std::cout << "Demasiados 'executa' encadeados.\n";
        return;
    }
    std::ifstream ficheiro(nome);
    if (!ficheiro) {
        std::cout << "Nao foi possivel abrir o ficheiro '" << nome << "'.\n";
        return;
    }

    ++nivelExecuta;
    std::string linha;
    while (!fim && std::getline(ficheiro, linha)) {
        std::cout << "> " << linha << "\n";
        processaLinha(linha);
    }
    --nivelExecuta;
}

void Simulador::correr() {
    std::cout << "Simulador de fabrica em Marte. Escreva 'ajuda' para ver os comandos.\n";
    std::string linha;
    while (!fim) {
        std::cout << "> ";
        if (!std::getline(std::cin, linha)) break;
        processaLinha(linha);
    }
}
