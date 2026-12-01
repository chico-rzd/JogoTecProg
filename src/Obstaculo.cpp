#include "Obstaculo.h"
#include "Gerenciador_Grafico.h"
#include <SFML/Graphics.hpp>

namespace Obstaculos {

    Obstaculo::Obstaculo(float x_, float y_, std::ostream* bff) : Entidade(x_, y_, bff), danoso(false), largura(0), altura(0), tempo(0.0f) {}
    Obstaculo::Obstaculo() : Entidade(), danoso(false), largura(0), altura(0), tempo(0.0f){}

    Obstaculo::~Obstaculo() {
        danoso = false;
    }



    

    void Obstaculo::apoiar(Entidades::Entidade* pE) {}
    void Obstaculo::salvarDataBuffer()
    {
        if(buffer == NULL) return;

        Entidade::salvarDataBuffer();
        *buffer << danoso << ' ' << largura << ' ' << altura << ' ' << tempo << ' ';
    }

    void Obstaculo::criaElementos(float largura_, float altura_, sf::Color cor){
        if(pFigura) {
            return;
        }
        pFigura = new sf::RectangleShape(sf::Vector2f(largura_, altura_));
        pFigura->setFillColor(cor);
        largura = largura_;
        altura = altura_;
        atualizarFigura();

    }
    void Obstaculo::criaElementos(float largura_, float altura_, const char* img, Texturas::Modo modo)
    {
        carregaImagem(img, modo);
        
        if(pFigura)
        {
            pFigura->setSize(sf::Vector2f(largura_, altura_));
            if(modo == Texturas::REPETIR_FIGURA)
                pFigura->setTextureRect(sf::IntRect(0, 0, (int)largura_, (int)altura_));
        }

        largura = largura_;
        altura = altura_;
        atualizarFigura();

    }

    void Obstaculo::sustentar(){
        vetorVelocidade.y += -gravidade * pGG->getDeltaTempo();
    }
}