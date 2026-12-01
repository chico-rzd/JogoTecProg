#pragma once
#include "Obstaculo.h"
#include "Jogador.h"

namespace Obstaculos {
    class Roseira : public Obstaculo 
    {
        private:
            short int danosidade; 
            
        public:
            Roseira(float elast = 50);
            Roseira(float x_, float y_, short int dano = 1);
            ~Roseira(); 
        
        public:
            short int getDano() const;
            void setDano(short int dano);
            void executar();
            void obstaculizar(Entidades::Personagens::Jogador* pJogador);
            void salvarDataBuffer();
            void salvar();
    };
}
