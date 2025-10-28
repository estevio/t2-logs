#include "estructuras.hpp"
#include <vector>

using namespace std;

bool nodoEquals(Nodo nodo1, Nodo nodo2)
{
    /*
    if (!nodoEquals(*nodo1.parent, *nodo2.parent))
        return false;
    for (int i = 0; i < 27; i++)
    {
        if (!nodoEquals(*nodo1.next[i], *nodo2.next[i]))
            return false;
    }
    */
    if (nodo1.priority != nodo2.priority)
        return false;
    if (nodo1.str != nodo2.str)
        return false;
    if (nodo1.best_terminal != nodo2.best_terminal)
        return false;
    if (nodo1.best_priority != nodo2.best_priority)
        return false;
    return true;
}

Nodo newNode()
{
    Nodo nodo;
    nodo.parent = nullptr;
    for (int i = 0; i < 27; i++)
    {
        nodo.next[i] = nullptr;
    }
    nodo.priority = 0;
    nodo.str = "";
    nodo.best_terminal = nullptr;
    nodo.best_priority = 0;
    return nodo;
}

/*
bool Trie::trieCompare(Trie other)
{
    vector<Nodo *> stack;
    stack.push_back(&raiz);
    vector<Nodo *> stackTerminal;
    Nodo actual;
    while (stack.back())
    {
        actual = *stack.back();
        stack.pop_back();
        bool terminal = true;
        for (int i = 0; i < 27; i++)
        {
            if (actual.next[i])
            {
                stack.push_back(actual.next[i]);
                terminal = false;
            }
        }
        if (terminal)
            stackTerminal.push_back(&actual);
    }
    while(stackTerminal.back()) {
        //
    }
}
*/