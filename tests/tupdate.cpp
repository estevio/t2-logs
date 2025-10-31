#include "estructuras.hpp"
#include <iostream>

void Trie::tupdate()
{
    // insertar un árbol pequeño
    insert("bad");
    insert("art");
    insert("bag");
    insert("baggy");
    /* crear "arbol" para comparar usando la estructura, no el trie
    (agregar vars para #nodos, #accesos y tipo) */
    int cant_nodos = 8;
    int cant_accesos = 0;
    bool tipo = tipo_reciente;
    Nodo *nodo1 = newNode();
    Nodo *art = newNode();
    nodo1->next[0] = art;
    art->parent = nodo1;
    string sart = "art$";
    art->str = &sart;
    Nodo *nodo2 = newNode();
    nodo2->parent = nodo1;
    nodo1->next[1] = nodo2;
    Nodo *nodo3 = newNode();
    nodo2->next[0] = nodo3;
    nodo3->parent = nodo2;
    Nodo *bad = newNode();
    bad->parent = nodo3;
    nodo3->next[3] = bad;
    nodo1->best_terminal = bad;
    nodo2->best_terminal = bad;
    nodo3->best_terminal = bad;
    string sbad = "bad$";
    bad->str = &sbad;
    Nodo *nodo4 = newNode();
    nodo4->parent = nodo3;
    nodo3->next[6] = nodo4;
    Nodo *bag = newNode();
    bag->parent = nodo4;
    nodo4->next[26] = bag;
    nodo4->best_terminal = bag;
    string sbag = "bag$";
    bag->str = &sbag;
    Nodo *baggy = newNode();
    baggy->parent = nodo4;
    nodo4->next[6] = baggy;
    string sbaggy = "baggy$";
    baggy->str = &sbaggy;
    // comparar ambos árboles
    Nodo *trie1 = raiz;
    Nodo *trie2 = raiz->next[1];
    Nodo *trie3 = trie2->next[0];
    Nodo *trie4 = trie3->next[6];
    Nodo *trieart = raiz->next[0];
    Nodo *triebad = trie3->next[3];
    Nodo *triebag = trie4->next[26];
    Nodo *triebaggy = trie4->next[6];

    auto compare = [&]()
    {
        bool pass = true;
        if (!nodoEquals(trie1, nodo1))
        {
            cout << "nodo1\n";
            pass = false;
        }
        if (!nodoEquals(trie2, nodo2))
        {
            cout << "nodo2\n";
            pass = false;
        }
        if (!nodoEquals(trie3, nodo3))
        {
            cout << "nodo3\n";
            pass = false;
        }
        if (!nodoEquals(trie4, nodo4))
        {
            cout << "nodo4\n";
            pass = false;
        }
        if (!nodoEquals(trieart, art))
        {
            cout << "nodo art\n";
            pass = false;
        }
        if (!nodoEquals(triebad, bad))
        {
            cout << "nodo bad\n";
            pass = false;
        }
        if (!nodoEquals(triebag, bag))
        {
            cout << "nodo bag\n";
            pass = false;
        }
        if (!nodoEquals(triebaggy, baggy))
        {
            cout << "nodo baggy\n";
            pass = false;
        }
        if (nodos != cant_nodos)
        {
            cout << "cant nodos\n";
            pass = false;
        }
        if (accesos != cant_accesos)
        {
            cout << "cant_accesos\n";
            pass = false;
        }
        if (tipo_reciente != tipo)
        {
            cout << "tipo\n";
            pass = false;
        }
        cout << pass << "\n";
    };

    Nodo *complete_expected[4] = {bad, bad, bad, bag};
    auto complete = [&]()
    {
        bool pass = true;
        Nodo *completed = autocomplete(trie1);
        if (!nodoEquals(completed, complete_expected[0]))
        {
            cout << "autocompleted de nodo1 fallado\n";
            pass = false;
        }
        completed = autocomplete(trie2);
        if (!nodoEquals(completed, complete_expected[1]))
        {
            cout << "autocompleted de nodo2 fallado\n";
            pass = false;
        }
        completed = autocomplete(trie3);
        if (!nodoEquals(completed, complete_expected[2]))
        {
            cout << "autocompleted de nodo3 fallado\n";
            pass = false;
        }
        completed = autocomplete(trie4);
        if (!nodoEquals(completed, complete_expected[3]))
        {
            cout << "autocompleted de nodo4 fallado\n";
            pass = false;
        }
        cout << pass << endl;
    };

    cout << "comparacion preliminar: ";
    compare();
    cout << "autocomplete: ";
    complete();

    cout << "update_priority art: ";
    accesos++;
    update_priority(trieart);
    nodo1->best_terminal = art;
    nodo1->best_priority = 1;
    art->priority = 1;
    cant_accesos++;
    compare();
    cout << "autocomplete: ";
    complete_expected[0] = art;
    complete();

    cout << "update_priority baggy: ";
    if (tipo_reciente)
    {
        accesos++;
        cant_accesos++;
    }
    else
    {
        update_priority(triebaggy);
    }
    update_priority(triebaggy);
    nodo1->best_priority = 2;
    nodo1->best_terminal = baggy;
    nodo2->best_priority = 2;
    nodo2->best_terminal = baggy;
    nodo3->best_priority = 2;
    nodo3->best_terminal = baggy;
    nodo4->best_priority = 2;
    nodo4->best_terminal = baggy;
    baggy->priority = 2;
    compare();
    cout << "autocomplete: ";
    complete_expected[0] = baggy;
    complete_expected[1] = baggy;
    complete_expected[2] = baggy;
    complete_expected[3] = baggy;
    complete();

    cout << "update_priority bad: ";
    if (tipo_reciente)
    {
        accesos++;
        cant_accesos++;
    }
    else
    {
        update_priority(triebad);
        update_priority(triebad);
    }
    update_priority(triebad);
    nodo1->best_terminal = bad;
    nodo1->best_priority = 3;
    nodo2->best_terminal = bad;
    nodo2->best_priority = 3;
    nodo3->best_terminal = bad;
    nodo3->best_priority = 3;
    bad->priority = 3;
    compare();
    cout << "autocomplete: ";
    complete_expected[0] = bad;
    complete_expected[1] = bad;
    complete_expected[2] = bad;
    complete();

    // solo para tipo frecuente
    if (!tipo_reciente)
    {
        cout << "update_priority bag: ";
        update_priority(triebag);
        bag->priority++;
        compare();
        cout << "autocomplete: ";
        complete();
    }
}