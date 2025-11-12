#include "estructuras.hpp"

Nodo *Trie::autocomplete(Nodo *nodo) {
    if (nodo == nullptr) return nullptr;
    return nodo->best_terminal;
}