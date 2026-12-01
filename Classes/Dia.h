#pragma once
#include "Fase.h"
#include "Cachorro.h"
#include "Poca.h"

namespace Fases
{
    class Dia : public Fase
    {
        private:
            const int maxInimMedios;
            const int maxObsMedios;
            Entidades::Personagens::Cachorro* pCachorro;
            Obstaculos::Poca* pPoca;
            std::vector<Entidades::Personagens::Cachorro*> cachorros;

        protected:
            void criarInimMedios();
            void criarObstMedios();
            void criarInimigos();
            void criarObstaculos();

        public:
            Dia();
            ~Dia();

            void incluirJogador(Entidades::Personagens::Jogador* pJogador);
    };
}