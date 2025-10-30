#include "estructuras.hpp"
#include <iostream>

using namespace std;

void Trie::tinsert()
{
    cout << "insert test!!\n";
    // "Trie" para comparar
    Nodo compare = newNode();
    // bool tipo_compare = tipo_reciente;
    int nodos_compare = 1;

    // insertar la primera palabra: bad
    cout << "\ninsert bad$\n\n";
    insert("bad");
    string sbad = "bad$";
    Nodo bad = newNode();
    bad.str = &sbad;
    bad.parent = &compare;
    compare.next[1] = &bad;
    compare.best_terminal = &bad;
    nodos_compare++;
    bool pass = nodoEquals(&raiz, &compare);
    // Nodo *nodocmp = raiz.next[1];
    Nodo *nodocmp = raiz.best_terminal;
    cout << "pri.cmp: " << nodocmp->priority << "\npri.bad: " << bad.priority << endl;
    if (!nodoEquals(nodocmp, &bad))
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
    /*
    cout << "\ninsert art$\n\n";
    insert("art");
    Nodo art = newNode();
    art.parent = &compare;
    string sart = "art$";
    art.str = &sart;
    compare.next[0] = &art;
    pass = nodoEquals(raiz, compare);
    if (!nodoEquals(*raiz.next[1], bad))
        pass = false;
    if (!nodoEquals(*raiz.next[0], art))
        pass = false;
    if (pass)
        cout << "insert art succesful\n";
    else
        cout << "insert art failed\n";

    // insertar la tercera palabra: bag
    cout << "\ninsert bag$\n\n";
    Nodo b = newNode();
    b.parent = &compare;
    compare.next[1] = &b;
    Nodo ba = newNode();
    ba.parent = &b;
    b.next[0] = &ba;
    ba.next[3] = &bad;
    Nodo bag = newNode();
    bag.parent = &ba;
    string sbag = "bag$";
    bag.str = &sbag;
    ba.next[6] = &bag;
    Nodo term = *raiz.next[1];
    term = *term.next[0];
    term = *term.next[3];
    if (!nodoEquals(term, bad))
        pass = false;
    term = *term.parent;
    term = *term.next[6];
    if (!nodoEquals(term, bag))
        pass = false;
    if (pass)
        cout << "insert bag succesful\n";
    else
        cout << "insert bag failed\n";
    // insertar la cuarta palabra: best
    // insertar la quinta palabra: baggy
    */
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