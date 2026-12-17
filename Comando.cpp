#include "Comando.h"
#include "Fabrica.h"
#include "Maquina.h"
#include "Item.h"
#include "Simulador.h"
#include "Settings.h"
#include <iostream>

// ================= Comando (base) =================

Comando::Comando(const std::string& nome, const std::string& sintaxe, const std::string& descricao,
                 bool precisa, bool cria)
    : nomeCmd(nome), sintaxeCmd(sintaxe), descricaoCmd(descricao), precisaFabrica(precisa), criaFab(cria) {}

bool Comando::sintaxeOk(bool valido) const {
    if (!valido)
        std::cout << "Erro de sintaxe. Uso: " << sintaxeCmd << "  (ver 'ajuda " << nomeCmd << "')\n";
    return valido;
}

void Comando::ajuda() const {
    std::cout << "\nUso: " << sintaxeCmd << "\n" << descricaoCmd << "\n";
}

// So digitos (no maximo 9, para caber num int)
bool Comando::leInteiro(const std::string& texto, int& valor) {
    int tam = texto.length();
    if (tam == 0 || tam > 9) return false;
    valor = 0;
    for (char ch : texto) {
        if (ch < '0' || ch > '9') return false;
        valor = valor * 10 + (ch - '0');
    }
    return true;
}

bool Comando::leDirecao(const std::string& texto, char& dir) {
    if (texto != "c" && texto != "b" && texto != "e" && texto != "d") return false;
    dir = texto[0];
    return true;
}

// Posicao com duas letras: "ce" e a linha c (2) e a coluna e (4)
bool Comando::leLc(const std::string& texto, int& linha, int& coluna) {
    if (texto.length() != 2) return false;
    if (texto[0] < 'a' || texto[0] > 'z' || texto[1] < 'a' || texto[1] > 'z') return false;
    linha = texto[0] - 'a';
    coluna = texto[1] - 'a';
    return true;
}

// Devolve a maquina da posicao; se nao houver, avisa e devolve 0
Maquina* Comando::maquinaEm(Fabrica& f, int linha, int coluna) {
    if (!f.dentro(linha, coluna)) {
        std::cout << "A posicao esta fora da fabrica.\n";
        return 0;
    }
    if (f.getMaquina(linha, coluna) == 0)
        std::cout << "Nao existe maquina em " << Fabrica::textoPosicao(linha, coluna) << ".\n";
    return f.getMaquina(linha, coluna);
}

// Terreno (e quantidade, se for deposito) e a maquina, com os itens e a configuracao
void Comando::mostraPosicao(const Fabrica& f, int linha, int coluna) {
    std::cout << "\n--- Posicao " << Fabrica::textoPosicao(linha, coluna) << " ---\n";
    std::cout << "Terreno: " << f.getTerreno(linha, coluna).descricao() << "\n";

    Maquina* m = f.getMaquina(linha, coluna);
    if (m == 0) std::cout << "Sem maquina.\n";
    else        std::cout << "Maquina: " << m->nome() << ", direcao " << m->getDirecao()
                          << ", engenheiros: " << f.engenheirosDe(m) << "\n" << m->detalhe();
}

// Depois de gastar creditos: se ficaram a 0 ou menos, os engenheiros saem e o aviso junta-se a mensagem
std::string Comando::avisoCreditos(Fabrica& f) {
    std::string aviso = f.verificaCreditos();
    if (aviso == "") return "";
    return "\n" + aviso;
}

