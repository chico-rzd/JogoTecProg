#include "Dia.h"
const int MIN_INI = 3;
const int MAX_INI = 4;

namespace Fases
{
    Dia::Dia() : Fase(), maxInimMedios(5), pCachorro(NULL), pPoca(NULL), pRoseira(NULL), pGatao(NULL)
    {
        inicializar();      
        criarInimigos();
        criarObstaculos();
    }

    Dia::~Dia() {}

    void Dia::criarInimigos()
    {
        criarInimMedios();
        criarInimDificeis();
    }

    void Dia::criarObstaculos()
    {
        criarObstMedios();
        criarObstDificeis();
    }

    void Dia::criarInimMedios() 
    {   
        const int n = MIN_INI + std::rand() % (MAX_INI - MIN_INI + 1);

        for(int i = 0; i < n; i++)
        {
            float x = 400.0f + i * 80.0f;

            pCachorro = new Entidades::Personagens::Cachorro(x, 550.0f, x - 50.0f, x + 150.0f, 100.0f, 1, 2);
            lista_ents->incluir(pCachorro);
            GC->incluirInimigo(pCachorro);

        }

    }

    void Dia::criarInimDificeis()
    {
        const int n = MIN_INI + std::rand() % (MAX_INI - MIN_INI + 1);

        for(int i = 0; i < n; i++) //cada inimigo nasce a 80px do anterior 
        {
            float x = 400.0f + i * 80.0f;

            pGatao = new Entidades::Personagens::Gatao(x, 530.0f, x - 50.0f, x + 150.0f, 120.0f, 1, 4);
            lista_ents->incluir(pGatao);
            GC->incluirInimigo(pGatao);
        }
    }

    void Dia::criarObstMedios() 
    {
        pPoca = new Obstaculos::Poca(600.0f, 350.0f, 1); //colocar algum N inteiro na criação da Poca altera o quanto de dano é causado
        lista_ents->incluir(pPoca);
        GC->incluirObstaculo(pPoca);
        
    }   
    void Dia::criarObstDificeis()
    {
        pRoseira = new Obstaculos::Roseira(950.0f, 558.0f, 1);
        lista_ents->incluir(pRoseira);
        GC->incluirObstaculo(pRoseira);
    }
}