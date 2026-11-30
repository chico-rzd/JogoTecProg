#include "Jogo.h"
#include "Jogador.h"
#include "Fase.h"
#include "Dia.h"
#include "Noite.h"
#include "Constantes.h"
#include "Gerenciador_Grafico.h"

Jogo::Jogo() : pJogador1(NULL), pJogador2(NULL), pFase(NULL), pMenu(NULL), tempoGameOver(0.0f), gameOver(false)
{
    Entidades::Ente::setGG(&GG);
    pMenu = new Entidades::Menu(this);

    if(!fonteGameOver.loadFromFile("assets/ALGER.TTF")){
        throw std::runtime_error("Erro ao carregar a fonte: assets/ALGER.TTF"); 
    }   
    textoGameOver.setFont(fonteGameOver);
    textoGameOver.setString("GAME OVER");
    textoGameOver.setCharacterSize(60);
    textoGameOver.setFillColor(sf::Color::Red);
    textoGameOver.setCharacterSize(100);
    textoGameOver.setPosition(400.0f,300.0f);

}

Jogo::~Jogo()
{
    if(pMenu)
    {
        delete pMenu;
        pMenu = NULL;
    }
    if(pFase)
    {
        delete pFase;
        pFase = NULL;
    }
    if(pJogador1)
    {
        delete pJogador1;
        pJogador1 = NULL;
    }
    if(pJogador2)
    {
        delete pJogador2;
        pJogador2 = NULL;
    }
}

void Jogo::iniciarFase(int numJogadores, int fase)
{   
    gameOver = false;
    tempoGameOver = 0.0f;

    if(fase == 1) {
        pFase = new Fases::Dia();
    } else if(fase == 2) {
        pFase = new Fases::Noite();
    }

    float y = 260.0f - TAM_JOGADOR - FOLGA_QUEDA;
    Movimento::Controles controles_WASD = {Movimento::Tecla_W, Movimento::Tecla_S, Movimento::Tecla_A, Movimento::Tecla_D};
    pJogador1 = new Entidades::Personagens::Jogador(30.0f, y, controles_WASD, Estilos::PRETO);
    pFase->incluirJogador(pJogador1);

    if(numJogadores == 2)
    {
        Movimento::Controles controles_setas = {Movimento::Seta_cima, Movimento::Seta_baixo, Movimento::Seta_esquerda, Movimento::Seta_direita};
        pJogador2 = new Entidades::Personagens::Jogador(100.0f, y, controles_setas, Estilos::VERMELHO);
        pFase->incluirJogador(pJogador2);
    }
}

bool Jogo::todosMortos() const
{
    
    bool vivo1 = (pJogador1 != NULL && !pJogador1->estaMorto());
    bool vivo2 = (pJogador2 != NULL && !pJogador2->estaMorto());
    return !vivo1 && !vivo2;

}

void Jogo::encerrarFase()
{
    delete pFase;     pFase = NULL;
    delete pJogador1; pJogador1 = NULL;
    delete pJogador2; pJogador2 = NULL;   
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
                encerrarFase();      
            }
        }
    }
    else if(pMenu)

        pMenu->executar();

        GG.mostrarConteudoJanela();

    }
}