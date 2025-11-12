#include "estructuras.hpp"
#include <iostream>

using namespace std;

void Trie::update_priority(Nodo *nodo)
{
    if (nodo->str == nullptr)
    {
        cout << "nodo inicial no es terminal :c\n";
        return;
    }
    int new_priority;
    // si es tipo reciente
    if (tipo_reciente) {
        // Usar contador estático para accesos recientes
        static int contador_accesos = 0;
        new_priority = ++contador_accesos;
    }
    // si es tipo frecuente
    else {
        new_priority = nodo->priority + 1;
    }
    nodo->priority = new_priority;
    update_priority_aux(nodo->parent, nodo, new_priority);
}

void Trie::update_priority_aux(Nodo *nodo, Nodo *terminal, int new_priority)
{
    if (nodo == nullptr) return;
    
    if (nodo->best_priority < new_priority)
    {
        nodo->best_priority = new_priority;
        nodo->best_terminal = terminal;
    }
    if (nodo->parent)
        update_priority_aux(nodo->parent, terminal, new_priority);
}