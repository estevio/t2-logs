#ifndef EXPERIMENTADOR_HPP
#define EXPERIMENTADOR_HPP

#include "estructuras.hpp"
#include <string>

class Experimentador {
private:
    Trie* trie;
    
public:
    Experimentador(bool es_reciente);
    ~Experimentador();
    
    // Experimento 4.1: Consumo de memoria
    void experimentoMemoria(const std::string& archivo_palabras);
    
    // Experimento 4.2: Memoria y tiempo
    void experimentoMemoriaYTiempo(const std::string& archivo_palabras);
    
    // Experimento 4.3: Autocompletado
    void experimentoAutocompletado(const std::string& archivo_palabras, const std::string& nombre_archivo_texto);
    
    // Función auxiliar para simular escritura de una palabra
    int simularEscritura(const std::string& palabra);

};

#endif