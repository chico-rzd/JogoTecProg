#include "Fase.h"
#include "Chao.h"
#include <cstdlib>

const int MIN_INI = 3;
const int MAX_INI = 4;


namespace Fases
{
    Fase::Fase()
        : Ente(), lista_ents(NULL), GC(NULL), pRato(NULL), pChao(NULL)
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
        const int n = MIN_INI + std::rand() % (MAX_INI - MIN_INI + 1);

        for(int i = 0; i < n; i++){

            float x = 370.0f + i * 50.0f;

            pRato = new Entidades::Personagens::Rato(x, 120.0f, x - 30.0f, x + 150.0f, 100.0f, 1, 1);
            lista_ents->incluir(pRato);
            GC->incluirInimigo(pRato);

        }
    }

    void Fase::criarPlataformas()
    {
        incluirPlataforma(0.0f, 180.0f, 1020.0f, 48.0f);
        incluirPlataforma(200.0f, 360.0f, 1200.0f, 48.0f, true);
        // incluirPlataforma(0.0f, 652.0f, 1288.0f, 48.0f);
        //incluirPlataforma(250.0f, 480.0f, 276.0f, 48.0f);
        //incluirPlataforma(715.0f, 480.0f, 276.0f, 48.0f);
    }

    void Fase::incluirPlataforma(float x, float y, float largura, float altura, bool fragilidade)
    {
        Obstaculos::Plataforma* pPlat = new Obstaculos::Plataforma(x, y, largura, altura, fragilidade);

        lista_ents->incluir(pPlat);
        GC->incluirObstaculo(pPlat);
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
        pChao = new Entidades::Chao(0.0f, 652.0f, 1288.0f, 48.0f);
        GC->incluirChao(pChao);
    }
    
}