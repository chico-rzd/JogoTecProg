#pragma once
#include "Personagem.h"
#include "Entidade.h"

namespace Entidades 
{
   
        namespace Personagens
        {
            class Jogador;

                class Inimigo : public Entidades::Personagens::Personagem 
                {

                    protected: 
                        int nivel_maldade;
                        int direcao;
                        float lim_esquerda;
                        float lim_direita;
                        float velocidade;

                        void patrulhar(float fator = 1.0f);
                        bool jogadorPerto(const Jogador* p, float distancia) const;

                    public: 
                        Inimigo();
                        Inimigo(float posX, float posY, float esq, float dir, float vel, int dirc, int nl_mal);
                        ~Inimigo();

                    public:     
                        void salvarDataBuffer();
                        virtual void mover() = 0;
                        virtual void executar() = 0;
                        virtual void danificar(Entidades::Personagens::Jogador* p) = 0;
                        virtual void morrer();
                        void sofrerDano(int dano);
                        int getMaldade() const { return nivel_maldade; }
                        virtual void salvar() = 0;

                        bool estaVivo() const { return num_vidas > 0; };
                };
        }
}