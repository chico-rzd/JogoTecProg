#include "Menu.h"
#include "Jogo.h"
#include "Gerenciador_Grafico.h"

namespace Entidades {

Menu::Menu(Jogo* pJogo) : Ente(), pJog(pJogo), faseSelecionada(1), selecionada(0),
                          cimaAntes(false), baixoAntes(false), enterAntes(false)
{
    carregaImagem("assets/fundoMenu.png");
    
    if(pFigura)
    {
        pFigura->setSize(sf::Vector2f(1280.0f,700.0f));
        pFigura->setPosition(0.0f,0.0f);
    }


    if(!fonte.loadFromFile("assets/ALGER.TTF")){
        throw std::runtime_error("Erro ao carregar a fonte assets/ALGER.TTF");
    }

    adicionarOpcao("1 Jogador");
    adicionarOpcao("2 Jogadores");
    adicionarOpcao("Noite");
    adicionarOpcao("Dia");
    adicionarOpcao("Sair");

}

Menu::~Menu() {}

void Menu::adicionarOpcao(const char* texto)
{
    sf::Text t;
    t.setFont(fonte);
    t.setString(texto);
    t.setCharacterSize(40);
    t.setPosition(300.0f, 200.0f + opcoes.size() * 70.0f);
    opcoes.push_back(t);
    atualizarCores();
}

void Menu::atualizarCores()
{
    for(size_t i = 0; i < opcoes.size(); i++)
        opcoes[i].setFillColor((int)i == selecionada ? sf::Color::Yellow : sf::Color::White);

}

void Menu::tratarEntrada()
{
    int total = (int)opcoes.size();

    bool cima  = sf::Keyboard::isKeyPressed(sf::Keyboard::Up);
    bool baixo = sf::Keyboard::isKeyPressed(sf::Keyboard::Down);
    bool enter = sf::Keyboard::isKeyPressed(sf::Keyboard::Return);

    if(cima && !cimaAntes)   selecionada = (selecionada - 1 + total) % total;
    if(baixo && !baixoAntes) selecionada = (selecionada + 1) % total;

    cimaAntes = cima;
    baixoAntes = baixo;

    atualizarCores();

    if(enter && !enterAntes)
    {
        enterAntes = true;
        if(selecionada == 0)
        {
            pJog->iniciarFase(1, faseSelecionada);
        }
        else if(selecionada == 1)
        {
            pJog->iniciarFase(2, faseSelecionada);
        }
        else if(selecionada == 2)
        {
            faseSelecionada = 2; 
            opcoes[2].setString("Noite [Selecionado]");
            opcoes[3].setString("Dia");
        }
        else if(selecionada == 3)
        {
            faseSelecionada = 1; 
            opcoes[2].setString("Noite");
            opcoes[3].setString("Dia [Selecionado]");
        }
        else if(selecionada == 4)
        {
            pJog->sair();
        }
        return;
    }
    enterAntes = enter;
}

void Menu::executar()
{
    tratarEntrada();

    desenhar();

    for(size_t i = 0; i < opcoes.size(); i++)
        pGG->desenharTexto(opcoes[i]);

}

}