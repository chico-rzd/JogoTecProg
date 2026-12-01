#pragma once

#include "Gerenciador_Colisoes.h"
#include "Gerenciador_Grafico.h"
#include "ListaEntidades.h"
#include "Ente.h"
#include "Rato.h"
#include "Plataforma.h"
#include <vector>

namespace Entidades {
    namespace Personagens{
        class Jogador;
        class Gatao;
    }
    class Chao;
}
namespace Fases
{
    class Fase: public Entidades::Ente
    {
        protected:
            static const int MIN_INSTANCIAS = 3;

            Listas::ListaEntidades* lista_ents;
            Gerenciadores::Gerenciador_Colisoes* GC;
            Entidades::Personagens::Rato* pRato;
            Entidades::Chao* pChao;
            const int maxInimFaceis;
            const int minPlataformas;
            const int maxPlataformas;

        protected:

            void inicializar();
            void criarInimFaceis();
            void criarRatosNaPlataforma(float xIni, float largura, float yTopo, int qtd);
            void criarPlataformas();
            void criarCenario();
            void criarChao();
            void incluirPlataforma(float x, float y, float largura, float altura, bool fragilidade = false);

            void pontoInimigo(int i, float& limEsq, float& limDir, float& ySuperficie) const;
            void pontoObstaculo(int i, float& x, float& ySuperficie) const;

            int sortearQntd(int max) const;
            int sortearQntd(int minimo, int max) const;

            virtual void criarInimigos() = 0;
            virtual void criarObstaculos() = 0;

        public:

            Fase();
            ~Fase();


            void incluirJogador(Entidades::Personagens::Jogador* pJogador);
            virtual void executar();   

    };

}