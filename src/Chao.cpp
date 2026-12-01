#include "Chao.h"

namespace Entidades {

static const char* caminhoChao = "assets/ground_cortado.png";

Chao::Chao(float x, float y, float largura, float altura) : Ente(), limites(x, y, largura, altura)
{
    carregaImagem(caminhoChao, Texturas::REPETIR_FIGURA);
    
    if(pFigura){
        pFigura->setSize(sf::Vector2f(largura, altura));
        pFigura->setPosition(sf::Vector2f(x, y));
        pFigura->setTextureRect(sf::IntRect(0, 0, (int)largura, (int)altura));
    }
    
}

Chao::~Chao(){}

void Chao::executar()
{
    desenhar();
}

sf::FloatRect Chao::getLimites() const
{
    return limites;
}

}