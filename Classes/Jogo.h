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
        Entidades::Personagens::Jogador* pJog1;
        Entidades::Personagens::Jogador* pJog2;
        Fases::Fase* pFase;
        Entidades::Menu* pMenu;
        float tempoGameOver;       
        bool  gameOver;
        sf::Font fonteGameOver;
        sf::Text textoGameOver;
        int faseAtual;
        bool pausado;
        bool pAntes;
        bool gAntes;
        sf::Text textoInfo;

        void tratarTeclas();
        void salvarJogada();
        void desenharInfo();
        void atualizarPartida();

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