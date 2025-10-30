#include "estructuras.hpp"
#include <vector>
#include <iostream>

using namespace std;

bool nodoEquals(Nodo *nodo1, Nodo *nodo2)
{
    if ((nodo1->parent == nullptr) ^ (nodo2->parent == nullptr))
        return false;
    else if (nodo1->parent && nodo2->parent)
    {
        if (!nodoEquals(nodo1->parent, nodo2->parent))
            return false;
    }
    for (int i = 0; i < 27; i++)
    {
        if (nodo1->next[i] && nodo2->next[i])
        {
            if (!nodoEquals(nodo1->next[i], nodo2->next[i]))
                return false;
        }
        else if ((nodo1->next[i] == nullptr) ^ (nodo2->next[i] == nullptr))
            return false;
    }
    cout << "inside nodoEquals\n";
    if (nodo1->priority != nodo2->priority)
    {
        cout << "!= priority\n1: " << nodo1->priority << "\n2: " << nodo2->priority << endl;
        return false;
    }
    cout << "== priority\n";
    if (nodo1->str != nullptr && nodo2->str != nullptr)
    {
        string str1 = *nodo1->str;
        string str2 = *nodo2->str;
        if (str1 != str2)
        {
            cout << "!= str\nstr1: " << *nodo1->str << "\nstr2: " << *nodo2->str << endl;
            return false;
        }
    }
    else if ((nodo1->str == nullptr) ^ (nodo2->str == nullptr))
    {
        cout << "!= str\n";
        return false;
    }
    cout << "== str\n";
    bool best_ter;
    if ((nodo1->best_terminal == nullptr) ^ (nodo2->best_terminal == nullptr))
    {
        cout << "!= best_terminal: only one nullptr\n";
        return false;
    }
    else if ((nodo1->best_terminal == nullptr && nodo2->best_terminal == nullptr))
        best_ter = true;
    else
    {
        best_ter = nodoEquals(nodo1->best_terminal, nodo2->best_terminal);
        // cout << "ter1->priority: " << ter1->priority << "\nter2->priority: " << ter2->priority << endl;
    }
    if (!best_ter)
    {
        cout << "!= best_terminal\n";
        return false;
    }
    cout << "== best_terminal\n";
    if (nodo1->best_priority != nodo2->best_priority)
    {
        cout << "!= best_priority\n";
        return false;
    }
    cout << "== best_priority\n";
    return true;
}

bool Trie::trieCompare(Nodo *other)
{
    vector<Nodo *> stack;
    stack.push_back(raiz);
    Nodo actual;
    while (stack.back())
    {
        actual = *stack.back();
        stack.pop_back();
        for (int i = 0; i < 27; i++)
        {
            if (actual.next[i])
            {
                stack.push_back(actual.next[i]);
            }
        }
    }
}