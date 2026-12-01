#pragma once

#include "Entidade.h"
#include "Inimigo.h"
#include "Jogador.h"
#include "NovelodeLa.h"
#include "Obstaculo.h"

#include <vector>
#include <list>
#include <set>

namespace Entidades { class Chao; };

namespace Gerenciadores
{
    class Gerenciador_Colisoes
    {
        private:
            std::vector<Entidades::Personagens::Inimigo*> LIs;
            std::list<Obstaculos::Obstaculo*> LOs;
            std::set<Entidades::NovelodeLa*> LPs;

            Entidades::Personagens::Jogador* pJog1;
            Entidades::Personagens::Jogador* pJog2;

            Entidades::Chao* pChao;

            const bool verificarColisao(Entidades::Entidade* pe1, Entidades::Entidade* pe2);
            void tratarColisoesJogsObstacs();
            void tratarColisoesJogsObstacs(Entidades::Personagens::Jogador* pJog);
            void tratarColisoesJogsInimgs(Entidades::Personagens::Jogador* pJog);
            void tratarColisoesJogsInimgs();
            void tratarColisoesJogsProjeteis();
            void tratarColisoesJogsProjeteis(Entidades::Personagens::Jogador* pJog);

            void barrarProjetil(Entidades::NovelodeLa* pN);
            void tratarColisaoChao();

            void apoiarNoChao(Entidades::Entidade* pE);
            void apoiar(Entidades::Entidade* pE);
            void tratarApoios();

        public:
            Gerenciador_Colisoes();
            ~Gerenciador_Colisoes();

            void incluirInimigo(Entidades::Personagens::Inimigo* pi);
            void incluirObstaculo(Obstaculos::Obstaculo* po);
            void incluirProjetil(Entidades::NovelodeLa* pj);
            void incluirJogador(Entidades::Personagens::Jogador* pJog);
            void incluirChao(Entidades::Chao* pC);

            
            int  inimigosVivos() const;

            void executar();
    };
}