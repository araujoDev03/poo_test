#include "Maquina.h"
#include "Fabrica.h"
#include "Item.h"
#include <cstdlib>

Maquina* Maquina::cria(char tipo, int l, int c, char dir) {
    if (tipo == 'p') return new Perfuradora(l, c, dir);
    if (tipo == 't') return new Transportador(l, c, dir);
    if (tipo == 'r') return new Refinaria(l, c, dir);
    if (tipo == 'o') return new Oficina(l, c, dir);
    if (tipo == 's') return new Silo(l, c, dir);
    if (tipo == 'l') return new Lancador(l, c, dir);
    return 0;
}

// ---------- funcoes auxiliares (so deste ficheiro) ----------

// "sem itens" ou "  Itens: 2 (do mais antigo para o mais recente: fs)"
static std::string linhaItens(const FilaItens& itens) {
    std::string s = "  Itens: " + std::to_string(itens.tamanho());
    if (!itens.vazia())
        s += " (do mais antigo para o mais recente: " + itens.itens() + ")";
    return s + "\n";
}

// A probabilidade desce 'reducao' pontos, sem passar de 0
static int baixa(int prob, int reducao) {
    prob -= reducao;
    if (prob < 0) prob = 0;
    return prob;
}

// Para mostrar o progresso: nunca passa do total
static int ate(int valor, int total) {
    return valor > total ? total : valor;
}

// ---------- Maquina (partes comuns) ----------

int Maquina::duracao(int base) const {
    int d = base - engenheiros * Settings::engenheiro_reducao_duracao;
    if (d < Settings::maquina_duracao_minima) d = Settings::maquina_duracao_minima;
    return d;
}

// "perfuradora cb": o nome da maquina em minusculas e a posicao
std::string Maquina::onde() const {
    std::string t = nomeMaq;
    t[0] = t[0] - 'A' + 'a';
    return t + " " + Fabrica::textoPosicao(linha, coluna);
}

// Um item que entrou neste instante so pode sair no seguinte (um item avanca no maximo uma posicao por instante)
void Maquina::entregaDaFila(Fabrica& f, FilaItens& fila) {
    if (fila.vazia() || fila.instantePrimeiro() >= f.getInstante()) return;
    Maquina* vizinha = f.vizinha(linha, coluna, direcao);
    if (vizinha != 0 && vizinha->aceita(fila.primeiroItem())) {
        vizinha->recebe(fila.retira(), f.getInstante());   // o item muda de dono: passa para a vizinha
    } else {
        f.regista(onde() + " parado (ninguem recebe)");
    }
}

// ---------- Transportador ----------

char Transportador::simbolo() const {
    if (!itens.vazia()) return itens.primeiroItem()->simbolo();   // com um item mostra o item
    if (direcao == 'c') return '^';
    if (direcao == 'b') return 'v';
    if (direcao == 'e') return '<';
    return '>';
}

// ---------- Silo ----------

Silo::Silo(int l, int c, char dir)
    : Maquina(l, c, dir, "Silo", 'S', Settings::silo_custo),
      primeiro(0), ultimo(0), numero(0), probPerda(Settings::silo_prob_perda) {}

Silo::~Silo() {
    while (primeiro != 0)
        apagaPrimeiro();
}

Item* Silo::retiraPrimeiro() {
    NoItem* velho = primeiro;
    Item* item = velho->item;
    primeiro = primeiro->proximo;
    if (primeiro == 0) ultimo = 0;
    delete velho;
    --numero;
    return item;
}

void Silo::apagaPrimeiro() {
    delete retiraPrimeiro();
}

// Acrescenta o item no fim da fila (o silo passa a ser dono dele)
void Silo::recebe(Item* item, int instante) {
    NoItem* novo = new NoItem;
    novo->item = item;
    novo->instante = instante;
    novo->proximo = 0;
    if (ultimo != 0) ultimo->proximo = novo;
    else             primeiro = novo;
    ultimo = novo;
    ++numero;
}

void Silo::atua(Fabrica& f) {
    if (primeiro == 0) return;
    std::string onde = "silo " + Fabrica::textoPosicao(linha, coluna);

    // Probabilidade de perder o item guardado ha mais tempo
    if (rand() % 100 < probPerda) {
        f.regista(onde + " perdeu " + primeiro->item->simbolo());
        apagaPrimeiro();
        return;
    }

    // Um item que chegou neste instante so sai no proximo (avanca uma posicao por instante)
    if (primeiro->instante >= f.getInstante()) return;

    // Tenta entregar o item mais antigo a maquina na direcao de saida
    Maquina* vizinha = f.vizinha(linha, coluna, direcao);
    if (vizinha != 0 && vizinha->aceita(primeiro->item)) {
        f.regista(onde + " entregou " + primeiro->item->simbolo());
        vizinha->recebe(retiraPrimeiro(), f.getInstante());   // o item muda de dono
    } else {
        f.regista(onde + " parado (ninguem recebe)");
    }
}

