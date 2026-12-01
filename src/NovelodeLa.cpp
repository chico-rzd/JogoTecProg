#include "NovelodeLa.h"
#include "Gerenciador_Grafico.h"
#include "Jogador.h"
#include "Gatao.h"
#include "Constantes.h"
#include <cmath>
#include <fstream>

namespace Entidades
{
    NovelodeLa::NovelodeLa() : Entidade(), ativo(false), pGatao(NULL), tempoVida(0.0f), dano(1)
    {
        carregaImagem("assets/novelodela.png");

        if(pFigura)
        {
            pFigura->setSize(sf::Vector2f(20.0f,20.0f));
        
        }

        x = -1000.0f;
        y = -1000.0f;

        atualizarFigura();
        
    }

    NovelodeLa::~NovelodeLa()
    {

    }

    void NovelodeLa::lancar(const sf::Vector2f& origem, const sf::Vector2f& alvo, float rapidez)
    {
        const sf::Vector2f d(alvo.x - origem.x, alvo.y - origem.y);
        const float norma = std::sqrt(d.x * d.x + d.y * d.y);

        if(norma < 0.001f || rapidez <= 0.0f) return;

        const sf::Vector2f unitario(d.x / norma, d.y / norma);
        const float tempoVoo = norma / rapidez;

        x = origem.x;
        y = origem.y;

        vetorVelocidade.x = unitario.x * rapidez;
        vetorVelocidade.y = unitario.y * rapidez - gravidade * tempoVoo / 2.0f;

        tempoVida = 3.0f;
        ativo = true;
        atualizarFigura();
    }

    void NovelodeLa::desativar()
    {
        ativo = false;
        x = -1000.0f;
        y = -1000.0f;
        vetorVelocidade = sf::Vector2f(0.0f, 0.0f);
        atualizarFigura();
    }

    void NovelodeLa::setGatao(Personagens::Gatao* pG)
    {
        pGatao = pG;
    }

    void NovelodeLa::colidirJog(Entidades::Personagens::Jogador* pJog)
    {
        if(!ativo || pJog == NULL) return;

        pJog->sofrerDano(static_cast<short int>(dano));

        if(pGatao != NULL)
            pGatao->acertou();

        desativar();
    }

    void NovelodeLa::executar()
    {
        if(!ativo) return;

        gravitar();
        atualizarFigura();

        tempoVida -= pGG->getDeltaTempo();

        if(tempoVida <= 0.0f || x < -50.0f || x > LARGURA_JANELA + 50.0f)
            desativar();
    }

    
    void NovelodeLa::salvar()
    {
        if(pGatao == NULL || !pGatao->estaVivo()) return;

        std::ofstream arquivo(ARQ_NOVELOS, std::ios::app);
        if(!arquivo) return;

        buffer = &arquivo;
        salvarDataBuffer();
        *buffer << ativo << ' ' << tempoVida << ' ' << dano << '\n';
        buffer = NULL;
    }


} 
