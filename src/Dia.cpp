#include "Dia.h"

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
        //criarInimDificeis();
    }

    void Dia::criarObstaculos()
    {
        criarObstMedios();
        criarObstDificeis();
    }

    void Dia::criarInimMedios() 
    {   
        pCachorro = new Entidades::Personagens::Cachorro(900.0f, 552.0f, 500.0f, 900.0f, 180.0f, 1, 2);
        lista_ents->incluir(pCachorro);
        GC->incluirInimigo(pCachorro);

    }

    /*void Dia::criarInimDificeis()
    {
        pGatao = new Entidades::Personagens::Gatao(500.0f, 464.0f, 500.0f, 800.0f,180.0f, 1, 4);
        lista_ents->incluir(pGatao);
        GC->incluirInimigo(pGatao);
    }*/

    void Dia::criarObstMedios() 
    {
        pPoca = new Obstaculos::Poca(600.0f, 344.0f, 1); //colocar algum N inteiro na criação da Poca altera o quanto de dano é causado
        lista_ents->incluir(pPoca);
        GC->incluirObstaculo(pPoca);
        
    }   
    void Dia::criarObstDificeis()
    {
        pRoseira = new Obstaculos::Roseira(900.0f, 502.0f, 0);
        lista_ents->incluir(pRoseira);
        GC->incluirObstaculo(pRoseira);
    }
}