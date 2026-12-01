#include "Fase.h"
#include "Chao.h"
#include "Constantes.h"
#include "Gatao.h"
#include <cstdlib>

namespace Fases
{
    Fase::Fase()
        : Ente(), lista_ents(NULL), GC(NULL), pRato(NULL), pChao(NULL),
          maxInimFaceis(4), minPlataformas(3), maxPlataformas(6)
    {
        lista_ents = new Listas::ListaEntidades();
        GC = new Gerenciadores::Gerenciador_Colisoes();
    }

    Fase::~Fase()
    {
        if(lista_ents){
            delete lista_ents;
            lista_ents = NULL;
        }

        if(GC){
            delete GC;
            GC = NULL;
        }
        if(pChao != NULL){
            delete pChao;
            pChao = NULL;
        }
    }

    void Fase::inicializar()
    {
        criarCenario();
        criarChao();
        criarPlataformas();
        criarInimFaceis();
    }

    void Fase::executar()
    {
        lista_ents->executar();
        pChao->executar();
        GC->executar();
        desenhar();
        pChao->desenhar();
        lista_ents->desenharEntidades();
    }

    void Fase::criarInimFaceis()
    {
        const int n = sortearQntd(maxInimFaceis);
        const int qtdA = n / 2;
        const int qtdB = n - qtdA;

        criarRatosNaPlataforma(X_PLAT_RATOS_A + 10.0f, LARG_PLAT_RATOS_A - 20.0f, Y_PLAT_RATOS_A, qtdA);
        criarRatosNaPlataforma(X_PLAT_RATOS_B + 10.0f, LARG_PLAT_RATOS_B - 20.0f, Y_PLAT_RATOS_B, qtdB);
    }

    void Fase::criarRatosNaPlataforma(float xIni, float largura, float yTopo, int qtd)
    {
        if(qtd <= 0) return;

        const float parte = largura / qtd;

        for(int i = 0; i < qtd; i++)
        {
            float x = xIni + i * parte;
            float velocidadeRato = 100.0f + i * 15.0f;
            int direcaoInicial = (i % 2 == 0) ? 1 : -1;

            pRato = new Entidades::Personagens::Rato(x, yTopo - TAM_RATO - FOLGA_QUEDA, x, x + parte - TAM_RATO,
                                                     velocidadeRato, direcaoInicial, 1);
            lista_ents->incluir(pRato);
            GC->incluirInimigo(pRato);
        }
    }

    void Fase::criarPlataformas()
    {
        const int n = sortearQntd(minPlataformas, maxPlataformas);

        incluirPlataforma(0.0f, 260.0f, 250.0f, ESPESSURA_PLATAFORMA);
        incluirPlataforma(X_PLAT_RATOS_A, Y_PLAT_RATOS_A, LARG_PLAT_RATOS_A, ESPESSURA_PLATAFORMA);
        incluirPlataforma(640.0f, 260.0f, 250.0f, ESPESSURA_PLATAFORMA);
        incluirPlataforma(X_PLAT_RATOS_B, Y_PLAT_RATOS_B, LARG_PLAT_RATOS_B, ESPESSURA_PLATAFORMA);
        incluirPlataforma(640.0f, 520.0f, 220.0f, ESPESSURA_PLATAFORMA, true);

        if(n >= 5) incluirPlataforma(40.0f, 520.0f, 220.0f, ESPESSURA_PLATAFORMA);
    }

    void Fase::incluirPlataforma(float x, float y, float largura, float altura, bool fragilidade)
    {
        Obstaculos::Plataforma* pPlat = new Obstaculos::Plataforma(x, y, largura, altura, fragilidade);

        lista_ents->incluir(pPlat);
        GC->incluirObstaculo(pPlat);
    }

        void Fase::pontoInimigo(int i, float& limEsq, float& limDir, float& ySuperficie) const //aq eu escolho aonde eu quero o inimigo
    {
        switch(i)
        {
            case 0: limEsq = 340.0f; limDir = 420.0f; ySuperficie = Y_CHAO; break;
            case 1: limEsq = 650.0f; limDir = 700.0f; ySuperficie = 260.0f; break;
            case 2: limEsq = 650.0f; limDir = 760.0f; ySuperficie = Y_CHAO; break;
            default: limEsq = 960.0f; limDir = 1040.0f; ySuperficie = Y_CHAO; break;
        }
    }

    void Fase::pontoObstaculo(int i, float& x, float& ySuperficie) const
    {
        switch(i)
        {
            case 0: x = 555.0f; ySuperficie = Y_CHAO; break;
            case 1: x = 815.0f; ySuperficie = 260.0f; break;
            case 2: x = 865.0f; ySuperficie = Y_CHAO; break;
            default: x = 1170.0f; ySuperficie = Y_CHAO; break;
        }
    }

    void Fase::criarCenario()
    {
        carregaImagem("assets/cenario.png");

        pFigura->setSize(sf::Vector2f(1280.0f, 700.0f));
        pFigura->setPosition(0.f, 0.f);
    }

    void Fase::incluirJogador(Entidades::Personagens::Jogador* pJogador)
    {
        lista_ents->incluir(pJogador);
        GC->incluirJogador(pJogador);

    }

    void Fase::criarChao()
    {
        pChao = new Entidades::Chao(0.0f, Y_CHAO, 1288.0f, 48.0f);
        GC->incluirChao(pChao);
    }

    int Fase::sortearQntd(int max) const
    {
        return sortearQntd(MIN_INSTANCIAS, max);
    }

    int Fase::sortearQntd(int minimo, int max) const
    {
        return minimo + std::rand() % (max - minimo + 1);
    }
}