std::string Silo::detalhe() const {
    std::string s = "  Itens: " + std::to_string(numero);
    if (numero > 0) {
        s += " (do mais antigo para o mais recente: ";
        for (NoItem* p = primeiro; p != 0; p = p->proximo)
            s += p->item->simbolo();
        s += ")";
    }
    return s + "\n  Probabilidade de perda: " + std::to_string(probPerda) + "%\n";
}

// ---------- Perfuradora ----------

Perfuradora::Perfuradora(int l, int c, char dir)
    : Maquina(l, c, dir, "Perfuradora", 'P', Settings::perfuradora_custo),
      espera(0), probPerda(Settings::perfuradora_prob_perda), melhorias(0) {}

Maquina* Perfuradora::duplica() const {
    Perfuradora* p = new Perfuradora(linha, coluna, direcao);
    p->itens.copiaDe(itens);
    p->espera = espera;
    p->probPerda = probPerda;
    p->melhorias = melhorias;
    return p;
}

void Perfuradora::atua(Fabrica& f) {
    if (espera < Settings::perfuradora_periodo) ++espera;

    // Primeiro tenta entregar o item que extraiu antes
    entregaDaFila(f, itens);

    // Se tem lugar e ja passou o periodo, extrai 1 unidade do deposito onde esta
    // (fora de um deposito nao extrai; um deposito que esgota passa a ser solo)
    if (itens.tamanho() < Settings::perfuradora_capacidade && espera >= duracao(Settings::perfuradora_periodo)) {
        Item* materia = f.extrai(linha, coluna);   // item novo (ou 0 se nao ha onde extrair)
        if (materia != 0) {
            espera = 0;
            if (rand() % 100 < probPerda) {
                f.regista(onde() + " perdeu " + materia->simbolo());
                delete materia;
            } else {
                f.regista(onde() + " extraiu " + materia->simbolo());
                itens.acrescenta(materia, f.getInstante());
            }
        }
    }
}

int Perfuradora::custoMelhoria() const {
    if (probPerda == 0) return -1;
    return Settings::perfuradora_melhoria_custo;
}

void Perfuradora::melhora() {
    probPerda = baixa(probPerda, Settings::perfuradora_melhoria_reducao_prob);
    ++melhorias;
}

std::string Perfuradora::detalhe() const {
    return linhaItens(itens) +
           "  Probabilidade de perda: " + std::to_string(probPerda) + "%\n" +
           "  Melhorias: " + std::to_string(melhorias) + "\n" +
           "  Extracao: " + std::to_string(ate(espera, duracao(Settings::perfuradora_periodo))) + " de " +
           std::to_string(duracao(Settings::perfuradora_periodo)) + " instantes\n";
}

// ---------- Transportador (o resto) ----------

Transportador::Transportador(int l, int c, char dir)
    : Maquina(l, c, dir, "Transportador", '>', Settings::transportador_custo) {}

Maquina* Transportador::duplica() const {
    Transportador* t = new Transportador(linha, coluna, direcao);
    t->itens.copiaDe(itens);
    return t;
}

void Transportador::atua(Fabrica& f) {
    entregaDaFila(f, itens);
}

// Aceita qualquer item se tiver lugar
bool Transportador::aceita(const Item*) const {
    return itens.tamanho() < Settings::transportador_capacidade;
}

void Transportador::recebe(Item* item, int instante) {
    itens.acrescenta(item, instante);
}

std::string Transportador::detalhe() const {
    return linhaItens(itens) + "  Capacidade: " + std::to_string(Settings::transportador_capacidade) + "\n";
}

// ---------- Refinaria ----------

Refinaria::Refinaria(int l, int c, char dir)
    : Maquina(l, c, dir, "Refinaria", 'R', Settings::refinaria_custo),
      materia(0), produto(0), instanteMateria(0), instanteProduto(0), progresso(0) {}

Refinaria::~Refinaria() {
    delete materia;
    delete produto;
}

Maquina* Refinaria::duplica() const {
    Refinaria* r = new Refinaria(linha, coluna, direcao);
    if (materia != 0) r->materia = materia->duplica();
    if (produto != 0) r->produto = produto->duplica();
    r->instanteMateria = instanteMateria;
    r->instanteProduto = instanteProduto;
    r->progresso = progresso;
    return r;
}