Comando* Comando::cria(const std::string& p) {
    if (p == "fabrica")  return new ComandoFabrica();
    if (p == "carrega")  return new ComandoCarrega();
    if (p == "compra")   return new ComandoCompra();
    if (p == "vende")    return new ComandoVende();
    if (p == "roda")     return new ComandoRoda();
    if (p == "avanca")   return new ComandoAvanca();
    if (p == "estado")   return new ComandoEstado();
    if (p == "lposicao") return new ComandoLposicao();
    if (p == "executa")  return new ComandoExecuta();
    if (p == "ajuda")    return new ComandoAjuda();
    if (p == "fim")      return new ComandoFim();

    if (p == "melhora")  return new ComandoMelhora();
    if (p == "contrata") return new ComandoContrata();
    if (p == "atribui")  return new ComandoAtribui();
    if (p == "despede")  return new ComandoDespede();
    if (p == "grava")    return new ComandoGrava();
    if (p == "recupera") return new ComandoRecupera();

    return 0;
}

// ================= fabrica =================

ComandoFabrica::ComandoFabrica()
    : Comando("fabrica", "fabrica <nl> <nc>",
              "Parametros: nl = numero de linhas; nc = numero de colunas (de 1 a "
              + std::to_string(Fabrica::MAX_LINHAS) + ").\n"
              "Efeito: cria a fabrica com crateras e depositos em posicoes aleatorias.\n"
              "Falha se: as dimensoes forem invalidas ou a fabrica ja existir.\n"
              "Exemplo: fabrica 12 20", false, true) {}

void ComandoFabrica::executa(Simulador& sim, const std::string* p, int n) {
    int nl = 0, nc = 0;
    if (!sintaxeOk(n == 2 && leInteiro(p[0], nl) && leInteiro(p[1], nc))) return;
    if (nl < 1 || nc < 1 || nl > Fabrica::MAX_LINHAS || nc > Fabrica::MAX_COLUNAS) {
        std::cout << "As dimensoes devem estar entre 1 e " << Fabrica::MAX_LINHAS << ".\n";
        return;
    }
    Fabrica* nova = new Fabrica(nl, nc);
    nova->preencheAleatorio();
    sim.defineFabrica(nova);
    sim.atualiza("Fabrica " + p[0] + "x" + p[1] + " criada.");
}

// ================= carrega =================

ComandoCarrega::ComandoCarrega()
    : Comando("carrega", "carrega <nome-do-ficheiro>",
              "Parametros: nome-do-ficheiro = ficheiro de texto com o mapa.\n"
              "Efeito: cria a fabrica a partir do mapa. Primeira linha 'nl nc'; depois nl\n"
              "        linhas com nc carateres (. solo, # cratera, % ferro, $ silicio, ~ gelo).\n"
              "Falha se: o ficheiro nao existir, nao respeitar o formato ou a fabrica ja existir.\n"
              "Exemplo: carrega mapa1.txt", false, true) {}

void ComandoCarrega::executa(Simulador& sim, const std::string* p, int n) {
    if (!sintaxeOk(n == 1)) return;
    std::string erro;
    Fabrica* nova = Fabrica::deFicheiro(p[0], erro);
    if (nova == 0) {
        std::cout << "A fabrica nao foi criada: " << erro << "\n";
        return;
    }
    sim.defineFabrica(nova);
    sim.atualiza("Mapa " + p[0] + " carregado.");
}

// ================= compra =================

ComandoCompra::ComandoCompra()
    : Comando("compra", "compra <tipo> <lc> <dir>",
              "Parametros: tipo = p (perfuradora), t (transportador), r (refinaria),\n"
              "            o (oficina), s (silo) ou l (lancador);\n"
              "            lc = posicao; dir = direcao de saida (c, b, e, d).\n"
              "Efeito: compra a maquina (paga o custo) e coloca-a na posicao lc.\n"
              "Falha se: a posicao estiver fora da fabrica, ocupada ou for cratera,\n"
              "          ou se nao houver creditos suficientes.\n"
              "Exemplo: compra t ce d", true, false) {}

