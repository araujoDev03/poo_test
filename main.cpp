#include "Simulador.h"

int main() {
    Simulador simulador;
    simulador.correr();
    return 0;   // o Simulador apaga a fábrica (e as máquinas) no seu destrutor
}
