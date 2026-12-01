#include "Dia.h"
#include "Constantes.h"
#include "Gatao.h"

namespace Fases
{
    Dia::Dia() : Fase(), maxInimMedios(4), maxObsMedios(4), pCachorro(NULL), pPoca(NULL), maxChefoes(3)
    {
        inicializar();
        criarInimigos();
        criarObstaculos();
    }

    Dia::~Dia() {}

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
            float limEsq, limDir, ySuperficie;
            pontoInimigo(i, limEsq, limDir, ySuperficie);

            float velocidadeCachorro = 100.0f + i * 15.0f;
            int direcaoInicial = (i % 2 == 0) ? 1 : -1;

            pCachorro = new Entidades::Personagens::Cachorro(limEsq, ySuperficie - TAM_CACHORRO - FOLGA_QUEDA, limEsq, limDir,
                                                             velocidadeCachorro, direcaoInicial, 2);
            lista_ents->incluir(pCachorro);
            GC->incluirInimigo(pCachorro);
        }
    }

        void Dia::criarObstMedios()
    {
        const int n = sortearQntd(maxObsMedios);

        for(int i = 0; i < n; i++)
        {
            float x, ySuperficie;
            pontoObstaculo(i, x, ySuperficie);

            pPoca = new Obstaculos::Poca(x, ySuperficie - ALT_POCA, 1);
            lista_ents->incluir(pPoca);
            GC->incluirObstaculo(pPoca);
        }
    }
}