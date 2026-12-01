CATS RUN
Tecnicas de Programacao - CSE20 / S73 - UTFPR Curitiba
Prof. Dr. Jean M. Simao
Autores: Isabelle de Farias Rodrigues da Silva e Joao Francisco Rezende Pinto
Repositorio: https://github.com/chico-rzd/JogoTecProg

SISTEMA OPERACIONAL
- Windows 11, 64 bits.

COMPILADOR E FERRAMENTAS
- g++ 15.2.0 (MSYS2, ambiente UCRT64), padrao C++98/03.
- CMake 4.5.0-rc1 (minimo exigido: 3.21, por causa dos presets).
- Ninja (sistema de compilacao).
- Git (usado pelo CMake para obter a SFML).
- Visual Studio Code (editor).

BIBLIOTECA GRAFICA
- SFML 2.6.1, obtida automaticamente pelo CMake. A primeira configuracao
  precisa de internet. Nao e necessario instalar a SFML.
- A SFML e ligada de forma estatica: nao ha DLLs da SFML para copiar.

OBSERVACOES
- src/setjmp_shim.cpp e necessario para a ligacao com o g++ do MSYS2 UCRT64.

