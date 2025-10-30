#include "estructuras.hpp"
#include <iostream>

void tnodoEquals()
{
    Nodo nodo1 = newNode();
    Nodo nodo2 = newNode();
    Nodo hijo1 = newNode();
    Nodo hijo2 = newNode();
    string s = "hola$";
    string t = "hola$";
    hijo1.str = &s;
    hijo2.str = &t;
    bool res;
    res = nodoEquals(nodo1, nodo2);
    cout << "exp: 1\nres: " << res << endl;
    res = nodoEquals(hijo1, hijo2);
    cout << "exp: 1\nres: " << res << endl;
    nodo1.next[2] = &hijo1;
    nodo2.next[2] = &hijo2;
    hijo1.parent = &nodo1;
    hijo2.parent = &nodo2;
    res = nodoEquals(nodo1, nodo2);
    cout << "exp: 1\nres: " << res << endl;
    res = nodoEquals(hijo1, hijo2);
    cout << "exp: 1\nres: " << res << endl;
    nodo1.best_terminal = &hijo1;
    nodo2.best_terminal = &hijo2;
    res = nodoEquals(nodo1, nodo2);
    cout << "exp: 1\nres: " << res << endl;
}