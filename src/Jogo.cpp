#include "Jogo.h"
#include "Jogador.h"
#include "Fase.h"
#include "Dia.h"
#include "Noite.h"
#include "Constantes.h"
#include "Gerenciador_Grafico.h"
#include <stdexcept>

Jogo::Jogo() : pJogador1(NULL), pJogador2(NULL), pFase(NULL), pMenu(NULL),
               tempoGameOver(0.0f), gameOver(false), faseAtual(1)
{
    Entidades::Ente::setGG(&GG);
    pMenu = new Entidades::Menu(this);

    if(!fonteGameOver.loadFromFile("assets/ALGER.TTF")){
        throw std::runtime_error("Erro ao carregar a fonte: assets/ALGER.TTF");
    }

    textoGameOver.setFont(fonteGameOver);
    textoGameOver.setString("GAME OVER");
    textoGameOver.setFillColor(sf::Color::Red);
    textoGameOver.setCharacterSize(100);
    textoGameOver.setPosition(400.0f, 300.0f);
}

Jogo::~Jogo()
{
    encerrarFase();

    delete pMenu;
    pMenu = NULL;
}

void Jogo::iniciarFase(int numJogadores, int fase)
{
    encerrarFase(); // garante que nao sobrou nada da partida anterior

    gameOver = false;
    tempoGameOver = 0.0f;

    Movimento::Controles controles_WASD = {Movimento::Tecla_W, Movimento::Tecla_S, Movimento::Tecla_A, Movimento::Tecla_D};
    pJogador1 = new Entidades::Personagens::Jogador(30.0f, 0.0f, controles_WASD, Estilos::PRETO);

    if(numJogadores == 2)
    {
        Movimento::Controles controles_setas = {Movimento::Seta_cima, Movimento::Seta_baixo, Movimento::Seta_esquerda, Movimento::Seta_direita};
        pJogador2 = new Entidades::Personagens::Jogador(100.0f, 0.0f, controles_setas, Estilos::VERMELHO);
    }

    trocarFase(fase); // cria a fase, posiciona e inclui os jogadores
}

void Jogo::trocarFase(int fase)
{
    apagarFase(); // apaga a fase, mas mantem os jogadores
    faseAtual = fase;

    if(fase == 1)
        pFase = new Fases::Dia();
    else
        pFase = new Fases::Noite();

    const float y = Y_ALTO - TAM_JOGADOR - FOLGA_QUEDA;

    if(pJogador1)
    {
        pJogador1->setPosicaoX(30.0f);
        pJogador1->setPosicaoY(y);
        pFase->incluirJogador(pJogador1);
    }

    if(pJogador2)
    {
        pJogador2->setPosicaoX(100.0f);
        pJogador2->setPosicaoY(y);
        pFase->incluirJogador(pJogador2);
    }
}

bool Jogo::todosMortos() const
{
    bool vivo1 = (pJogador1 != NULL && !pJogador1->estaMorto());
    bool vivo2 = (pJogador2 != NULL && !pJogador2->estaMorto());
    return !vivo1 && !vivo2;
}

void Jogo::apagarFase()
{
    if(pFase == NULL) return;

    if(pJogador1) pFase->removerJogador(pJogador1);
    if(pJogador2) pFase->removerJogador(pJogador2);

    delete pFase;
    pFase = NULL;
}

void Jogo::encerrarFase()
{
    apagarFase();

    delete pJogador1;
    pJogador1 = NULL;

    delete pJogador2;
    pJogador2 = NULL;
}

void Jogo::sair() { GG.fecharJanela(); }

void Jogo::executar()
{
    while(GG.JanelaAberta())
    {
        GG.atualizaDeltaTempo();
        GG.trataEventos();
        GG.limparJanela();

        if(pFase)
        {
            pFase->executar();

            if(!gameOver && todosMortos())
            {
                textoGameOver.setString("GAME OVER");
                gameOver = true;
                tempoGameOver = 3.0f;
            }

            if(gameOver)
            {
                GG.desenharTexto(textoGameOver);
                tempoGameOver -= GG.getDeltaTempo();

                if(tempoGameOver <= 0.0f)
                {
                    gameOver = false;
                    encerrarFase(); // volta ao menu
                }
            }
            else if(pFase->faseConcluida())
            {
                if(faseAtual == 1)
                    trocarFase(2); // Dia -> Noite
                else
                {
                    textoGameOver.setString("VITORIA!");
                    gameOver = true;
                    tempoGameOver = 3.0f;
                }
            }
        }
        else if(pMenu)
        {
            pMenu->executar();
        }

        GG.mostrarConteudoJanela();
    }
}