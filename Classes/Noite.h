#pragma once
#include "Fase.h"
#include "Roseira.h"
#include "Gatao.h"

namespace Fases {

class Noite : public Fase {

    private:
        const int maxChefoes;
        const int maxObsDificeis;

        Entidades::Personagens::Gatao* pGatao;
        Obstaculos::Roseira* pRoseira;

    private:
        void criarChefoes();
        void criarObsDificil();
        void criarProjeteis();

        void criarInimigos();
        void criarObstaculos();

    public:
        Noite();
        ~Noite();
};
}