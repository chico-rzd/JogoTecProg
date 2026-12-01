#pragma once
#include "Fase.h"
#include "Cachorro.h"
#include "Poca.h"
#include "Gatao.h"

namespace Fases
{
    class Dia : public Fase
    {
        private:
            const int maxInimMedios;
            const int maxObsMedios;
            const int maxChefoes;
            Entidades::Personagens::Cachorro* pCachorro;
            Obstaculos::Poca* pPoca;
            
        protected:
            void criarInimMedios();
            void criarObstMedios();
            void criarInimigos();
            void criarObstaculos();

        public:
            Dia();
            ~Dia();
    };
}