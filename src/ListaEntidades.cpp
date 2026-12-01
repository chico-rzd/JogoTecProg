#include <iostream>
#include "ListaEntidades.h"
#include "Entidade.h"
#include "Lista.h"

using namespace Listas;

ListaEntidades::ListaEntidades() : LEs() {}

ListaEntidades::~ListaEntidades() { limpar(); }

void ListaEntidades::incluir(Entidades::Entidade* pE)
{
    if (pE == NULL)
        std::cerr << "Entidade nula. Nao incluida." << std::endl;
    else
        LEs.incluir(pE);
}

void ListaEntidades::remover(Entidades::Entidade* pE)
{
    if (pE != NULL)
        LEs.remover(pE);
}

size_t ListaEntidades::getTamanho() const { return LEs.getTamanho(); }

Entidades::Entidade* ListaEntidades::operator[](int indice) const { return LEs[indice]; }

void ListaEntidades::limpar() { LEs.limpar(); }



void ListaEntidades::executar()
{
    for (size_t i = 0; i < LEs.getTamanho(); i++)
    {
        Entidades::Entidade* pE = LEs[static_cast<int>(i)];
        if (pE != NULL)
            pE->executar();
    }
}

void ListaEntidades::percorrer()
{
    for (size_t i = 0; i < LEs.getTamanho(); i++)
    {
        Entidades::Entidade* pE = LEs[static_cast<int>(i)];
        if (pE != NULL)
            pE->desenhar();
    }
}

void ListaEntidades::apagarEntidades(){

    for(size_t i = 0; i < LEs.getTamanho(); i++)
            delete LEs[static_cast<int>(i)];
            
        limpar();
}

void ListaEntidades::salvar()
{
    std::cout << "Entidades na lista:" << std::endl;
    LEs.percorrer();

    for(size_t i = 0; i < LEs.getTamanho(); i++)
    {
        Entidades::Entidade* pE = LEs[static_cast<int>(i)];
        if(pE != NULL)
            pE->salvar();
    }
}