void Refinaria::atua(Fabrica& f) {
    int agora = f.getInstante();

    // A transformacao conta a partir do instante seguinte ao da entrada da materia-prima
    if (materia != 0 && instanteMateria < agora) {
        ++progresso;
        if (progresso >= duracao(Settings::refinaria_duracao)) {
            produto = Item::cria(materia->transforma());   // a materia-prima sabe em que se transforma
            delete materia;
            materia = 0;
            instanteProduto = agora;
            f.regista(onde() + " produziu " + produto->simbolo());
        }
    }

    // O produto so e entregue no instante seguinte ao de ficar pronto
    if (produto != 0 && instanteProduto < agora) {
        Maquina* vizinha = f.vizinha(linha, coluna, direcao);
        if (vizinha != 0 && vizinha->aceita(produto)) {
            vizinha->recebe(produto, agora);   // o produto muda de dono: passa para a vizinha
            produto = 0;
        } else {
            f.regista(onde() + " parado (ninguem recebe)");
        }
    }
}

// So aceita materias-primas, uma de cada vez, e so se estiver vazia (sem materia-prima nem produto por entregar)
bool Refinaria::aceita(const Item* item) const {
    if (materia != 0 || produto != 0) return false;
    return item->ehMateriaPrima();
}

void Refinaria::recebe(Item* item, int instante) {
    materia = item;
    instanteMateria = instante;
    progresso = 0;
}

std::string Refinaria::detalhe() const {
    if (materia != 0)
        return std::string("  A transformar: ") + materia->simbolo() + " (" +
               std::to_string(ate(progresso, duracao(Settings::refinaria_duracao))) + " de " +
               std::to_string(duracao(Settings::refinaria_duracao)) + " instantes)\n";
    if (produto != 0)
        return std::string("  Produto por entregar: ") + produto->simbolo() + "\n";
    return "  Vazia\n";
}

// ---------- Oficina ----------

Oficina::Oficina(int l, int c, char dir)
    : Maquina(l, c, dir, "Oficina", 'O', Settings::oficina_custo),
      produzindo(false), progresso(0), instanteInicio(0), melhorias(0) {}

Maquina* Oficina::duplica() const {
    Oficina* o = new Oficina(linha, coluna, direcao);
    o->ingredientes.copiaDe(ingredientes);
    o->produtos.copiaDe(produtos);
    o->produzindo = produzindo;
    o->progresso = progresso;
    o->instanteInicio = instanteInicio;
    o->melhorias = melhorias;
    return o;
}

// Os ingredientes da receita: placas de ferro, silicio puro e agua
char Oficina::ingrediente(int k) {
    if (k == 0) return 'p';
    if (k == 1) return 'i';
    return 'a';
}

int Oficina::necessarios(int k) {
    if (k == 0) return Settings::oficina_receita_placas_ferro;
    if (k == 1) return Settings::oficina_receita_silicio_puro;
    return Settings::oficina_receita_agua;
}

int Oficina::tem(int k) const {
    return ingredientes.quantos(ingrediente(k));
}

int Oficina::indiceIngrediente(char item) {
    for (int k = 0; k < NUM_INGREDIENTES; ++k)
        if (ingrediente(k) == item) return k;
    return -1;
}

int Oficina::duracaoBase() const {
    return Settings::oficina_duracao - melhorias * Settings::oficina_melhoria_reducao_duracao;
}

void Oficina::atua(Fabrica& f) {
    int agora = f.getInstante();

    // A producao conta a partir do instante seguinte ao em que chegou o ultimo ingrediente
    if (produzindo && instanteInicio < agora) {
        ++progresso;
        if (progresso >= duracao(duracaoBase())) {
            produzindo = false;
            ingredientes.esvazia();   // os ingredientes foram gastos
            for (int i = 0; i < Settings::oficina_receita_kits_produzidos; ++i)
                produtos.acrescenta(Item::cria('k'), agora);
            f.regista(onde() + " produziu k");
        }
    }

    entregaDaFila(f, produtos);
}

// So aceita os ingredientes da receita, ate ter a quantidade necessaria de cada um;
// nao aceita nada enquanto produz ou tem kits por entregar
bool Oficina::aceita(const Item* item) const {
    if (produzindo || !produtos.vazia()) return false;
    int k = indiceIngrediente(item->simbolo());
    return k >= 0 && tem(k) < necessarios(k);
}

