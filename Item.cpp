#include "Item.h"
#include "Settings.h"

Item* Item::cria(char simbolo) {
    if (simbolo == 'f') return new MateriaPrima("Minerio de ferro", 'f', Settings::valor_minerio_ferro, 'p');
    if (simbolo == 's') return new MateriaPrima("Silicio bruto", 's', Settings::valor_silicio_bruto, 'i');
    if (simbolo == 'g') return new MateriaPrima("Gelo", 'g', Settings::valor_gelo, 'a');
    if (simbolo == 'p') return new ProdutoRefinado("Placa de ferro", 'p', Settings::valor_placa_ferro);
    if (simbolo == 'i') return new ProdutoRefinado("Silicio puro", 'i', Settings::valor_silicio_puro);
    if (simbolo == 'a') return new ProdutoRefinado("Agua", 'a', Settings::valor_agua);
    if (simbolo == 'k') return new ProdutoRefinado("Kit de habitat", 'k', Settings::valor_kit_habitat);
    return 0;
}

static const char TIPOS[] = "fsgpiak";

char Item::tipo(int indice) {
    return TIPOS[indice];
}

int Item::indice(char simbolo) {
    for (int i = 0; i < NUM_TIPOS; ++i)
        if (TIPOS[i] == simbolo) return i;
    return -1;
}
