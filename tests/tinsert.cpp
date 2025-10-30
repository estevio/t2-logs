#include "estructuras.hpp"
#include <iostream>

using namespace std;

void Trie::tinsert()
{
    Nodo *nodo1 = newNode();
    Nodo *nodo2 = newNode();
    Nodo *hijo1 = newNode();
    Nodo *hijo2 = newNode();
    Nodo *terminal1 = newNode();
    Nodo *terminal2 = newNode();
    string s = "hola$";
    string t = "hola$";
    nodo1->next[2] = hijo1;
    nodo2->next[2] = hijo2;
    hijo1->parent = nodo1;
    hijo2->parent = nodo2;
    nodo1->best_terminal = terminal1;
    nodo2->best_terminal = terminal2;
    hijo1->next[4] = terminal1;
    hijo2->next[4] = terminal2;
    terminal1->parent = hijo1;
    terminal2->parent = hijo2;
    terminal1->str = &s;
    terminal2->str = &t;
    hijo1->best_terminal = terminal1;
    hijo2->best_terminal = terminal2;

    cout << nodoEquals(nodo1, nodo2) << endl;
    cout << "insert test!!\n";
    // "Trie" para comparar
    Nodo *compare = newNode();
    // bool tipo_compare = tipo_reciente;
    int nodos_compare = 1;

    // insertar la primera palabra: bad
    cout << "\ninsert bad$\n\n";
    insert("bad");
    string sbad = "bad$";
    Nodo *bad = newNode();
    bad->str = &sbad;
    bad->parent = compare;
    compare->next[1] = bad;
    compare->best_terminal = bad;
    nodos_compare++;
    bool pass = nodoEquals(raiz, compare);
    // Nodo *nodocmp = raiz->next[1];
    Nodo *nodocmp = raiz->best_terminal;
    cout << "pri->cmp: " << nodocmp->priority << "\npri->bad: " << bad->priority << endl;
    if (!nodoEquals(nodocmp, bad))
    {
        cout << "nodocmp != bad\n";
        pass = false;
    }
    else
        cout << "nodocmp == bad\n";
    if (nodos != nodos_compare)
    {
        cout << "nodos != nodos_compare\n";
        pass = false;
    }
    else
        cout << "nodos == nodos_compare\n";
    if (pass)
        cout << "insert bad succesful\n";
    else
        cout << "insert bad failed\n";

    // insertar la segunda palabra: art
    cout << "\ninsert art$\n\n";
    insert("art");
    Nodo *art = newNode();
    art->parent = compare;
    string sart = "art$";
    art->str = &sart;
    compare->next[0] = art;
    pass = nodoEquals(raiz, compare);
    if (!nodoEquals(raiz->next[1], bad))
        pass = false;
    if (!nodoEquals(raiz->next[0], art))
        pass = false;
    if (pass)
        cout << "insert art succesful\n";
    else
        cout << "insert art failed\n";

    // insertar la tercera palabra: bag
    cout << "\ninsert bag$\n\n";
    insert("bag");
    Nodo *b = newNode();
    b->parent = compare;
    compare->next[1] = b;
    Nodo *ba = newNode();
    ba->parent = b;
    b->next[0] = ba;
    ba->next[3] = bad;
    Nodo *bag = newNode();
    bag->parent = ba;
    string sbag = "bag$";
    bag->str = &sbag;
    ba->next[6] = bag;
    Nodo *term = raiz->next[1];
    term = term->next[0];
    term = term->next[3];
    if (!nodoEquals(term, bad))
        pass = false;
    term = term->parent;
    term = term->next[6];
    if (!nodoEquals(term, bag))
        pass = false;
    if (pass)
        cout << "insert bag succesful\n";
    else
        cout << "insert bag failed\n";
    // insertar la cuarta palabra: best
    // insertar la quinta palabra: baggy

    cout << "insert test fin\n";
}

/**
 * al insertar un nuevo nodo, debemos inicializar:
 * - parent con el padre
 * - next con punteros nulos, excepto los que corresponda
 * - priority con cero siempre (?
 * - str con un string vacío (?
 * - best_terminal con null si es terminal o con el nodo que corresponda
 * - best_priority con cero si es terminal o la que corresponda
 */