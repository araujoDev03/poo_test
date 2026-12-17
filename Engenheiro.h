#ifndef ENGENHEIRO_H
#define ENGENHEIRO_H

#include <string>

class Maquina;

// Um engenheiro da fabrica: tem um numero identificador (unico, atribuido pela Fabrica) e um nome.
// Esta livre (maquina == 0) ou associado a uma maquina, cujo comportamento altera.
class Engenheiro {
private:
    int id;
    std::string nomeEng;
    Maquina* maquina;   // a maquina a que esta associado (a Fabrica e que e dona das maquinas)

public:
    Engenheiro(int id, const std::string& nome);

    int getId() const { return id; }
    std::string getNome() const { return nomeEng; }
    Maquina* getMaquina() const { return maquina; }
    void setMaquina(Maquina* m) { maquina = m; }
    bool livre() const { return maquina == 0; }
};

#endif
