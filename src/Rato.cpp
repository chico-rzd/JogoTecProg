#include <SFML/Graphics.hpp>
#include <fstream>
#include "Rato.h"
#include "Constantes.h"
#include "Gerenciador_Grafico.h"

const float TEMPO_CORRENDO = 1.5f;
const float TEMPO_PARADO = 0.7f;

namespace Entidades {

    Personagens::Rato::Rato(float posX, float posY, float limE, float limD, float vel, int dirc, int n_mal)
    : Inimigo(posX, posY, limE, limD, vel, dirc, n_mal), 
    pJogador(NULL), raio(200.0f), tempo(0.0f), correndo(true)
    {

        num_vidas = 1;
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
        if(p == NULL) return;

        p->sofrerDano(nivel_maldade);
        p->perderPontos(1);
    }

    void Personagens::Rato::mover()
    {
        if(correndo)
            patrulhar(jogadorPerto(pJogador, raio) ? 2.5f : 1.0f);

        gravitar();
        atualizarFigura();
    }



    void Personagens::Rato::executar()
    {
        if(!estaVivo()) return;

        tempo += pGG->getDeltaTempo();

        if(jogadorPerto(pJogador, raio))
        {
            correndo = true;
            tempo = 0.0f;
        }
        else if(tempo >= (correndo ? TEMPO_CORRENDO : TEMPO_PARADO))
        {
            correndo = !correndo;
            tempo = 0.0f;
        }

        mover();
    }

    void Personagens::Rato::salvar()
    {
        if(!estaVivo()) return;

        std::ofstream arquivo(ARQ_RATOS, std::ios::app);
        if(!arquivo) return;

        buffer = &arquivo;
        salvarDataBuffer();
        *buffer << tempo << ' ' << correndo << '\n';
        buffer = NULL;
    }

    sf::FloatRect Personagens::Rato::getLimitesEntidade() const
    {
        const float margemX = 0.33f;
        const float margemY = 0.18f;
        const float proporcaoLargura = 0.50;
        const float proporcaoAltura = 0.28f;

        sf::FloatRect figura = Entidade::getLimitesEntidade();

        return sf::FloatRect(figura.left + margemX * figura.width,
                            figura.top + margemY * figura.height,
                            proporcaoLargura * figura.width,
                            proporcaoAltura * figura.height);
                         
    }

}