#include "Inimigo.h"
#include "Jogador.h"
#include <cmath>
#include "Gerenciador_Grafico.h"
#include <SFML/Graphics.hpp>

namespace Entidades
{
    Personagens::Inimigo::Inimigo()
    {

    }

    Personagens::Inimigo::Inimigo(float posX, float posY, float esq, float dir, float vel, int dirc, int nl_mal)
    : Personagem(posX, posY), lim_esquerda(esq), lim_direita(dir), velocidade (vel), direcao(dirc), nivel_maldade(nl_mal)
    {

    }
    
    Personagens::Inimigo::~Inimigo() {}

    void Personagens::Inimigo::morrer()
    {
        num_vidas = 0;
        vetorVelocidade.y = 0.0f;
        x = -1000.0f;
        atualizarFigura();
    }

    bool Personagens::Inimigo::jogadorPerto(const Jogador* p, float distancia) const
    {
        if(p == NULL || p->estaMorto()) return false;

        return std::fabs(p->getPosicaoX() - x) <= distancia
            && std::fabs(p->getPosicaoY() - y) <= distancia;
    }

    void Personagens::Inimigo::sofrerDano(int dano)
    {
        num_vidas -= dano;

        if(num_vidas <= 0)
            morrer();
    }

    void Personagens::Inimigo::patrulhar(float fator)
    {
        x += velocidade * fator * direcao * pGG->getDeltaTempo();

        if(x >= lim_direita)
        {
            x = lim_direita;
            direcao = -1;
        }
        else if(x <= lim_esquerda)
        {
            x = lim_esquerda;
            direcao = 1;
        }
    }

    void Personagens::Inimigo::salvarDataBuffer()
    {
        if(buffer == NULL) return;

        Personagem::salvarDataBuffer();
        *buffer << nivel_maldade << ' ' << direcao << ' '
                << lim_esquerda << ' ' << lim_direita << ' ' << velocidade << ' ';
    }
}