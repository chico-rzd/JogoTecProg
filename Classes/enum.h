#pragma once

namespace Texturas {
    enum Modo{ ESTICAR_FIGURA, REPETIR_FIGURA };
}

namespace Movimento  {

    typedef enum  
    {
        Seta_cima, Seta_baixo, Seta_esquerda, Seta_direita,
        Tecla_W, Tecla_S, Tecla_A, Tecla_D,
        Tecla_P, Tecla_G
    } Teclas;

    typedef struct Controles {
        Teclas cima;
        Teclas baixo;
        Teclas esquerda;
        Teclas direita;
    } Controles;
}
namespace Estilos {

    typedef enum 
    {
        PRETO,
        VERMELHO
        
    } Cores;
}