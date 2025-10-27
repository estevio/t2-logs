#include "estructuras.hpp"
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

void Trie::insert(string word)
{
    // pasar word a minusculas para no tener que buscar en min/mayus
    transform(word.begin(), word.end(), word.begin(), ::tolower);
    // agregar el caracter $
    word.append("$");
    // desciende por el árbol parando cuando
    // no exista el nodo hijo
    // o bien hayamos procesado la palabra entera incluyendo el caracter terminal
    int profundidad = 0;
    char c = word[0];
    Nodo *sgte = descend(raiz, c);
    while (sgte && (profundidad < word.length()))
    {
        profundidad++;
        c = word[profundidad];
        sgte = descend(*sgte, c);
    }
    // si ya iteramos sobre la palabra completa, la palabra ya fue insertada (terminar)
    if (profundidad == word.length())
        return;
    // si no se ha procesado la palabra entera, procedemos a insertar
}