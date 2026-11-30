#pragma once
#include "Ente.h"
#include <iostream>
#include <SFML/Graphics.hpp>

namespace Entidades {

    class Entidade : public Ente {
        protected:
            float x;
            float y;
            bool naPlataforma;
            std::ostream* buffer; 
            
            sf::Vector2f vetorVelocidade;
            static const float gravidade;
        
        protected:
            void salvarDataBuffer();
            void atualizarFigura();
            void integrarPosicao();
            void aplicarFisica();
            void gravitar();

            
            public:
            Entidade();
            Entidade(float x_, float y_, std::ostream* buff);
            virtual ~Entidade();
            
            virtual void executar() = 0;
            virtual void salvar() = 0;
            
            public:
            
            void setPosicaoX(float xP);
            void setPosicaoY(float yP);
            float getPosicaoX() const;
            float getPosicaoY() const;
            
            void pousar(float yTopo);
            void baterCabeca(float yBase);
            bool estaCaindo() const;
            virtual sf::FloatRect getLimitesEntidade() const;
    };
}