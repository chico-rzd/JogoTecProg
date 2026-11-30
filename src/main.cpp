#include "Jogo.h"
#include <time.h>
#include <iostream>

int main()
{   
    srand(time(NULL));
    
    try {
        Jogo jogo;
        jogo.executar();
    }
    catch(const std::exception& e){
        std::cerr << e.what() << '\n';
    }
    
    return 0;
}