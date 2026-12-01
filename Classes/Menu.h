#pragma once
#include "Ente.h"
#include <SFML/Graphics.hpp>
#include <vector>

class Jogo;

namespace Entidades {

    class Menu : public Ente
    {
        private:
            Jogo* pJog;
            sf::Font fonte;
            std::vector<sf::Text> opcoes;
            int faseSelecionada;
            int selecionada;
            bool cimaAntes;
            bool baixoAntes;
            bool enterAntes;

            void adicionarOpcao(const char* texto);
            void atualizarCores();
            void tratarEntrada();

        public:
            Menu(Jogo* pJogo);
            ~Menu();
            void executar();
    };
}