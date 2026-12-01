#pragma once
#include "Inimigo.h"
#include "Jogador.h"
#include <SFML/Graphics.hpp>
#include <cmath>

const float RAIO_PERSEGUIR_X = 200.0f;
const float RAIO_PERSEGUIR_Y = 200.0f;


namespace Entidades
{
    class NovelodeLa;

    namespace Personagens
    {
        class Gatao: public Inimigo
        {
            private:
                Jogador* pJogador;
                NovelodeLa* pProjetil;
                float tempoRecarga;
                

                void atirar();
        
            public:

                Gatao(float posX, float posY, float limE, float limD, float vel, int dirc, int n_mal);
                ~Gatao();

                
                void danificar(Entidades::Personagens::Jogador* p);
                void mover();
                void morrer();
                void executar();
                void salvar();
                void setProjetil(NovelodeLa* p) { pProjetil = p; };

                void setJogador(Jogador* j) { pJogador = j; }
                sf::FloatRect getLimitesEntidade() const;
        };
    }
}