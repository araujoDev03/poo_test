#include "Terreno.h"
#include "Settings.h"
#include "Item.h"
#include <cstdlib>

Terreno* Terreno::cria(char carater) {
    if (carater == '.') return new Solo;
    if (carater == '#') return new Cratera;
    if (carater == '%') return new Deposito('f');
    if (carater == '$') return new Deposito('s');
    if (carater == '~') return new Deposito('g');
    return 0;
}

// ---------- Deposito ----------

Deposito::Deposito(char m) : materia(m), quantidade(0) {
    int intervalo = Settings::deposito_quantidade_max - Settings::deposito_quantidade_min + 1;
    quantidade = Settings::deposito_quantidade_min + rand() % intervalo;
}

char Deposito::simbolo() const {
    if (materia == 'f') return '%';
    if (materia == 's') return '$';
    return '~';
}

std::string Deposito::descricao() const {
    std::string nome = "gelo";
    if (materia == 'f') nome = "ferro";
    if (materia == 's') nome = "silicio";
    return "deposito de " + nome + " (" + std::to_string(quantidade) + " unidades)";
}

// Retira 1 unidade do deposito; devolve um item novo com a materia-prima (quem o recebe fica dono dele),
// ou 0 se ja nao ha
Item* Deposito::extrai() {
    if (quantidade == 0) return 0;
    --quantidade;
    return Item::cria(materia);
}
