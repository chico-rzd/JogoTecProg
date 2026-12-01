#include "Dia.h"
#include "Constantes.h"

namespace Fases
{
    Dia::Dia() : Fase(), maxInimMedios(4), maxObsMedios(4), pCachorro(NULL), pPoca(NULL)
    {
        inicializar();
        criarInimigos();
        criarObstaculos();
    }

    Dia::~Dia() {}

    void Dia::incluirJogador(Entidades::Personagens::Jogador* pJogador)
    {
        Fase::incluirJogador(pJogador);

        for(size_t i = 0; i < cachorros.size(); i++)
            if(numJogadores == 1 || i % 2 == 1)
                cachorros[i]->setJogador(pJogador);
    }

    void Dia::criarInimigos()
    {
        criarInimMedios();
    }

    void Dia::criarObstaculos()
    {
        criarObstMedios();
    }

    void Dia::criarInimMedios()
    {
        const int n = sortearQntd(maxInimMedios);
        for(int i = 0; i < n; i++)
        {
            sf::FloatRect faixa = proximaFaixa();

            float velocidadeCachorro = 100.0f + i * 15.0f;
            int direcaoInicial = (i % 2 == 0) ? 1 : -1;

            pCachorro = new Entidades::Personagens::Cachorro(faixa.left,
                 faixa.top - TAM_CACHORRO - FOLGA_QUEDA, 
                 faixa.left, 
                 faixa.left + faixa.width - TAM_CACHORRO,
                 velocidadeCachorro,
                 direcaoInicial,
                 2);

            lista_ents->incluir(pCachorro);
            GC->incluirInimigo(pCachorro);
            cachorros.push_back(pCachorro);
        }
    }

    void Dia::criarObstMedios()
    {
        const int n = sortearQntd(maxObsMedios);

        for(int i = 0; i < n; i++)
        {
            sf::FloatRect faixa = proximaFaixa();
            
            float x = faixa.left + (faixa.width - LARG_POCA) / 2; //centraliza
            pPoca = new Obstaculos::Poca(x, faixa.top - ALT_POCA, 1);
            lista_ents->incluir(pPoca);
            GC->incluirObstaculo(pPoca);
        }
    }
}