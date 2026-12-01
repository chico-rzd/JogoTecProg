#include "Plataforma.h"
#include "Jogador.h"
#include "Gerenciador_Grafico.h"
#include "Entidade.h"
#include "Constantes.h"
#include <fstream>
#include <SFML/Graphics.hpp>

const float tempoDesmoronando = 1.5f;
const float tempoSumido = 3.0f;
static const char* const caminhoPlataforma = "assets/ground_cortado.png";


namespace Obstaculos {

Plataforma::Plataforma() : Obstaculo(),fragil(false), desmoronando(false) {
    criaElementos(100.0f, 100.0f, caminhoPlataforma, Texturas::REPETIR_FIGURA);
}
Plataforma::Plataforma(float x_, float y_, float largura_, float altura_, bool fragil_) : Obstaculo(x_, y_), fragil(fragil_), desmoronando(false) {
    criaElementos(largura_, altura_, caminhoPlataforma, Texturas::REPETIR_FIGURA);
}

Plataforma::~Plataforma(){}

void Plataforma::obstaculizar(Entidades::Personagens::Jogador* pJogador) 
{
    if(pJogador == NULL)
        return;

    if(desmoronando && tempo >= tempoDesmoronando) return;

    sf::FloatRect bJog  = pJogador->getLimitesEntidade();
    sf::FloatRect bPlat = getLimitesEntidade();
    sf::FloatRect inter;

    if(!bJog.intersects(bPlat, inter)) return; //se a plataforma tiver invisivel, n precisa do pousar

    if(inter.height < inter.width)
    {
        float centroYJog = bJog.top + bJog.height / 2.0f;
        float centroYPlat = bPlat.top + bPlat.height / 2.0f;
        
        if(centroYJog < centroYPlat)
        {
            pJogador->pousar(bPlat.top);
            
            if(fragil && !desmoronando){ //se for fragil e ainda n tiver ativo, ao pousar o jogador ativa o desmoronando
                desmoronando = true; 
                tempo = 0.0f;
            }
        } 
        else
        {
            pJogador->baterCabeca(bPlat.top + bPlat.height);
        }
    }
    else 
    {
        float centroXJog = bJog.left + bJog.width / 2.0f;
        float centroXPlat = bPlat.left + bPlat.width / 2.0f;

        if(centroXJog < centroXPlat)
            pJogador->setPosicaoX(pJogador->getPosicaoX() + (bPlat.left - (bJog.left + bJog.width)));
        else
            pJogador->setPosicaoX(pJogador->getPosicaoX() + (bPlat.left + bPlat.width - bJog.left));
    }
}

void Plataforma::apoiar(Entidades::Entidade* pE)
{
    if(pE == NULL) return;
    if(pE == this) return;

    if(!pE->estaCaindo()) return;

    if(desmoronando && tempo >= tempoDesmoronando) return;

    sf::FloatRect bEntidade = pE->getLimitesEntidade();
    sf::FloatRect bPlat = getLimitesEntidade();

    float pes = bEntidade.top + bEntidade.height;
    bool dentroX = bEntidade.left + bEntidade.width > bPlat.left
                && bEntidade.left < bPlat.left + bPlat.width;

    if(dentroX && pes >= bPlat.top && pes <= bPlat.top + bPlat.height)
        pE->pousar(bPlat.top);
}

void Plataforma::executar()
{
    sustentar(); //a plataforma cai se tirar isso aq
    gravitar();
    atualizarFigura();

    if(!fragil || !pFigura) return;

    if(!desmoronando) return; //esperando alguem pisar

    tempo += pGG->getDeltaTempo();
    
    if(tempo < tempoDesmoronando){ // 0s a 1,5s fica piscando ate que o tempo passe a constante

        int alfa = (static_cast<int>(tempo * 10) % 2 == 0) ? 255 : 90; //a cada 0,1s a opacidade da plataforma vai alternar entre 255 (nao opaco) e 90 (opaco). isso durande 6 frames seguidos
        pFigura->setFillColor(sf::Color(255, 255, 255, alfa));
    }
    else if (tempo < tempoDesmoronando + tempoSumido){ //fica transparente e o obstaculo n colide mais - 1,5s a 4,5s 
        pFigura->setFillColor(sf::Color(255, 255, 255, 115));
    }
    else //volta ao normal
    {
        desmoronando = false;
        tempo = 0;
        pFigura->setFillColor(sf::Color(255, 255, 255, 255));
    }
}

void Plataforma::salvar()
{
    std::ofstream arquivo(ARQ_PLATAFORMAS, std::ios::app);
    if(!arquivo) return;

    buffer = &arquivo;
    salvarDataBuffer();
    *buffer << fragil << ' ' << desmoronando << '\n';
    buffer = NULL;
}


}