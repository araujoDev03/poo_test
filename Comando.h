#ifndef COMANDO_H
#define COMANDO_H

#include <string>

class Simulador;
class Fabrica;
class Maquina;

// Classe base de todos os comandos. Cada comando tem a sua ajuda e, no executa(),
// valida os seus parametros e faz a sua acao.
// Comando::cria() devolve um comando novo (new): quem o pede tem de o apagar (delete).
class Comando {
private:
    std::string nomeCmd;
    std::string sintaxeCmd;
    std::string descricaoCmd;
    bool precisaFabrica;   // false nos comandos que funcionam sem fabrica
    bool criaFab;          // true so em 'fabrica' e 'carrega'

protected:
    Comando(const std::string& nome, const std::string& sintaxe, const std::string& descricao,
            bool precisa, bool cria);

    bool sintaxeOk(bool valido) const;   // se valido for falso, mostra o erro de sintaxe
    static bool leInteiro(const std::string& texto, int& valor);
    static bool leDirecao(const std::string& texto, char& dir);
    static bool leLc(const std::string& texto, int& linha, int& coluna);
    static Maquina* maquinaEm(Fabrica& f, int linha, int coluna);
    static void mostraPosicao(const Fabrica& f, int linha, int coluna);
    static std::string avisoCreditos(Fabrica& f);   // "" ou "\n" + aviso, se os engenheiros sairam sem creditos

public:
    virtual ~Comando() {}

    static Comando* cria(const std::string& palavra);   // 0 se o comando nao existir

    std::string getNome() const { return nomeCmd; }
    std::string getSintaxe() const { return sintaxeCmd; }
    bool requerFabrica() const { return precisaFabrica; }
    bool criaFabrica() const { return criaFab; }
    void ajuda() const;

    // p: os parametros (sem o nome do comando); n: quantos sao
    virtual void executa(Simulador& sim, const std::string* p, int n) = 0;
};

class ComandoFabrica : public Comando {
public:
    ComandoFabrica();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoCarrega : public Comando {
public:
    ComandoCarrega();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoCompra : public Comando {
public:
    ComandoCompra();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoVende : public Comando {
public:
    ComandoVende();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoRoda : public Comando {
public:
    ComandoRoda();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoAvanca : public Comando {
public:
    ComandoAvanca();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoEstado : public Comando {
public:
    ComandoEstado();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoLposicao : public Comando {
public:
    ComandoLposicao();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoExecuta : public Comando {
public:
    ComandoExecuta();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoAjuda : public Comando {
public:
    ComandoAjuda();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoFim : public Comando {
public:
    ComandoFim();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoMelhora : public Comando {
public:
    ComandoMelhora();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoContrata : public Comando {
public:
    ComandoContrata();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoAtribui : public Comando {
public:
    ComandoAtribui();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoDespede : public Comando {
public:
    ComandoDespede();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoGrava : public Comando {
public:
    ComandoGrava();
    void executa(Simulador& sim, const std::string* p, int n);
};

class ComandoRecupera : public Comando {
public:
    ComandoRecupera();
    void executa(Simulador& sim, const std::string* p, int n);
};

#endif
