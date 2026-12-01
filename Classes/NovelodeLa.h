#pragma once
#include "Entidade.h"

namespace Entidades
{
    namespace Personagens 
    { 
        class Jogador; 
    } 

    class NovelodeLa : public Entidade
    {
        private:
            bool  ativo;
            float velocidadeX;
            float tempoVida;
            int   dano;

        public:
            NovelodeLa();
            ~NovelodeLa();

            void lancar(float x_, float y_, float direcao);  
            void colidirJog(Entidades::Personagens::Jogador* pJog);
            void executar();
            void salvar();

            bool getAtivo() const { return ativo; }
            
    };
}