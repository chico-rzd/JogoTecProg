#include "Cachorro.h"
#include "Gerenciador_Grafico.h"
#include "Constantes.h"
#include <fstream>

const float INTERVALO_PULO = 2.0f;
const float DISTANCIA_PULO = 350.0f;
const float FORCA_PULO = 450.0f;


namespace Entidades {

    Personagens::Cachorro::Cachorro(float posX, float posY, float limE, float limD, float vel, int dirc,int n_mal)
        : Inimigo(posX, posY, limE, limD, vel, dirc, n_mal), pJogador(NULL), tamanho(static_cast<int>(TAM_CACHORRO)), tempo(0.0f)
    {
        num_vidas = 2;
        carregaImagem("assets/cachorro.png");

        if(pFigura)
            pFigura->setSize(sf::Vector2f((float)tamanho, (float)tamanho));

        atualizarFigura();

    }

    Personagens::Cachorro::~Cachorro()
    {

    }

    void Personagens::Cachorro::danificar(Personagens::Jogador* p)
    {
        if(p == NULL) return;

        const int dano = naPlataforma ? nivel_maldade : nivel_maldade + 1;
        p->sofrerDano(static_cast<short int>(dano));
    }

    void Personagens::Cachorro::pular()
    {
        if(!naPlataforma) return;

        vetorVelocidade.y = -FORCA_PULO;
        tempo = 0.0f;
    }

    void Personagens::Cachorro::mover()
    {
        patrulhar(jogadorPerto(pJogador, DISTANCIA_PULO) ? 1.8f : 1.0f);
        gravitar();
        atualizarFigura();
    }

    void Personagens::Cachorro::executar()
    {
        if(!estaVivo()) return;

        tempo += pGG->getDeltaTempo();

        if(tempo >= INTERVALO_PULO && jogadorPerto(pJogador, DISTANCIA_PULO))
            pular();

        mover();
    }

    void Personagens::Cachorro::salvar()
    {
        if(!estaVivo()) return;

        std::ofstream arquivo(ARQ_CACHORROS, std::ios::app);
        if(!arquivo) return;

        buffer = &arquivo;
        salvarDataBuffer();
        *buffer << tempo << '\n';
        buffer = NULL;
    }

    sf::FloatRect Personagens::Cachorro::getLimitesEntidade() const
    {
        const float margemX = 0.15f;
        const float margemY = 0.20f;
        const float proporcaoLargura = 0.80;
        const float proporcaoAltura = 0.75f;

        sf::FloatRect figura = Entidade::getLimitesEntidade();

        return sf::FloatRect(figura.left + margemX * figura.width,
                            figura.top + margemY * figura.height,
                            proporcaoLargura * figura.width,
                            proporcaoAltura * figura.height);
                         
    }

}