#pragma once
#include "Entidade.h"

namespace Entidades
{
    namespace Personagens 
    { 
        class Jogador; 
        class Gatao;
    } 

    class NovelodeLa : public Entidade
    {
        private:
            bool  ativo;
            Personagens::Gatao* pGatao;
            float tempoVida;
            int   dano;

        public:
            NovelodeLa();
            ~NovelodeLa();

            void lancar(const sf::Vector2f& origem, const sf::Vector2f& alvo, float rapidez);
            void desativar();
            void setGatao(Personagens::Gatao* pG);
            void colidirJog(Entidades::Personagens::Jogador* pJog);
            void executar();
            void salvar();

            bool getAtivo() const { return ativo; }
            
    };
}