#include "estructuras.hpp"
#include <string>
#include <algorithm>
#include <cctype>
#include <iostream>

using namespace std;
/**
 * al insertar un nuevo nodo, debemos inicializar:
 * - parent con el padre
 * - priority con cero
 * - best_terminal con null si es terminal o con el nodo que corresponda
 * - best_priority con cero si es terminal o la que corresponda
 */
void Trie::insert(string word)
{
    // cout << "nodos: " << nodos << endl;
    // pasar word a minusculas para no tener que buscar en min/mayus
    transform(word.begin(), word.end(), word.begin(), ::tolower);
    // agregar el caracter $
    word.append("$");
    //  desciende por el árbol parando cuando
    //  no exista el nodo hijo
    //  o bien hayamos procesado la palabra entera incluyendo el caracter terminal
    unsigned int profundidad = 0;
    char c = word[0];
    Nodo *padre = raiz;
    Nodo *sgte = descend(raiz, c);
    while (sgte && (profundidad < word.length()))
    {
        profundidad++;
        c = word[profundidad];
        padre = sgte;
        sgte = descend(sgte, c);
    }
    // si no se ha procesado la palabra entera, procedemos a insertar
    // caso 1: llegamos a una hoja, debemos "abrir el camino" (difícil)
    if (padre->str != nullptr)
    {
        // revisamos que la palabra no haya sido insertada
        if (*padre->str == word)
            return;
        // si no, abrimos el camino
        // guardamos la hoja y su string para insertar al final
        Nodo *hojaS = padre;
        string wordS = *hojaS->str;
        // volvemos al padre de la hoja, acá debemos insertar
        padre = hojaS->parent;
        profundidad--;
        // las 2 palabras nunca coinciden completamente, porque word no ha sido insertada
        while (wordS[profundidad] == word[profundidad])
        {
            // insertar un nuevo nodo actualizando parent, next, best_terminal, best_priority
            // cout << "dentro de insertarI\nchar: " << word[profundidad] << endl;
            Nodo *insertarI = newNode();
            insertarI->parent = padre;
            padre->next[word[profundidad] - 'a'] = insertarI;
            // padre ahora será insertI
            padre = insertarI;
            // avanzar al sgte caracter
            profundidad++;
            nodos++;
        }
        // insertamos la hoja S y pasamos al caso 2
        // el nuevo padre de hojaS es padre
        hojaS->parent = padre;
        // agregamos el puntero a next
        // cout << wordS[profundidad] << endl;
        if (wordS[profundidad] == '$')
            padre->next[26] = hojaS;
        else
            padre->next[wordS[profundidad] - 'a'] = hojaS;
        Nodo *update_best_ter = hojaS->parent;
        while (update_best_ter->best_terminal == nullptr)
        {
            update_best_ter->best_terminal = hojaS;
            update_best_ter = update_best_ter->parent;
        }
    }
    // caso 2: simplemente agregamos la hoja (fácil)
    // creamos un nuevo nodo
    Nodo *insertar = newNode();
    insertar->parent = padre; // el padre del nuevo nodo es padre
    insertar->str = &word;    // el nuevo nodo contiene el str word
                              // colocamos el puntero a insertar en el arreglo next del padre
    // cout << word[profundidad] << endl;
    if (word[profundidad] == '$')
        padre->next[26] = insertar;
    else
        padre->next[word[profundidad] - 'a'] = insertar;
    if (padre->best_terminal == nullptr) // si el nodo no tenía hijos terminales
        padre->best_terminal = insertar; // agregamos este nuevo nodo como terminal
    // quizas esto ^^ se podría hacer con la cantidad de nodos (if nodos == 1)
    nodos++;
    // cout << "nodos: " << nodos << endl;
}