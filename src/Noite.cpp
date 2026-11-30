#include "Noite.h"
#include "Constantes.h"

namespace Fases {

   Noite::Noite() : Fase(), maxChefoes(4), maxObsDificeis(4), pGatao(NULL), pRoseira(NULL)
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

    void Noite::criarObstaculos()
    {
        criarObsDificil();
    }

    void Noite::criarChefoes()
    {
        const int n = sortearQntd(maxChefoes);

        for(int i = 0; i < n; i++)
        {
            sf::FloatRect faixa = proximaFaixa();

            float velocidadeGatao = 100.0f + i * 15.0f;
            int direcaoInicial = (i % 2 == 0) ? 1 : -1;

            float limiteDireita = faixa.left + faixa.width - TAM_GATAO;
            pGatao = new Entidades::Personagens::Gatao(faixa.left, 
            faixa.top - TAM_GATAO - FOLGA_QUEDA, 
            faixa.left, 
            limiteDireita,
            velocidadeGatao, 
            direcaoInicial, 4);
            
            lista_ents->incluir(pGatao);
            GC->incluirInimigo(pGatao);
        }
    }

    void Noite::criarObsDificil()
    {
        const int n = sortearQntd(maxObsDificeis);

        for(int i = 0; i < n; i++)
        {
            sf::FloatRect faixa = proximaFaixa();
            float x = faixa.left + (faixa.width - LARG_ROSEIRA) / 2;

            pRoseira = new Obstaculos::Roseira(x, faixa.top - LARG_ROSEIRA, 1);

            lista_ents->incluir(pRoseira);
            GC->incluirObstaculo(pRoseira);
        }
    }

}