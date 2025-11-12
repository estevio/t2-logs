#ifndef ESTRUCTURAS_HPP
#define ESTRUCTURAS_HPP

#include <string>

using namespace std;

/**
 * @brief Estructura que representa un nodo
 *
 * cada nodo contiene:
 * - parent: un puntero al nodo padre
 * - next[27]: un arreglo de tamaño del alfabeto a utilizar de punteros a nodos hijos
 * - priority: la prioridad del nodo en cantidad de accesos (más es mejor)
 *      si el trie es de tipo reciente, es el numero del último acceso al nodo
 *      si el trie es de tipo frecuencia, es la cantidad de veces que se ha accedido al nodo
 * - str: un puntero a la palabra en caso de que el nodo sea terminal, sino NULL
 * - best_terminal: un puntero al nodo con la mejor prioridad del subárbol
 * - best_priority: la prioridad del nodo best_terminal
 */
struct Nodo
{
    Nodo *parent;
    Nodo *next[27];
    int priority;
    string *str;
    Nodo *best_terminal;
    int best_priority;
};

/**
 * @brief inicializa un nodo
 *
 * @return un nodo inicializado
 */
inline Nodo *newNode()
{
    Nodo *nodo = new Nodo;
    nodo->parent = nullptr;
    for (int i = 0; i < 27; i++)
    {
        nodo->next[i] = nullptr;
    }
    nodo->priority = 0;
    nodo->str = nullptr;
    nodo->best_terminal = nullptr;
    nodo->best_priority = 0;
    return nodo;
}

/**
 * @brief Estructura que representa un Trie
 *
 * un Trie contiene:
 * - raiz: el nodo raiz
 * - tipo_reciente: el tipo de trie
 *      true si la prioridad se basa en el acceso más reciente
 *      false si la prioridad se basa en la frecuencia de accesos
 * - accesos: cantidad de accesos al trie
 * - nodos: cantidad de nodos en el trie
 */
class Trie
{
    Nodo *raiz;
    bool tipo_reciente; // no tengo claro si esto es necesario
    int accesos;
    int nodos;

    /**
     * @brief función auxiliar para actualizar la mejor prioridad de un nodo subiendo
     * hasta la raiz
     *
     * @param nodo es el nodo cuya best_priority se actualizará
     * @param terminal es un puntero al nodo terminal que reemplazará el puntero
     * actual en best_terminal
     * @param new_priority es la prioridad que reemplazará la actual en caso de
     * ser mayor a la anterior
     */
    void update_priority_aux(Nodo *nodo, Nodo *terminal, int new_priority);

public:
    /**
     * @brief constructor para la estructura
     *
     * @param reciente es un booleano, debe ser True si la prioridad del Trie es por
     * acceso reciente y False si es por acceso frecuente
     */
    Trie()
    {
        raiz = newNode();
        tipo_reciente = true;
        accesos = 0;
        nodos = 1;
    }

    void setTipo(bool tipo)
    {
        tipo_reciente = tipo;
    }

    /**
     * @brief inserta una palabra en el trie, agregando nodos cuando necesario
     *
     * @param word es la pababra a agregar
     */
    void insert(string word);

    /**
     * @brief desciende por el hijo asociado al caracter c de un nodo
     *
     * @param nodo es el nodo donde buscar su hijo
     * @param c es el caracter por el que debemos bajar
     */
    Nodo *descend(Nodo *nodo, char c);

    /**
     * @brief retorna un puntero al mejor autocompletado según el subárbol de un nodo
     *
     * @param nodo el nodo cuyo subárbol contiene el autocompletado
     * @return un puntero al mejor nodo terminal
     */
    Nodo *autocomplete(Nodo *nodo);

    /**
     * @brief actualiza la prioridad de un nodo y sus padres
     *
     * @param nodo el nodo cuya prioridad debemos actualizar
     */
    void update_priority(Nodo *nodo);

    // funciones para tests
    void tdescend();
    void tinsert();
    void tupdate();

    bool getTipo() { return tipo_reciente; }

    /**
     * @brief getter para la cantidad de nodos
     */
    int getNodos() { return nodos; }
    
    /**
     * @brief getter para la cantidad de accesos
     */
    int getAccesos() { return accesos; }
    
    /**
     * @brief getter para la raíz
     */
    Nodo* getRaiz() { return raiz; }
    
    /**
     * @brief incrementa los accesos (para tipo reciente)
     */
    void incrementarAccesos() { accesos++; }
};

/**
 * @brief compara 2 nodos
 *
 * @param nodo1 un nodo a comparar
 * @param nodo2 el otro nodo a comparar
 * @return true si son iguales, false si son distintos
 */
bool nodoEquals(Nodo *nodo1, Nodo *nodo2);

#endif