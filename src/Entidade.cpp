#include "Entidade.h"
#include "SFML/Graphics.hpp"
#include "Gerenciador_Grafico.h"

namespace Entidades {

const float Entidade::gravidade = 1500.0f;

Entidade::Entidade() : x(0), y(0), naPlataforma(false), buffer(NULL), vetorVelocidade(0.0f, 0.0f) {}

Entidade::Entidade(float x_, float y_, std::ostream* buff) : Ente(), x(x_), y(y_), buffer(buff), naPlataforma(false), vetorVelocidade(0.0f, 0.0f)
{}

Entidade::~Entidade(){}

void Entidade::salvarDataBuffer()
{
    if(buffer == NULL) return;

    *buffer << id << ' ' << x << ' ' << y << ' '
            << vetorVelocidade.x << ' ' << vetorVelocidade.y << ' ';
}

void Entidade::setPosicaoX(float xP) {
    x = xP;
    atualizarFigura();
}
void Entidade::setPosicaoY(float yP) {
    y = yP;
    atualizarFigura(); //faz a figura acompanhar a posicao
}

float Entidade::getPosicaoX() const {
    return x;
}
float Entidade::getPosicaoY() const {
    return y;
}

void Entidade::atualizarFigura() {
    if(pFigura){
        pFigura->setPosition(x, y);
    }
}
void Entidade::integrarPosicao(){
    x += vetorVelocidade.x * pGG->getDeltaTempo();
    y += vetorVelocidade.y * pGG->getDeltaTempo();
}

void Entidade::aplicarFisica(){ /* equação horária da velocidade v(t) = v0 + a * t */
    vetorVelocidade.y += gravidade * pGG->getDeltaTempo();
    naPlataforma = false;
}

void Entidade::gravitar(){
    aplicarFisica();
    integrarPosicao();
}

bool Entidade::estaCaindo() const {
    return vetorVelocidade.y > 0.0f;
}

sf::FloatRect Entidade::getLimitesEntidade() const {
    if(pFigura)
        return pFigura->getGlobalBounds();
    return sf::FloatRect(x, y, 0.0f, 0.0f);
}
void Entidade::pousar(float yTopo){

    sf::FloatRect limites = getLimitesEntidade();
    y += yTopo - (limites.top + limites.height);
    vetorVelocidade.y = 0.0f;
    naPlataforma = true;
    atualizarFigura();
}

void Entidade::baterCabeca(float yBase){
    
    y += yBase - getLimitesEntidade().top;

    if(vetorVelocidade.y < 0.0f)
        vetorVelocidade.y = 0.0f;
    atualizarFigura();
}

}