void ComandoCompra::executa(Simulador& sim, const std::string* p, int n) {
    int l = 0, c = 0;
    char dir = 'c';
    if (!sintaxeOk(n == 3 && p[0].length() == 1 && leLc(p[1], l, c) && leDirecao(p[2], dir))) return;

    Fabrica& f = sim.getFabrica();
    Maquina* m = Maquina::cria(p[0][0], l, c, dir);
    if (m == 0) {
        sintaxeOk(false);   // tipo de maquina desconhecido
        return;
    }
    if (!f.dentro(l, c))
        std::cout << "A posicao " << p[1] << " esta fora da fabrica.\n";
    else if (!f.getTerreno(l, c).permiteMaquina())
        std::cout << "Nao se pode construir numa cratera (" << p[1] << ").\n";
    else if (f.getMaquina(l, c) != 0)
        std::cout << "A posicao " << p[1] << " ja esta ocupada.\n";
    else if (!f.gasta(m->custo()))
        std::cout << "Creditos insuficientes: " << m->nome() << " custa " << m->custo()
                  << " e so tem " << f.getCreditos() << ".\n";
    else {
        f.colocaMaquina(m);
        sim.atualiza("Comprado " + m->nome() + " em " + p[1] + " (-" + std::to_string(m->custo()) + ")."
                     + avisoCreditos(f));
        return;
    }
    delete m;   // nao foi colocada na fabrica
}

// ================= vende =================

ComandoVende::ComandoVende()
    : Comando("vende", "vende <lc>",
              "Parametros: lc = posicao da maquina.\n"
              "Efeito: vende a maquina; a fabrica recebe "
              + std::to_string(Settings::maquina_percentagem_venda) + "% do custo\n"
              "        e os itens que estavam dentro da maquina perdem-se.\n"
              "Falha se: nao existir maquina nessa posicao.\n"
              "Exemplo: vende ce", true, false) {}

void ComandoVende::executa(Simulador& sim, const std::string* p, int n) {
    int l = 0, c = 0;
    if (!sintaxeOk(n == 1 && leLc(p[0], l, c))) return;
    Fabrica& f = sim.getFabrica();
    Maquina* m = maquinaEm(f, l, c);
    if (m == 0) return;

    int valor = m->custo() * Settings::maquina_percentagem_venda / 100;
    std::string nomeMaquina = m->nome();
    f.destroiMaquina(l, c);
    f.ganha(valor);
    sim.atualiza("Vendido " + nomeMaquina + " em " + p[0] + " (+" + std::to_string(valor) + ").");
}

// ================= roda =================

ComandoRoda::ComandoRoda()
    : Comando("roda", "roda <lc> <dir>",
              "Parametros: lc = posicao da maquina; dir = nova direcao de saida (c, b, e, d).\n"
              "Efeito: muda a direcao de saida da maquina.\n"
              "Falha se: nao existir maquina nessa posicao.\n"
              "Exemplo: roda ce b", true, false) {}

void ComandoRoda::executa(Simulador& sim, const std::string* p, int n) {
    int l = 0, c = 0;
    char dir = 'c';
    if (!sintaxeOk(n == 2 && leLc(p[0], l, c) && leDirecao(p[1], dir))) return;
    Maquina* m = maquinaEm(sim.getFabrica(), l, c);
    if (m == 0) return;
    m->setDirecao(dir);
    sim.atualiza(m->nome() + " em " + p[0] + " virado para " + dir + ".");
}

// ================= avanca =================

ComandoAvanca::ComandoAvanca()
    : Comando("avanca", "avanca [n]",
              "Parametros: n = numero de instantes (inteiro positivo; se faltar, 1).\n"
              "Efeito: avanca n instantes, um de cada vez; em cada um as maquinas atuam\n"
              "        e o ecra e mostrado com o resumo do que aconteceu.\n"
              "Falha se: n nao for um inteiro positivo.\n"
              "Exemplo: avanca 10", true, false) {}

void ComandoAvanca::executa(Simulador& sim, const std::string* p, int n) {
    int instantes = 1;
    if (!sintaxeOk(n == 0 || (n == 1 && leInteiro(p[0], instantes) && instantes >= 1))) return;
    for (int i = 0; i < instantes; ++i)
        sim.avancaUmInstante();
}

// ================= estado =================

