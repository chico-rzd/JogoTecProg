#pragma once

#include "Gerenciador_Colisoes.h"
#include "Gerenciador_Grafico.h"
#include "ListaEntidades.h"
#include "Ente.h"
#include "Rato.h"
#include "Plataforma.h"

namespace Entidades {
    namespace Personagens{
        class Jogador;
    }
    class Chao;
}
namespace Fases
{
    class Fase: public Entidades::Ente
    {
        protected:

            Listas::ListaEntidades* lista_ents;
            Gerenciadores::Gerenciador_Colisoes* GC;
            Entidades::Personagens::Rato* pRato;
            Entidades::Chao* pChao;

        protected:

            void inicializar();
            void criarInimFaceis();
            void criarPlataformas();
            void criarCenario();
            void criarChao();
            void incluirPlataforma(float x, float y, float largura, float altura, bool fragilidade = false);

            virtual void criarInimigos() = 0;
            virtual void criarObstaculos() = 0;

        public:

            Fase();
            ~Fase();


            void incluirJogador(Entidades::Personagens::Jogador* pJogador);
            virtual void executar();   

    };

}
