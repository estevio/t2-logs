#include "estructuras.hpp"
#include <iostream>

using namespace std;

int main()
{

    Trie trie;
    cout << "==== tipo reciente ====\n";
    trie.tupdate();
    Trie triefrec;
    triefrec.setTipo(false);
    cout << "==== tipo frecuente ====\n";
    triefrec.tupdate();
    return 0;
}