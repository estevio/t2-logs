#include "estructuras.hpp"

Nodo *Trie::descend(Nodo *nodo, char c)
{
    // calcular posición de c en el array next
    if (c == '$')
        return nodo->next[26];
    else
        return nodo->next[c - 'a'];
}