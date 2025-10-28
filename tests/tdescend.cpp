#include "estructuras.hpp"
#include <iostream>

using namespace std;

void Trie::tdescend()
{
    // palabras en el árbol: art, bad, bag, baggy, best, bigger, gap, gone
    // solo me interesa next y str para esta prueba
    Nodo art;
    art.str = "art$";
    raiz.next[0] = &art;
    Nodo b;
    raiz.next[1] = &b;
    Nodo ba;
    b.next[0] = &ba;
    Nodo bag;
    ba.next[6] = &bag;
    Nodo bagt;
    bagt.str = "bag$";
    bag.next[26] = &bagt;
    Nodo bad;
    bad.str = "bad$";
    ba.next[3] = &bad;
    Nodo baggy;
    baggy.str = "baggy$";
    bag.next[6] = &baggy;
    Nodo best;
    best.str = "best$";
    b.next[4] = &best;
    Nodo bigger;
    bigger.str = "bigger$";
    b.next[8] = &bigger;
    Nodo g;
    raiz.next[6] = &g;
    Nodo gap;
    gap.str = "gap$";
    Nodo gone;
    g.next[0] = &gap;
    gone.str = "gone$";
    g.next[14] = &gone;

    Nodo *nodo = descend(raiz, 'a');
    if (nodo == &art)
        cout << "descend raiz, a pasado\n";
    else
        cout << "descend raiz, a fallido\n";

    nodo = descend(raiz, 'b');
    if (nodo == &b)
        cout << "descend raiz, b pasado\n";
    else
        cout << "descend raiz, b fallido\n";

    nodo = descend(b, 'a');
    if (nodo == &ba)
        cout << "descend b, a pasado\n";
    else
        cout << "descend b, a fallido\n";

    nodo = descend(ba, 'd');
    if (nodo == &bad)
        cout << "descend ba, d pasado\n";
    else
        cout << "descend ba, d fallido\n";

    nodo = descend(ba, 'g');
    if (nodo == &bag)
        cout << "descend ba, g pasado\n";
    else
        cout << "descend ba, g fallido\n";

    nodo = descend(bag, '$');
    if (nodo == &bagt)
        cout << "descend bag, $ pasado\n";
    else
        cout << "descend bag, $ fallido\n";

    nodo = descend(bag, 'g');
    if (nodo == &baggy)
        cout << "descend bag, g pasado\n";
    else
        cout << "descend bag, g fallido\n";

    nodo = descend(b, 'e');
    if (nodo == &best)
        cout << "descend b, e pasado\n";
    else
        cout << "descend b, e fallido\n";

    nodo = descend(b, 'i');
    if (nodo == &bigger)
        cout << "descend b, i pasado\n";
    else
        cout << "descend b, i fallido\n";

    nodo = descend(raiz, 'g');
    if (nodo == &g)
        cout << "descend raiz, g pasado\n";
    else
        cout << "descend raiz, g fallido\n";

    nodo = descend(g, 'a');
    if (nodo == &gap)
        cout << "descend g, a pasado\n";
    else
        cout << "descend g, a fallido\n";

    nodo = descend(g, 'o');
    if (nodo == &gone)
        cout << "descend g, o pasado\n";
    else
        cout << "descend g, o fallido\n";
    // caso nullptr
    nodo = descend(raiz, 'c');
    if (nodo == nullptr)
        cout << "descend raiz, c pasado\n";
    else
        cout << "descend raiz, c fallido\n";
    // faltan los casos nullptr de nodos no raíz
}