#include <SFML\Graphics.hpp>
#include "Rato.h"
#include "Constantes.h"
#include "Gerenciador_Grafico.h"

namespace Entidades {

    Personagens::Rato::Rato(float posX, float posY, float limE, float limD, float vel, int dirc, int n_mal)
    : Inimigo(posX, posY, limE, limD, vel, dirc, n_mal), 
    pJogador (NULL)
    {

        carregaImagem("assets/rato.png");

        if(pFigura)
            pFigura->setSize(sf::Vector2f(TAM_RATO, TAM_RATO));

        atualizarFigura();

    }

    Personagens::Rato::~Rato()
    {

    }

    void Personagens::Rato::danificar(Personagens::Jogador* p) 
    {
        if(p == NULL){
        return;
        }
    
        p->sofrerDano(nivel_maldade);

    }

    void Personagens::Rato::mover() 
    {
        x += velocidade * direcao * pGG->getDeltaTempo();

        if (x >= lim_direita)
        {
            x = lim_direita;
            direcao = -1;
        }
        else if (x <= lim_esquerda)
        {
            x = lim_esquerda;
            direcao = 1;
        }

        gravitar();
        atualizarFigura();

    }

    void Personagens::Rato::morrer()
    {
        Inimigo::morrer();
        x = -1000.0f;
        atualizarFigura();
    }

    void Personagens::Rato::executar() 
    {
        if(!estaVivo()) return;
        mover();
    }

    void Personagens::Rato::salvar()
    {

    }

    sf::FloatRect Personagens::Rato::getLimitesEntidade() const
    {
        const float margemX = 0.15f;
        const float margemY = 0.20f;
        const float proporcaoLargura = 0.62f;
        const float proporcaoAltura = 0.40f;

        sf::FloatRect figura = Entidade::getLimitesEntidade();

        return sf::FloatRect(figura.left + margemX * figura.width,
                            figura.top + margemY * figura.height,
                            proporcaoLargura * figura.width,
                            proporcaoAltura * figura.height);
                         
    }

}