ComandoEstado::ComandoEstado()
    : Comando("estado", "estado",
              "Parametros: nenhum.\n"
              "Efeito: mostra o instante, os creditos, as maquinas (tipo, posicao, direcao\n"
              "        e conteudo), os engenheiros e os itens enviados para a Terra.\n"
              "Exemplo: estado", true, false) {}

void ComandoEstado::executa(Simulador& sim, const std::string*, int n) {
    if (!sintaxeOk(n == 0)) return;
    const Fabrica& f = sim.getFabrica();
    std::cout << "\n--- Estado ---\n"
              << "Instante: " << f.getInstante() << "\n"
              << "Creditos: " << f.getCreditos() << "\n";

    std::cout << "Engenheiros (" << f.numeroEngenheiros() << "):\n";
    for (int i = 0; i < f.numeroEngenheiros(); ++i) {
        const Engenheiro& e = f.getEngenheiroNum(i);
        std::cout << " " << e.getId() << " " << e.getNome() << ": ";
        if (e.livre()) {
            std::cout << "livre\n";
        } else {
            const Maquina* m = e.getMaquina();
            std::cout << m->nome() << " em " << Fabrica::textoPosicao(m->getLinha(), m->getColuna()) << "\n";
        }
    }

    std::cout << "Itens enviados para a Terra:\n";
    for (int k = 0; k < Item::NUM_TIPOS; ++k) {
        Item* tipo = Item::cria(Item::tipo(k));
        std::cout << " " << tipo->nome() << " (" << tipo->simbolo() << "): " << f.getEnviados(k) << "\n";
        delete tipo;
    }

    std::cout << "Maquinas (" << f.numeroMaquinas() << "):\n";
    for (int i = 0; i < f.getLinhas(); ++i)
        for (int j = 0; j < f.getColunas(); ++j) {
            Maquina* m = f.getMaquina(i, j);
            if (m != 0)
                std::cout << " " << Fabrica::textoPosicao(i, j) << ": " << m->nome()
                          << ", direcao " << m->getDirecao()
                          << ", engenheiros: " << f.engenheirosDe(m) << "\n" << m->detalhe();
        }
}

// ================= lposicao =================

ComandoLposicao::ComandoLposicao()
    : Comando("lposicao", "lposicao <lc> [n]",
              "Parametros: lc = posicao; n = raio (inteiro, opcional).\n"
              "Efeito: mostra o terreno (e a quantidade, se for deposito) e a maquina que la\n"
              "        estiver, com os itens e a configuracao. Com n, mostra todas as\n"
              "        posicoes do quadrado de raio n centrado em lc.\n"
              "Falha se: a posicao estiver fora da fabrica.\n"
              "Exemplo: lposicao df 2", true, false) {}

void ComandoLposicao::executa(Simulador& sim, const std::string* p, int n) {
    int l = 0, c = 0, raio = 0;
    if (!sintaxeOk((n == 1 || n == 2) && leLc(p[0], l, c) && (n == 1 || leInteiro(p[1], raio)))) return;

    const Fabrica& f = sim.getFabrica();
    if (!f.dentro(l, c)) {
        std::cout << "A posicao esta fora da fabrica.\n";
        return;
    }
    if (raio > Fabrica::MAX_LINHAS) raio = Fabrica::MAX_LINHAS;   // ja cobre a fabrica toda
    for (int i = l - raio; i <= l + raio; ++i)
        for (int j = c - raio; j <= c + raio; ++j)
            if (f.dentro(i, j))
                mostraPosicao(f, i, j);
}

// ================= executa =================

ComandoExecuta::ComandoExecuta()
    : Comando("executa", "executa <nome-do-ficheiro>",
              "Parametros: nome-do-ficheiro = ficheiro de texto com um comando por linha.\n"
              "Efeito: executa os comandos do ficheiro como se fossem escritos no teclado.\n"
              "Falha se: o ficheiro nao existir.\n"
              "Exemplo: executa teste1.txt", false, false) {}

