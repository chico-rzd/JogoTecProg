#include "Cachorro.h"
#include "Gerenciador_Grafico.h"
#include "Constantes.h"


namespace Entidades {

    Personagens::Cachorro::Cachorro(float posX, float posY, float limE, float limD, float vel, int dirc,int n_mal)
        : Inimigo(posX, posY, limE, limD, vel, dirc, n_mal), pJogador(NULL)
    {
        carregaImagem("assets/cachorro.png");

        if(pFigura)
            pFigura->setSize(sf::Vector2f(TAM_CACHORRO, TAM_CACHORRO));

        atualizarFigura();

    }

    Personagens::Cachorro::~Cachorro()
    {

    }

    void Personagens::Cachorro::danificar(Personagens::Jogador* p) 
    {
        if(p == NULL){
        return;
        }
    
        p->sofrerDano(nivel_maldade);

    }

    void Personagens::Cachorro::morrer()
    {
        Inimigo::morrer();
        x = -1000.0f;
        atualizarFigura();
    }

    void Personagens::Cachorro::mover() 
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

    void Personagens::Cachorro::executar() 
    {
        if(!estaVivo()) return;
        mover();
    }

    void Personagens::Cachorro::salvar()
    {

    }

    sf::FloatRect Personagens::Cachorro::getLimitesEntidade() const
    {
        const float margemX = 0.15f;
        const float margemY = 0.20f;
        const float proporcaoLargura = 0.80;
        const float proporcaoAltura = 0.75f;

        sf::FloatRect figura = Entidade::getLimitesEntidade();

        return sf::FloatRect(figura.left + margemX * figura.width,
                            figura.top + margemY * figura.height,
                            proporcaoLargura * figura.width,
                            proporcaoAltura * figura.height);
                         
    }

}