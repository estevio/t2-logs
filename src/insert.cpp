#include "estructuras.hpp"
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;
/**
 * al insertar un nuevo nodo, debemos inicializar:
 * - parent con el padre
 * - next con punteros nulos, excepto los que corresponda
 * - priority con cero
 * - str con un string vacío?
 * - best_terminal con null si es terminal o con el nodo que corresponda
 * - best_priority con cero si es terminal o la que corresponda
 */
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
    if (profundidad == word.length()) // -1?
        return;
    // si no se ha procesado la palabra entera, procedemos a insertar
}