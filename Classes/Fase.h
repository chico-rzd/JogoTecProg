#pragma once

#include "Gerenciador_Colisoes.h"
#include "ListaEntidades.h"
#include "Ente.h"
#include "Rato.h"
#include <vector>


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
            static const int MIN_INSTANCIAS = 3;

            Listas::ListaEntidades* lista_ents;
            Gerenciadores::Gerenciador_Colisoes* GC;
            Entidades::Personagens::Rato* pRato;
            Entidades::Chao* pChao;
            const int maxInimFaceis;
            const int minPlataformas;
            const int maxPlataformas;

            std::vector<sf::FloatRect> faixasEntidades;
            std::vector<Entidades::Personagens::Rato*> ratos;
            int numJogadores;

        protected:

            void inicializar();
            void criarInimFaceis();
            void criarPlataformas();
            void criarCenario();
            void criarChao();
            void incluirPlataforma(float x, float y, float largura, float altura, bool fragilidade = false);
            void incluirFaixasEntidades(float x, float ySup, float largura, int qtd);
            sf::FloatRect proximaFaixa(); 

            int sortearQntd(int max) const;
            int sortearQntd(int minimo, int max) const;
            
            virtual void criarInimigos() = 0;
            virtual void criarObstaculos() = 0;
            
            public:
            
            Fase();
            ~Fase();
            
            
            void removerJogador(Entidades::Personagens::Jogador* pJog);
            virtual void incluirJogador(Entidades::Personagens::Jogador* pJogador);
            virtual void executar();   
            bool faseConcluida() const;
            void desenharTudo();
            void salvar();

    };

}