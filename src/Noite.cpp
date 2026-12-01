#include "Noite.h"
#include "Constantes.h"

namespace Fases {

   Noite::Noite() : Fase(), maxChefoes(4), maxObsDificeis(4), pGatao(NULL), pRoseira(NULL), numJogadores(0)
    {
        inicializar();
        pFigura->setFillColor(sf::Color(110, 110, 170)); //muda o cenario para noite
        criarInimigos();
        criarObstaculos();
    }

    Noite::~Noite() {}

    void Noite::criarInimigos()
    {
        criarChefoes();
    }

    void Noite::criarProjeteis(Entidades::Personagens::Gatao* pG)
    {
        Entidades::NovelodeLa* pN = new Entidades::NovelodeLa();
        lista_ents->incluir(pN);
        GC->incluirProjetil(pN);
        pG->setProjetil(pN);
    }

    void Noite::incluirJogador(Entidades::Personagens::Jogador* pJogador)
    {
        Fase::incluirJogador(pJogador);   // faz o que a fase sempre faz

        for(size_t i = 0; i < gatoes.size(); i++)
        {
            if(numJogadores == 0 || i % 2 == 1)
                gatoes[i]->setJogador(pJogador);
        }
        numJogadores++;
    }

    void Noite::criarObstaculos()
    {
        criarObsDificil();
    }

    void Noite::criarChefoes()
    {
        const int n = sortearQntd(maxChefoes);

        for(int i = 0; i < n; i++)
        {
            float limEsq, limDir, ySuperficie;
            pontoInimigo(i, limEsq, limDir, ySuperficie);

            float velocidadeGatao = 100.0f + i * 15.0f;
            int direcaoInicial = (i % 2 == 0) ? 1 : -1;

            pGatao = new Entidades::Personagens::Gatao(limEsq, ySuperficie - TAM_GATAO - FOLGA_QUEDA, limEsq, limDir,
                                                       velocidadeGatao, direcaoInicial, 4);
            lista_ents->incluir(pGatao);
            GC->incluirInimigo(pGatao);
            gatoes.push_back(pGatao);

            criarProjeteis(pGatao);
        }
    }

    void Noite::criarObsDificil()
    {
        const int n = sortearQntd(maxObsDificeis);

        for(int i = 0; i < n; i++)
        {
            float x, ySuperficie;
            pontoObstaculo(i, x, ySuperficie);

            pRoseira = new Obstaculos::Roseira(x, ySuperficie - LARG_ROSEIRA, 1);
            lista_ents->incluir(pRoseira);
            GC->incluirObstaculo(pRoseira);
        }
    }

}