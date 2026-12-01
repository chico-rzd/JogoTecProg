#include "Gatao.h"
#include "NovelodeLa.h"
#include "Constantes.h"
#include <SFML/Graphics.hpp>
#include "Gerenciador_Grafico.h"
#include <fstream>

const short int FORCA_MAXIMA = 5;
const float TEMPO_RECARGA = 4.0f;

namespace Entidades
{

    Personagens::Gatao::Gatao(float posX, float posY, float limE, float limD, float vel, int dirc, int n_mal)
    : Inimigo(posX, posY, limE, limD, vel, dirc, n_mal), pJogador(NULL), pJogador2(NULL),
      pProjetil(NULL), tempoRecarga(1.0f), forca(1)

    {   
        carregaImagem("assets/gatao.png");

        if(pFigura)
        pFigura->setSize(sf::Vector2f(TAM_GATAO, TAM_GATAO));

        atualizarFigura();
    }

    Personagens::Gatao::~Gatao()
    {

    }


    void Personagens::Gatao::danificar(Personagens::Jogador* p)
    {
        if(p == NULL) return;

        p->sofrerDano(nivel_maldade);
        acertou();
    }

    void Personagens::Gatao::acertou()
    {
        if(forca < FORCA_MAXIMA)
            forca++;
    }

    void Personagens::Gatao::setJogador(Jogador* j)
    {
        if(pJogador == NULL)
            pJogador = j;
        else
            pJogador2 = j;
    }

    void Personagens::Gatao::setProjetil(NovelodeLa* p)
    {
        pProjetil = p;

        if(pProjetil != NULL)
            pProjetil->setGatao(this);
    }

    Personagens::Jogador* Personagens::Gatao::escolherAlvo() const
    {
        Jogador* alvos[2] = { pJogador, pJogador2 };
        Jogador* escolhido = NULL;
        float menor = 0.0f;

        for(int i = 0; i < 2; i++)
        {
            if(alvos[i] == NULL || alvos[i]->estaMorto()) continue;

            const float dx = std::fabs(alvos[i]->getPosicaoX() - x);
            const float dy = std::fabs(alvos[i]->getPosicaoY() - y);

            if(dx > RAIO_PERSEGUIR_X || dy > RAIO_PERSEGUIR_Y) continue;

            if(escolhido == NULL || dx < menor)
            {
                escolhido = alvos[i];
                menor = dx;
            }
        }

        return escolhido;
    }

    void Personagens::Gatao::morrer()
    {
        Inimigo::morrer();

        if(pProjetil != NULL)
            pProjetil->desativar();
    }

    void Personagens::Gatao::atirar()
    {
        tempoRecarga -= pGG->getDeltaTempo();

        if(pProjetil == NULL || pProjetil->getAtivo() || tempoRecarga > 0.0f) return;

        Jogador* alvo = escolherAlvo();
        if(alvo == NULL) return;

        const sf::FloatRect meu = getLimitesEntidade();
        const sf::FloatRect dele = alvo->getLimitesEntidade();

        pProjetil->lancar(sf::Vector2f(meu.left + meu.width / 2.0f, meu.top + meu.height / 3.0f),
                          sf::Vector2f(dele.left + dele.width / 2.0f, dele.top + dele.height / 2.0f),
                          550.0f + 30.0f * forca);

        tempoRecarga = TEMPO_RECARGA;
    }

    void Personagens::Gatao::mover()
    {
        patrulhar();
        gravitar();
        atualizarFigura();
    }

    void Personagens::Gatao::executar()
    {
        if(!estaVivo()) return;

        mover();
        atirar();

    }

    void Personagens::Gatao::salvar()
    {
        if(!estaVivo()) return;

        std::ofstream arquivo(ARQ_GATOES, std::ios::app);
        std::ofstream relacoes(ARQ_RELACOES, std::ios::app);
        if(!arquivo || !relacoes) return;

        buffer = &arquivo;
        salvarDataBuffer();
        *buffer << forca << ' ' << tempoRecarga << '\n';
        buffer = NULL;

        if(pProjetil != NULL)
            relacoes << id << ' ' << pProjetil->getId() << '\n';
    }

    sf::FloatRect Personagens::Gatao::getLimitesEntidade() const
    {
        const float margemX = 0.15f;
        const float margemY = 0.20f;
        const float proporcaoLargura = 0.80f;
        const float proporcaoAltura = 0.75f;

        sf::FloatRect figura = Entidade::getLimitesEntidade();

        return sf::FloatRect(figura.left + margemX * figura.width,
                            figura.top + margemY * figura.height,
                            proporcaoLargura * figura.width,
                            proporcaoAltura * figura.height);
                         
    }
}