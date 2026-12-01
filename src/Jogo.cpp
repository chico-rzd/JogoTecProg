#include "Jogo.h"
#include "Jogador.h"
#include "Fase.h"
#include "Dia.h"
#include "Noite.h"
#include "Constantes.h"
#include "Gerenciador_Grafico.h"
#include <stdexcept>
#include <iostream>
#include <fstream>
#include <sstream>

Jogo::Jogo() : pJog1(NULL), pJog2(NULL), pFase(NULL), pMenu(NULL),
               tempoGameOver(0.0f), gameOver(false), faseAtual(1),
               pausado(false), pAntes(false), gAntes(false)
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

    textoInfo.setFont(fonteGameOver);
    textoInfo.setCharacterSize(26);
    textoInfo.setFillColor(sf::Color::White);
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
    pausado = false;

    Movimento::Controles controles_WASD = {Movimento::Tecla_W, Movimento::Tecla_S, Movimento::Tecla_A, Movimento::Tecla_D};
    pJog1 = new Entidades::Personagens::Jogador(30.0f, 0.0f, controles_WASD, Estilos::PRETO);

    if(numJogadores == 2)
    {
        Movimento::Controles controles_setas = {Movimento::Seta_cima, Movimento::Seta_baixo, Movimento::Seta_esquerda, Movimento::Seta_direita};
        pJog2 = new Entidades::Personagens::Jogador(100.0f, 0.0f, controles_setas, Estilos::VERMELHO);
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

    if(pJog1)
    {
        pJog1->setPosicaoX(30.0f);
        pJog1->setPosicaoY(y);
        pFase->incluirJogador(pJog1);
    }

    if(pJog2)
    {
        pJog2->setPosicaoX(100.0f);
        pJog2->setPosicaoY(y);
        pFase->incluirJogador(pJog2);
    }
}

bool Jogo::todosMortos() const
{
    bool vivo1 = (pJog1 != NULL && !pJog1->estaMorto());
    bool vivo2 = (pJog2 != NULL && !pJog2->estaMorto());
    return !vivo1 && !vivo2;
}

void Jogo::apagarFase()
{
    if(pFase == NULL) return;

    if(pJog1) pFase->removerJogador(pJog1);
    if(pJog2) pFase->removerJogador(pJog2);

    delete pFase;
    pFase = NULL;
}

void Jogo::encerrarFase()
{
    apagarFase();

    delete pJog1;
    pJog1 = NULL;

    delete pJog2;
    pJog2 = NULL;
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
            tratarTeclas();

            if(pausado)
            {
                pFase->desenharTudo();
                desenharInfo();
            }
            else
                atualizarPartida();
        }
        else if(pMenu)
        {
            pMenu->executar();
        }

        GG.mostrarConteudoJanela();
    }
}

void Jogo::atualizarPartida()
{
    pFase->executar();
    desenharInfo();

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

void Jogo::tratarTeclas()
{
    const bool p = GG.teclaPressionada(Movimento::Tecla_P);
    const bool g = GG.teclaPressionada(Movimento::Tecla_G);

    if(p && !pAntes && !gameOver)
        pausado = !pausado;

    if(g && !gAntes && pausado)
        salvarJogada();

    pAntes = p;
    gAntes = g;
}

void Jogo::salvarJogada()
{
    try
    {
        std::ofstream arquivo(ARQ_PARTIDA);
        if(!arquivo)
            throw std::runtime_error(std::string("Erro ao gravar: ") + ARQ_PARTIDA);

        arquivo << faseAtual << ' ' << (pJog2 ? 2 : 1) << '\n';
        pFase->salvar();
        std::cout << "Jogada salva." << std::endl;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
    }
}

void Jogo::desenharInfo()
{
    std::ostringstream texto;

    if(pJog1)
        texto << "J1  Vidas: " << pJog1->getVidas() << "  Pontos: " << pJog1->getPontos();
    if(pJog2)
        texto << "        J2  Vidas: " << pJog2->getVidas() << "  Pontos: " << pJog2->getPontos();

    textoInfo.setString(texto.str());
    textoInfo.setPosition(20.0f, 10.0f);
    GG.desenharTexto(textoInfo);

    if(pausado)
    {
        textoInfo.setString("PAUSADO - P continua, G salva");
        textoInfo.setPosition(430.0f, 320.0f);
        GG.desenharTexto(textoInfo);
    }
}