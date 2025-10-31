#include "estructuras.hpp"

Nodo *Trie::autocomplete(Nodo *nodo)
{
    return nodo->best_terminal;
}