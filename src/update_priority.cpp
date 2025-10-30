#include "estructuras.hpp"

void Trie::update_priority(Nodo *nodo)
{
    // si es tipo reciente
    if (tipo_reciente)
    {
        nodo->priority = accesos;
    }
    else
    {
        // si es tipo frecuente
        nodo->priority++;
    }
}