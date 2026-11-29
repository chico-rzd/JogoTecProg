#pragma once 
#include "Ente.h"
#include <SFML/Graphics.hpp>

namespace Entidades {
    class Chao : public Entidades::Ente 
    {
        private:
            sf::RectangleShape chao;
    
        public:
            Chao(float x, float y, float largura, float altura);
            ~Chao();
            sf::FloatRect getLimites() const;
            void executar();
    };
}