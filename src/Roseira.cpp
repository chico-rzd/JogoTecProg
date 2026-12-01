#include "Roseira.h"
#include "Constantes.h"
#include <fstream>
#include "Gerenciador_Grafico.h"

const float intervaloRoseira = 2.0f;
const float alturaMaxima = 95.0f; 
const float crescimentoPx = 10.0f;
const float alturaInicial = LARG_ROSEIRA;
const float larguraInicial = LARG_ROSEIRA;

namespace Obstaculos {
    
    Roseira::Roseira(float x_, float y_, short int dano) : Obstaculo(x_, y_), danosidade(dano) {
        danoso = true;
        criaElementos(larguraInicial, alturaInicial, "assets/roseira.png");
    } 
    Roseira::Roseira(float dano) : Obstaculo(), danosidade(dano) {
        danoso = true;
        criaElementos(larguraInicial, alturaInicial, "assets/roseira.png");
    } 
    Roseira::~Roseira() {}

    short int Roseira::getDano() const{
        return danosidade;
    }
    void Roseira::setDano(short int dano) {
        danosidade = dano;
    }

    void Roseira::executar()
    {
        gravitar();
        atualizarFigura();

        tempo += pGG->getDeltaTempo(); 

        if(tempo < intervaloRoseira) return; 

        tempo = 0; 

        if(altura < alturaMaxima) { //crescimento
            altura += crescimentoPx; //     se eu deixar so a altura subindo, a roseira sobe muito e desalinha
            y -= crescimentoPx; // sobe p base continuar no mesmo lugar
        }
        else
        {
            y += altura - alturaInicial;
            altura = alturaInicial;
        }
        danosidade = 1 + (altura - alturaInicial) / crescimentoPx; //aq aumenta o dano de acordo com o qnt a roseira cresceu
        pFigura->setSize(sf::Vector2f(largura, altura));
        atualizarFigura();

    }
    void Roseira::obstaculizar(Entidades::Personagens::Jogador* pJogador) 
    {
        if(pJogador == NULL) return;
        if(danoso) pJogador->sofrerDano(danosidade);
    }   
void Roseira::salvarDataBuffer()
{
    if(buffer == NULL) return;

    Obstaculo::salvarDataBuffer();
    *buffer << danosidade << ' ';
}

void Roseira::salvar()
{
    std::ofstream arquivo(ARQ_ROSEIRAS, std::ios::app);
    if(!arquivo) return;

    buffer = &arquivo;
    salvarDataBuffer();
    *buffer << '\n';
    buffer = NULL;
}
}