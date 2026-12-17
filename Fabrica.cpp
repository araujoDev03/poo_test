#include "Fabrica.h"
#include <cstdlib>
#include <fstream>

Fabrica::Fabrica(int l, int c)
    : linhas(l), colunas(c), creditos(Settings::fabrica_creditos_iniciais), instante(0), proximoId(1) {
    for (int k = 0; k < Item::NUM_TIPOS; ++k)
        enviados[k] = 0;
    for (int i = 0; i < linhas; ++i)
        for (int j = 0; j < colunas; ++j) {
            terreno[i][j] = new Solo;
            maquinas[i][j] = 0;
        }
}

Fabrica::~Fabrica() {
    for (Engenheiro* e : engenheiros)
        delete e;
    for (int i = 0; i < linhas; ++i)
        for (int j = 0; j < colunas; ++j) {
            delete terreno[i][j];
            delete maquinas[i][j];   // delete de 0 nao faz nada
        }
}

// Copia da fabrica: o terreno e as maquinas (com os itens e o estado) copiam-se a si proprios (duplica).
// Os engenheiros sao copiados mas ficam livres: a associacao a maquinas nao fica guardada.
Fabrica* Fabrica::duplica() const {
    Fabrica* nova = new Fabrica(linhas, colunas);
    nova->creditos = creditos;
    nova->instante = instante;
    nova->proximoId = proximoId;
    for (int k = 0; k < Item::NUM_TIPOS; ++k)
        nova->enviados[k] = enviados[k];
    for (int i = 0; i < linhas; ++i)
        for (int j = 0; j < colunas; ++j) {
            delete nova->terreno[i][j];   // o solo que o construtor tinha posto
            nova->terreno[i][j] = terreno[i][j]->duplica();
            if (maquinas[i][j] != 0)
                nova->maquinas[i][j] = maquinas[i][j]->duplica();
        }
    for (Engenheiro* e : engenheiros)
        nova->engenheiros.push_back(new Engenheiro(e->getId(), e->getNome()));
    return nova;
}

// Mapa: "nl nc" e depois nl linhas com nc carateres (. solo, # cratera, % ferro, $ silicio, ~ gelo)
Fabrica* Fabrica::deFicheiro(const std::string& nome, std::string& erro) {
    std::ifstream ficheiro(nome);
    if (!ficheiro) {
        erro = "Nao foi possivel abrir o ficheiro '" + nome + "'.";
        return 0;
    }

    int l = 0;
    int c = 0;
    if (!(ficheiro >> l >> c) || l < 1 || c < 1 || l > MAX_LINHAS || c > MAX_COLUNAS) {
        erro = "A primeira linha deve ter 'nl nc' (entre 1 e " + std::to_string(MAX_LINHAS) + ").";
        return 0;
    }

    Fabrica* fab = new Fabrica(l, c);
    for (int i = 0; i < l; ++i) {
        std::string texto;
        if (!(ficheiro >> texto)) {
            erro = "O mapa tem menos linhas do que as indicadas.";
            delete fab;
            return 0;
        }
        int tam = texto.length();
        if (tam != c) {
            erro = "A linha " + std::to_string(i + 1) + " do mapa nao tem " + std::to_string(c) + " colunas.";
            delete fab;
            return 0;
        }
        for (int j = 0; j < c; ++j) {
            Terreno* t = Terreno::cria(texto[j]);
            if (t == 0) {
                erro = std::string("Carater invalido '") + texto[j] + "' na linha " + std::to_string(i + 1) + " do mapa.";
                delete fab;
                return 0;
            }
            delete fab->terreno[i][j];   // o solo que o construtor tinha posto
            fab->terreno[i][j] = t;
        }
    }
    return fab;
}

void Fabrica::preencheAleatorio() {
    colocaNoTerreno('#', Settings::fabrica_num_crateras);
    colocaNoTerreno('%', Settings::fabrica_num_depositos_ferro);
    colocaNoTerreno('$', Settings::fabrica_num_depositos_silicio);
    colocaNoTerreno('~', Settings::fabrica_num_depositos_gelo);
}

bool Fabrica::temLivres() const {
    for (int i = 0; i < linhas; ++i)
        for (int j = 0; j < colunas; ++j)
            if (terreno[i][j]->ehSolo()) return true;
    return false;
}

// Coloca n crateras ou depositos em posicoes livres escolhidas ao acaso
void Fabrica::colocaNoTerreno(char tipo, int n) {
    int colocados = 0;
    while (colocados < n && temLivres()) {
        int l = rand() % linhas;
        int c = rand() % colunas;
        if (terreno[l][c]->ehSolo()) {
            delete terreno[l][c];
            terreno[l][c] = Terreno::cria(tipo);
            ++colocados;
        }
    }
}

bool Fabrica::dentro(int l, int c) const {
    return l >= 0 && l < linhas && c >= 0 && c < colunas;
}

int Fabrica::numeroMaquinas() const {
    int total = 0;
    for (int i = 0; i < linhas; ++i)
        for (int j = 0; j < colunas; ++j)
            if (maquinas[i][j] != 0) ++total;
    return total;
}

