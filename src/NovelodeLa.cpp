#include "NovelodeLa.h"

namespace Entidades
{
    NovelodeLa::NovelodeLa() : ativo(false), pGatao(NULL)
    {
        carregaImagem("assets/novelodela.png");

        if(pFigura)
        {
            pFigura->setSize(sf::Vector2f(20.0f,20.0f));
        }

        atualizarFigura();
        
    }

    NovelodeLa::~NovelodeLa()
    {

    }

    void NovelodeLa::executar()
    {

    }

    void NovelodeLa::salvar()
    {

    }


} 
