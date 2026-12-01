#pragma once 
#include "Gerenciador_Grafico.h"
#include "Fase.h"
#include "Dia.h"
#include "Menu.h"

namespace Entidades {
    namespace Personagens {
        class Jogador;
    }
}
namespace Obstaculos {
    class Plataforma;
    class Roseira;
    class Poca;
}

class Jogo {
    private:

        Gerenciadores::Gerenciador_Grafico GG;
        Entidades::Personagens::Jogador* pJogador1;
        Entidades::Personagens::Jogador* pJogador2;
        Fases::Fase* pFase;
        Entidades::Menu* pMenu;
        float tempoGameOver;       
        bool  gameOver;
        sf::Font fonteGameOver;
        sf::Text textoGameOver;
        int faseAtual;

    public:

        Jogo();
        ~Jogo();    
        void iniciarFase(int numJogadores, int fase = 1);
        bool todosMortos() const;
        void encerrarFase();
        void apagarFase();
        void trocarFase(int fase);
        void executar();
        void sair();

};  