void Oficina::recebe(Item* item, int instante) {
    ingredientes.acrescenta(item, instante);   // o ingrediente fica na oficina e conta para a receita
    bool completa = true;
    for (int k = 0; k < NUM_INGREDIENTES; ++k)
        if (tem(k) < necessarios(k)) completa = false;
    if (completa) {   // tem tudo: comeca a produzir
        produzindo = true;
        progresso = 0;
        instanteInicio = instante;
    }
}

int Oficina::custoMelhoria() const {
    if (melhorias >= Settings::oficina_melhoria_max) return -1;
    return Settings::oficina_melhoria_custo;
}

void Oficina::melhora() {
    ++melhorias;
}

std::string Oficina::detalhe() const {
    std::string s = "  Ingredientes (tem/receita): placas de ferro " + std::to_string(tem(0)) + "/" +
                    std::to_string(necessarios(0)) + ", silicio puro " + std::to_string(tem(1)) + "/" +
                    std::to_string(necessarios(1)) + ", agua " + std::to_string(tem(2)) + "/" +
                    std::to_string(necessarios(2)) + "\n";
    if (produzindo)
        s += "  Em producao: " + std::to_string(ate(progresso, duracao(duracaoBase()))) + " de " +
             std::to_string(duracao(duracaoBase())) + " instantes\n";
    if (!produtos.vazia())
        s += "  Kits por entregar: " + produtos.itens() + "\n";
    return s + "  Melhorias: " + std::to_string(melhorias) + " de " + std::to_string(Settings::oficina_melhoria_max) + "\n";
}

// ---------- Lancador ----------

Lancador::Lancador(int l, int c, char dir)
    : Maquina(l, c, dir, "Lancador", 'L', Settings::lancador_custo),
      item(0), instanteItem(0), contador(Settings::lancador_recarga),   // carregado: o primeiro item pode sair logo
      probPerda(Settings::lancador_prob_perda), melhorias(0) {}

Lancador::~Lancador() {
    delete item;
}

Maquina* Lancador::duplica() const {
    Lancador* l = new Lancador(linha, coluna, direcao);
    if (item != 0) l->item = item->duplica();
    l->instanteItem = instanteItem;
    l->contador = contador;
    l->probPerda = probPerda;
    l->melhorias = melhorias;
    return l;
}

void Lancador::atua(Fabrica& f) {
    if (contador < Settings::lancador_recarga) ++contador;

    // So lanca um item que ja la estava antes deste instante, e de N em N instantes
    if (item != 0 && instanteItem < f.getInstante() && contador >= duracao(Settings::lancador_recarga)) {
        contador = 0;
        if (rand() % 100 < probPerda) {
            f.regista(onde() + " perdeu " + item->simbolo());   // o item e o credito perdem-se
        } else {
            f.ganha(item->valor());
            f.registaEnvio(item->simbolo());
            f.regista(onde() + " enviou " + item->simbolo() + " (+" + std::to_string(item->valor()) + ")");
        }
        delete item;   // o item deixa de existir na fabrica (enviado ou perdido)
        item = 0;
    }
}

void Lancador::recebe(Item* novo, int instante) {
    item = novo;
    instanteItem = instante;
}

int Lancador::custoMelhoria() const {
    if (probPerda == 0) return -1;
    return Settings::lancador_melhoria_custo;
}

void Lancador::melhora() {
    probPerda = baixa(probPerda, Settings::lancador_melhoria_reducao_prob);
    ++melhorias;
}

std::string Lancador::detalhe() const {
    std::string s = "  Itens: 0\n";
    if (item != 0) s = std::string("  Item por lancar: ") + item->simbolo() + "\n";
    return s + "  Recarga: " + std::to_string(ate(contador, duracao(Settings::lancador_recarga))) + " de " +
           std::to_string(duracao(Settings::lancador_recarga)) + " instantes\n" +
           "  Probabilidade de perda: " + std::to_string(probPerda) + "%\n" +
           "  Melhorias: " + std::to_string(melhorias) + "\n";
}

// ---------- Silo (o que faltava: copia e melhoria) ----------

Maquina* Silo::duplica() const {
    Silo* s = new Silo(linha, coluna, direcao);
    s->probPerda = probPerda;
    for (NoItem* p = primeiro; p != 0; p = p->proximo)
        s->recebe(p->item->duplica(), p->instante);   // pela mesma ordem e com os mesmos instantes
    return s;
}

int Silo::custoMelhoria() const {
    if (probPerda == 0) return -1;
    return Settings::silo_melhoria_custo;
}

void Silo::melhora() {
    probPerda = baixa(probPerda, Settings::silo_melhoria_reducao_prob);
}