void ComandoExecuta::executa(Simulador& sim, const std::string* p, int n) {
    if (sintaxeOk(n == 1))
        sim.executaFicheiro(p[0]);
}

// ================= ajuda =================

ComandoAjuda::ComandoAjuda()
    : Comando("ajuda", "ajuda [comando]",
              "Parametros: comando = nome de um comando (opcional).\n"
              "Efeito: sem parametro, lista todos os comandos com a sua sintaxe;\n"
              "        com parametro, mostra a ajuda detalhada desse comando.\n"
              "Falha se: o comando indicado nao existir.\n"
              "Exemplo: ajuda compra", false, false) {}

void ComandoAjuda::executa(Simulador&, const std::string* p, int n) {
    if (!sintaxeOk(n <= 1)) return;

    if (n == 1) {
        Comando* c = Comando::cria(p[0]);
        if (c == 0) std::cout << "Nao existe o comando '" << p[0] << "'.\n";
        else        c->ajuda();
        delete c;
        return;
    }

    std::string nomes[] = { "fabrica", "carrega", "avanca", "compra", "vende", "roda", "melhora",
                            "contrata", "atribui", "despede", "estado", "lposicao",
                            "grava", "recupera", "executa", "ajuda", "fim" };
    std::cout << "\nComandos (escreva 'ajuda <comando>' para mais detalhe):\n";
    for (std::string nome : nomes) {
        Comando* c = Comando::cria(nome);
        std::cout << "  " << c->getSintaxe() << "\n";
        delete c;
    }
}

// ================= fim =================

ComandoFim::ComandoFim()
    : Comando("fim", "fim",
              "Parametros: nenhum.\n"
              "Efeito: termina o simulador, libertando toda a memoria.\n"
              "Exemplo: fim", false, false) {}

void ComandoFim::executa(Simulador& sim, const std::string*, int n) {
    if (!sintaxeOk(n == 0)) return;
    sim.termina();
    std::cout << "A terminar o simulador.\n";
}

// ================= melhora =================

ComandoMelhora::ComandoMelhora()
    : Comando("melhora", "melhora <lc>",
              "Parametros: lc = posicao da maquina.\n"
              "Efeito: melhora a maquina, pagando o custo da melhoria.\n"
              "Falha se: nao houver maquina, nao for melhoravel ou nao houver creditos.\n"
              "Exemplo: melhora hi", true, false) {}

void ComandoMelhora::executa(Simulador& sim, const std::string* p, int n) {
    int l = 0, c = 0;
    if (!sintaxeOk(n == 1 && leLc(p[0], l, c))) return;
    Fabrica& f = sim.getFabrica();
    Maquina* m = maquinaEm(f, l, c);
    if (m == 0) return;

    int custo = m->custoMelhoria();
    if (custo < 0) {
        std::cout << m->nome() << " em " << p[0] << " nao e melhoravel (ou ja esta no maximo).\n";
        return;
    }
    if (!f.gasta(custo)) {
        std::cout << "Creditos insuficientes: a melhoria custa " << custo << " e so tem " << f.getCreditos() << ".\n";
        return;
    }
    m->melhora();
    sim.atualiza("Melhorado " + m->nome() + " em " + p[0] + " (-" + std::to_string(custo) + ")." + avisoCreditos(f));
}

// ================= contrata =================

ComandoContrata::ComandoContrata()
    : Comando("contrata", "contrata <nome>",
              "Parametros: nome = nome do engenheiro.\n"
              "Efeito: contrata um engenheiro, que fica livre.\n"
              "Falha se: nao houver creditos.\n"
              "Exemplo: contrata joaquim", true, false) {}

