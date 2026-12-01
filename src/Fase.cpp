#include "Fase.h"
#include "Chao.h"
#include "Plataforma.h"
#include "Constantes.h"
#include "Gerenciador_Colisoes.h"
#include <cstdlib>
#include <algorithm>

namespace Fases
{
    Fase::Fase()
        : Ente(), lista_ents(NULL), GC(NULL), pRato(NULL), pChao(NULL),
          maxInimFaceis(4), minPlataformas(4), maxPlataformas(6), faixasEntidades()
    {
        lista_ents = new Listas::ListaEntidades();
        GC = new Gerenciadores::Gerenciador_Colisoes();
    }

    Fase::~Fase()
    {
        if(lista_ents){
            lista_ents->apagarEntidades();
            delete lista_ents;
            lista_ents = NULL;
        }

        if(GC){
            delete GC;
            GC = NULL;
        }
        if(pChao != NULL){
            delete pChao;
            pChao = NULL;
        }
    }

    void Fase::inicializar()
    {
        criarCenario();
        criarChao();
        criarPlataformas();
        criarInimFaceis();
    }

    void Fase::executar()
    {
        lista_ents->executar();
        pChao->executar();
        GC->executar();
        desenhar();
        pChao->desenhar();
        lista_ents->desenharEntidades();
    }

    void Fase::criarInimFaceis()
    {
        const int n = sortearQntd(maxInimFaceis);
        for(int i = 0; i < n; i++){

            sf::FloatRect faixa = proximaFaixa();

            float velocidadeRato= 100.0f+ i * 15.0f;
            int direcaoInicial = (i % 2 == 0) ? 1 : -1;

            pRato = new Entidades::Personagens::Rato( faixa.left,                                
            faixa.top - TAM_RATO - FOLGA_QUEDA,        
            faixa.left,                                
            faixa.left + faixa.width - TAM_RATO,       // limD anda até o fim
            velocidadeRato,                            // vel
            direcaoInicial,                            // dirc
            1);                                        

            lista_ents->incluir(pRato);
            GC->incluirInimigo(pRato);
        }
    }

    void Fase::criarPlataformas()
    {
        const int n = sortearQntd(minPlataformas, maxPlataformas);

        incluirFaixasEntidades(200.0f, Y_CHAO, 1050.0f, 8);

        // 4 fixas
        incluirPlataforma(0.0f, Y_ALTO, 757.0f, ESPESSURA_PLATAFORMA);
        incluirFaixasEntidades(240.0f, Y_ALTO, 517.0f, 3);

        incluirPlataforma(44.0f, Y_DEGRAU, 119.0f, ESPESSURA_PLATAFORMA, true);   // degrau da esquerda

        incluirPlataforma(389.0f, Y_MEIO, 299.0f, ESPESSURA_PLATAFORMA);    // meio
        incluirFaixasEntidades(389.0f, Y_MEIO, 299.0f, 2);

        incluirPlataforma(825.0f, Y_MEIO, 455.0f, ESPESSURA_PLATAFORMA);    // direita
        incluirFaixasEntidades(825.0f, Y_MEIO, 455.0f, 3);

        if(n >= 5)
        {
            incluirPlataforma(980.0f, Y_ALTO, 231.0f, ESPESSURA_PLATAFORMA); // topo direito
            incluirFaixasEntidades(980.0f, Y_ALTO, 231.0f, 1);
        }
        if(n >= 6)
            incluirPlataforma(705.0f, 515.0f, 100.0f, ESPESSURA_PLATAFORMA, true); // degrau fragil

        std::random_shuffle(faixasEntidades.begin(), faixasEntidades.end()); //embaralha 
    }

    void Fase::incluirPlataforma(float x, float y, float largura, float altura, bool fragilidade)
    {
        Obstaculos::Plataforma* pPlat = new Obstaculos::Plataforma(x, y, largura, altura, fragilidade);

        lista_ents->incluir(pPlat);
        GC->incluirObstaculo(pPlat);
    }

    void Fase::criarCenario()
    {
        carregaImagem("assets/cenario.png");

        pFigura->setSize(sf::Vector2f(1280.0f, 700.0f));
        pFigura->setPosition(0.f, 0.f);
    }

    void Fase::incluirJogador(Entidades::Personagens::Jogador* pJogador)
    {
        lista_ents->incluir(pJogador);
        GC->incluirJogador(pJogador);
    }

    void Fase::criarChao()
    {
        pChao = new Entidades::Chao(0.0f, Y_CHAO, 1288.0f, 48.0f);
        GC->incluirChao(pChao);
    }

    int Fase::sortearQntd(int max) const
    {
        return sortearQntd(MIN_INSTANCIAS, max);
    }

    int Fase::sortearQntd(int minimo, int max) const
    {
        return minimo + std::rand() % (max - minimo + 1);
    }
    void Fase::incluirFaixasEntidades(float x, float ySup, float largura, int qtd){ //marca os espaços de onde cada entidade vai fcar
        if(qtd <= 0) return;

        const float parte = largura / qtd; 

        for(int i = 0; i < qtd; i++){

            float xI = x + i * parte; //inicio da faixa, evita q as ent nasçam sobre outra
            faixasEntidades.push_back(sf::FloatRect(xI, ySup, parte, 0.0f));
        }
    }
    sf::FloatRect Fase::proximaFaixa(){
        if(faixasEntidades.empty()) return sf::FloatRect(200.0f, Y_CHAO, 150.0f, 0.0f);

        sf::FloatRect faixaAuxiliar = faixasEntidades.back();
        faixasEntidades.pop_back();
        return faixaAuxiliar;
    }
    bool Fase::faseConcluida() const { return GC->inimigosVivos() == 0; }

    void Fase::removerJogador(Entidades::Personagens::Jogador* pJog){
        if(pJog != NULL)
            lista_ents->remover(pJog);
    }
}