Maquina* Fabrica::vizinha(int l, int c, char dir) const {
    if (dir == 'c') --l;
    else if (dir == 'b') ++l;
    else if (dir == 'e') --c;
    else if (dir == 'd') ++c;
    if (!dentro(l, c)) return 0;
    return maquinas[l][c];
}

bool Fabrica::gasta(int valor) {
    if (valor > creditos) return false;
    creditos -= valor;
    return true;
}

void Fabrica::colocaMaquina(Maquina* m) {
    maquinas[m->getLinha()][m->getColuna()] = m;
}

// Apaga a maquina (e os itens que tinha); os engenheiros que tinha associados ficam livres
void Fabrica::destroiMaquina(int l, int c) {
    for (Engenheiro* e : engenheiros)
        if (e->getMaquina() == maquinas[l][c]) e->setMaquina(0);
    delete maquinas[l][c];
    maquinas[l][c] = 0;
}

// Uma unidade de materia-prima do deposito (se a posicao for um deposito com materia).
// Se foi a ultima, o deposito esgotou: a posicao passa a ser solo (e o painel avisa no fim do instante).
Item* Fabrica::extrai(int l, int c) {
    Item* materia = terreno[l][c]->extrai();
    if (materia != 0 && terreno[l][c]->esgotado()) {
        delete terreno[l][c];
        terreno[l][c] = new Solo;
        if (esgotados != "") esgotados += "\n";
        esgotados += "deposito esgotado em " + textoPosicao(l, c);
    }
    return materia;
}

// ---------- Engenheiros ----------

Engenheiro* Fabrica::procuraEngenheiro(int id) const {
    for (Engenheiro* e : engenheiros)
        if (e->getId() == id) return e;
    return 0;
}

Engenheiro* Fabrica::contrata(const std::string& nome) {
    Engenheiro* e = new Engenheiro(proximoId, nome);
    ++proximoId;
    engenheiros.push_back(e);
    return e;
}

// O engenheiro deixa a maquina onde estava (se estava) e passa para a nova
void Fabrica::atribui(Engenheiro* e, Maquina* m) {
    if (e->getMaquina() != 0) e->getMaquina()->retiraEngenheiro();
    e->setMaquina(m);
    m->acrescentaEngenheiro();
}

// O engenheiro deixa a fabrica: a maquina onde estava fica com menos um
void Fabrica::despede(Engenheiro* e) {
    if (e->getMaquina() != 0) e->getMaquina()->retiraEngenheiro();
    for (unsigned int i = 0; i < engenheiros.size(); ++i)
        if (engenheiros[i] == e) {
            engenheiros.erase(engenheiros.begin() + i);
            break;
        }
    delete e;
}

std::string Fabrica::engenheirosDe(const Maquina* m) const {
    std::string ids;
    for (Engenheiro* e : engenheiros)
        if (e->getMaquina() == m) {
            if (ids != "") ids += ", ";
            ids += std::to_string(e->getId());
        }
    if (ids == "") return "nenhum";
    return ids;
}

// Sem creditos (0 ou menos) todos os engenheiros abandonam a fabrica
std::string Fabrica::verificaCreditos() {
    if (creditos > 0 || engenheiros.empty()) return "";
    while (!engenheiros.empty())
        despede(engenheiros.back());
    return "Sem creditos: os engenheiros abandonaram a fabrica.";
}

void Fabrica::registaEnvio(char item) {
    ++enviados[Item::indice(item)];
}

// Um instante: limpa o resumo anterior e cada maquina atua (as maquinas chamam regista());
// depois pagam-se os salarios dos engenheiros
void Fabrica::avancaInstante() {
    ++instante;
    eventos = "";
    esgotados = "";
    for (int i = 0; i < linhas; ++i)
        for (int j = 0; j < colunas; ++j)
            if (maquinas[i][j] != 0)
                maquinas[i][j]->atua(*this);

    if (esgotados != "") regista(esgotados);

    creditos -= int(engenheiros.size()) * Settings::engenheiro_salario;
    std::string aviso = verificaCreditos();
    if (aviso != "") regista(aviso);
}

void Fabrica::regista(const std::string& texto) {
    if (eventos != "") eventos += "\n";
    eventos += texto;
}

std::string Fabrica::textoPosicao(int l, int c) {
    std::string t = "aa";
    t[0] = 'a' + l;
    t[1] = 'a' + c;
    return t;
}

// Moldura, regua (letras das colunas na linha 1 e das linhas na coluna 1) e conteudo.
// As celulas comecam na coluna 3, alinhadas com as letras da regua.
void Fabrica::desenha(Ecra& ecra, int altura) const {
    ecra.desenhaMoldura(0, 0, altura, colunas + 5);

    ecra.posiciona(1, 3);
    for (int j = 0; j < colunas; ++j)
        ecra.escreveCarater('A' + j);

    for (int i = 0; i < linhas; ++i) {
        ecra.posiciona(2 + i, 1);
        ecra.escreveCarater('A' + i);

        ecra.posiciona(2 + i, 3);
        for (int j = 0; j < colunas; ++j) {
            if (maquinas[i][j] != 0) ecra.escreveCarater(maquinas[i][j]->simbolo());
            else                     ecra.escreveCarater(terreno[i][j]->simbolo());
        }
    }
}