void ComandoContrata::executa(Simulador& sim, const std::string* p, int n) {
    if (!sintaxeOk(n == 1)) return;
    Fabrica& f = sim.getFabrica();
    int custo = Settings::engenheiro_custo_contratacao;
    if (!f.gasta(custo)) {
        std::cout << "Creditos insuficientes: contratar custa " << custo << " e so tem " << f.getCreditos() << ".\n";
        return;
    }
    int id = f.contrata(p[0])->getId();   // lido ja: sem creditos o engenheiro sai e e apagado
    sim.atualiza("Contratado o engenheiro " + std::to_string(id) + " (" + p[0] + ") (-"
                 + std::to_string(custo) + ")." + avisoCreditos(f));
}

// ================= atribui =================

ComandoAtribui::ComandoAtribui()
    : Comando("atribui", "atribui <id> <lc>",
              "Parametros: id = numero do engenheiro; lc = posicao da maquina.\n"
              "Efeito: associa o engenheiro a maquina (deixa a anterior, se tinha).\n"
              "Falha se: o engenheiro ou a maquina nao existirem.\n"
              "Exemplo: atribui 2 hr", true, false) {}

void ComandoAtribui::executa(Simulador& sim, const std::string* p, int n) {
    int id = 0, l = 0, c = 0;
    if (!sintaxeOk(n == 2 && leInteiro(p[0], id) && leLc(p[1], l, c))) return;
    Fabrica& f = sim.getFabrica();
    Engenheiro* e = f.procuraEngenheiro(id);
    if (e == 0) {
        std::cout << "Nao existe o engenheiro " << id << ".\n";
        return;
    }
    Maquina* m = maquinaEm(f, l, c);
    if (m == 0) return;
    f.atribui(e, m);
    sim.atualiza("Engenheiro " + p[0] + " (" + e->getNome() + ") atribuido a " + m->nome() + " em " + p[1] + ".");
}

// ================= despede =================

ComandoDespede::ComandoDespede()
    : Comando("despede", "despede <id>",
              "Parametros: id = numero do engenheiro.\n"
              "Efeito: o engenheiro deixa a fabrica e de receber salario.\n"
              "Falha se: o engenheiro nao existir.\n"
              "Exemplo: despede 2", true, false) {}

void ComandoDespede::executa(Simulador& sim, const std::string* p, int n) {
    int id = 0;
    if (!sintaxeOk(n == 1 && leInteiro(p[0], id))) return;
    Fabrica& f = sim.getFabrica();
    Engenheiro* e = f.procuraEngenheiro(id);
    if (e == 0) {
        std::cout << "Nao existe o engenheiro " << id << ".\n";
        return;
    }
    std::string nome = e->getNome();   // o engenheiro vai ser apagado
    f.despede(e);
    sim.atualiza("Engenheiro " + p[0] + " (" + nome + ") enviado para a Terra.");
}

// ================= grava =================

ComandoGrava::ComandoGrava()
    : Comando("grava", "grava <nome>",
              "Parametros: nome = nome da copia.\n"
              "Efeito: guarda em memoria uma copia da fabrica (substitui outra com o mesmo nome).\n"
              "Exemplo: grava antes", true, false) {}

void ComandoGrava::executa(Simulador& sim, const std::string* p, int n) {
    if (!sintaxeOk(n == 1)) return;
    if (sim.gravaCopia(p[0])) sim.atualiza("Copia '" + p[0] + "' substituida.");
    else                      sim.atualiza("Copia '" + p[0] + "' guardada.");
}

// ================= recupera =================

ComandoRecupera::ComandoRecupera()
    : Comando("recupera", "recupera <nome>",
              "Parametros: nome = nome da copia.\n"
              "Efeito: a fabrica volta a ser como era na copia (engenheiros ficam livres).\n"
              "Falha se: nao existir copia com esse nome.\n"
              "Exemplo: recupera antes", true, false) {}

void ComandoRecupera::executa(Simulador& sim, const std::string* p, int n) {
    if (!sintaxeOk(n == 1)) return;
    if (!sim.recuperaCopia(p[0])) {
        std::cout << "Nao existe nenhuma copia com o nome '" << p[0] << "'.\n";
        return;
    }
    sim.atualiza("Copia '" + p[0] + "' recuperada.");
}
