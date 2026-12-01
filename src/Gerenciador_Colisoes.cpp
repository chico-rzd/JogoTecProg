#include "Gerenciador_Colisoes.h"
#include "Chao.h"
#include "stdafx.h"

using std::cerr;
using std::endl;

namespace Gerenciadores{
    
Gerenciador_Colisoes::Gerenciador_Colisoes()
: LIs(), LOs(), LPs(), pJog1(NULL), pJog2(NULL), pChao(NULL) {}

Gerenciador_Colisoes::~Gerenciador_Colisoes()
{
    LIs.clear();
    LOs.clear();
    LPs.clear();

    pJog1 = NULL;
    pJog2 = NULL;
}

void Gerenciador_Colisoes::incluirInimigo(Entidades::Personagens::Inimigo* pi)
{
    if(pi == NULL){
        cerr << "Erro em adicionar inimigo" << endl;
        return;
    }
    LIs.push_back(pi);
}

void Gerenciador_Colisoes::incluirObstaculo(Obstaculos::Obstaculo* po)
{
    if(po == NULL){
        cerr << "Erro em adicionar obstaculo" << endl;
        return;
    }
    LOs.push_back(po);
}

void Gerenciador_Colisoes::incluirProjetil(Entidades::NovelodeLa* pj)
{
    if(pj == NULL){
        cerr << "Erro em adicionar projetil" << endl;
        return;
    }
    LPs.insert(pj);
}

void Gerenciador_Colisoes::incluirJogador(Entidades::Personagens::Jogador* pJog)
{
    if(pJog1 == NULL)
        pJog1 =pJog;
    else if (pJog2 == NULL)
        pJog2 = pJog;
}
void Gerenciador_Colisoes::incluirChao(Entidades::Chao* pC){
    
    if(!pC){
        std::cerr << "Erro em adicionar o chao";
        return;
    }
    pChao = pC;
}

const bool Gerenciador_Colisoes::verificarColisao(Entidades::Entidade* pe1, Entidades::Entidade* pe2)
{
    if((pe1 == NULL) || (pe2 == NULL) )
        return false;

    return (pe1->getLimitesEntidade()).intersects(pe2->getLimitesEntidade());
}

void Gerenciador_Colisoes::tratarColisoesJogsObstacs(Entidades::Personagens::Jogador* pJog) 
{
    if(pJog == NULL) return;
    
    std::list<Obstaculos::Obstaculo*>::iterator it;
    
    for(it = LOs.begin(); it != LOs.end(); ++it) 
    {
        if(verificarColisao(pJog, *it))
        (*it)->obstaculizar(pJog);
    }
}
void Gerenciador_Colisoes::tratarColisoesJogsObstacs()
{
    tratarColisoesJogsObstacs(pJog1);
    tratarColisoesJogsObstacs(pJog2);
} 

void Gerenciador_Colisoes::tratarColisoesJogsInimgs(Entidades::Personagens::Jogador* pJog) {

    if(pJog == NULL) return;

    std::vector<Entidades::Personagens::Inimigo*>::iterator it;

    for(it = LIs.begin(); it != LIs.end(); ++it){

        if(verificarColisao(pJog, *it))
            pJog->colidir(*it);
    }

}

void Gerenciador_Colisoes::tratarColisoesJogsInimgs()
{
    tratarColisoesJogsInimgs(pJog1);
    tratarColisoesJogsInimgs(pJog2);
}

void Gerenciador_Colisoes::tratarColisoesJogsProjeteis(Entidades::Personagens::Jogador* pJog)
{
    if(pJog == NULL || pJog->estaMorto()) return;

    std::set<Entidades::NovelodeLa*>::iterator it;

    for(it = LPs.begin(); it != LPs.end(); ++it)
    {
        if((*it)->getAtivo() && verificarColisao(pJog, *it))
            (*it)->colidirJog(pJog);
    }
}

void Gerenciador_Colisoes::tratarColisoesJogsProjeteis()
{
    tratarColisoesJogsProjeteis(pJog1);
    tratarColisoesJogsProjeteis(pJog2);

    std::set<Entidades::NovelodeLa*>::iterator it;

    for(it = LPs.begin(); it != LPs.end(); ++it)
        barrarProjetil(*it);
}

void Gerenciador_Colisoes::barrarProjetil(Entidades::NovelodeLa* pN)
{
    if(pN == NULL || !pN->getAtivo()) return;

    if(pChao != NULL && pN->getLimitesEntidade().intersects(pChao->getLimites()))
    {
        pN->desativar();
        return;
    }

    std::list<Obstaculos::Obstaculo*>::iterator it;

    for(it = LOs.begin(); it != LOs.end(); ++it)
    {
        if(verificarColisao(pN, *it))
        {
            pN->desativar();
            return;
        }
    }
}

void Gerenciador_Colisoes::tratarColisaoChao()
{
    apoiarNoChao(pJog1);
    apoiarNoChao(pJog2);
}

void Gerenciador_Colisoes::apoiarNoChao(Entidades::Entidade* pE)
{
    if(pChao == NULL || !pE) return;


    sf::FloatRect limitesEntidade = pE->getLimitesEntidade();
    sf::FloatRect limitesChao = pChao->getLimites();

    float pes = limitesEntidade.top + limitesEntidade.height;

    //true se a hitbox da entidade se sobrepoe ao chao na horizontal (senao ela esta ao lado do chao e continua caindo)
    bool dentroX = limitesEntidade.left + limitesEntidade.width > limitesChao.left 
                && limitesEntidade.left < limitesChao.left + limitesChao.width;

    if(dentroX && pes >= limitesChao.top){
        pE->pousar(limitesChao.top); // pes >= topo do chao ve se a entidade tocou ou afundou no chao. Se sim, ent ela pousa
    }
}

void Gerenciador_Colisoes::apoiar(Entidades::Entidade* pE)
{
    if(pE == NULL || !pE->estaCaindo()) return;

    apoiarNoChao(pE);

    std::list<Obstaculos::Obstaculo*>::iterator it;

    for(it = LOs.begin(); it != LOs.end(); ++it)
        (*it)->apoiar(pE);
}

void Gerenciador_Colisoes::tratarApoios()
{
    std::vector<Entidades::Personagens::Inimigo*>::iterator itI;

    for(itI = LIs.begin(); itI != LIs.end(); ++itI)
        apoiar(*itI);

    std::list<Obstaculos::Obstaculo*>::iterator itO;

    for(itO = LOs.begin(); itO != LOs.end(); ++itO)
        apoiar(*itO);
}

void Gerenciador_Colisoes::executar() 
{
    tratarColisoesJogsObstacs();
    tratarColisaoChao();
    tratarApoios();
    tratarColisoesJogsInimgs();
    tratarColisoesJogsProjeteis();
}

int Gerenciador_Colisoes::inimigosVivos() const
{
    int vivos = 0; 
    
    std::vector<Entidades::Personagens::Inimigo*>::const_iterator it;

    for(it = LIs.begin(); it < LIs.end(); ++it)
        if((*it)->estaVivo()) vivos++;
    return vivos;
}
 
}