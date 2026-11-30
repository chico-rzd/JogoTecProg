#pragma once 
#include "Entidade.h" 
#include <SFML/Graphics.hpp>

namespace Entidades {
    namespace Personagens {
        class Jogador;
    }
}

namespace Obstaculos {

    class Obstaculo : public Entidades::Entidade 
    {
        protected:
            bool danoso;
            float altura;
            float largura;
            float tempo;
            void sustentar();
            void criaElementos(float largura_, float altura_, sf::Color cor);
            void criaElementos(float largura_, float altura_, const char* img, Texturas::Modo modo = Texturas::ESTICAR_FIGURA);
        
        public:
            Obstaculo(float x_, float y_, std::ostream* bff = NULL);
            Obstaculo();    
            ~Obstaculo();
        
            public:
            void salvarDataBuffer();
            virtual void executar() = 0;
            virtual void obstaculizar(Entidades::Personagens::Jogador* pJogador) = 0;
            virtual void apoiar(Entidades::Entidade* pE);
            virtual void salvar() = 0;
    };
}