#include "NovelodeLa.h"
#include "Gerenciador_Grafico.h"
#include "Jogador.h"

namespace Entidades
{
    NovelodeLa::NovelodeLa() : Entidade(), ativo(false), velocidadeX(0.0f), tempoVida(0.0f), dano(1)
    {
        carregaImagem("assets/novelodela.png");

        if(pFigura)
        {
            pFigura->setSize(sf::Vector2f(20.0f,20.0f));
        
        }

        x = -1000.0f;
        y = -1000.0f;

        atualizarFigura();
        
    }

    NovelodeLa::~NovelodeLa()
    {

    }

    void NovelodeLa::lancar(float x_, float y_, float direcao)
    {
        x = x_;
        y = y_;

        velocidadeX = 350.0f * direcao;
        tempoVida = 3.0f;
        ativo = true;
    }

    void NovelodeLa::colidirJog(Entidades::Personagens::Jogador* pJog)
    {
        if(!ativo || pJog == NULL) return;

        pJog->sofrerDano(dano);
        ativo = false;
        x = -1000.0f;
        atualizarFigura();

    }

    void NovelodeLa::executar()
    {
        if(!ativo) return;

        float dt = pGG->getDeltaTempo();
        x += velocidadeX * dt;
        tempoVida -= dt;

        if(tempoVida <= 0.0f || x < -50.0f || x > 1330.0f)
        {
            ativo = false;
            x = -1000.0f;
        }
        atualizarFigura();
    }

    
    void NovelodeLa::salvar()
    {

    }


} 
