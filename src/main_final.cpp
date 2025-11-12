#include "estructuras.hpp"
#include "experimentador.hpp"
#include <iostream>
#include <chrono>

using namespace std;
using namespace std::chrono;

void ejecutarPruebas() {
    cout << "=== PRUEBAS BASICAS ===\n";
    
    Trie trie;
    trie.insert("hello");
    trie.insert("world");
    cout << "Pruebas basicas OK - Nodos: " << trie.getNodos() << endl;
}

void ejecutarExperimento1() {
    cout << "\n=== EXPERIMENTO 4.1 - CONSUMO MEMORIA ===\n";
    Experimentador exp(true);
    exp.experimentoMemoria("words.txt");
}

void ejecutarExperimento2() {
    cout << "\n=== EXPERIMENTO 4.2 - TIEMPO INSERCION ===\n";
    Experimentador exp(true);
    exp.experimentoMemoriaYTiempo("words.txt");
}

void ejecutarExperimento3() {
    cout << "\n=== EXPERIMENTO 4.3 - AUTOCOMPLETADO ===\n";
    
    // Probar con wikipedia.txt
    cout << "\n--- TEXTO: wikipedia.txt ---\n";
    
    cout << "\n--- ESTRATEGIA RECIENTE ---\n";
    Experimentador exp_reciente(true);
    exp_reciente.experimentoAutocompletado("words.txt", "wikipedia.txt");
    
    cout << "\n--- ESTRATEGIA FRECUENTE ---\n";
    Experimentador exp_frecuente(false);
    exp_frecuente.experimentoAutocompletado("words.txt", "wikipedia.txt");
}

int main() {
    auto start_total = high_resolution_clock::now();
    
    cout << "========================================\n";
    cout << "      TAREA 2 - EXPERIMENTOS COMPLETOS\n";
    cout << "========================================\n";
    
    ejecutarPruebas();
    ejecutarExperimento1();
    ejecutarExperimento2(); 
    ejecutarExperimento3();
    
    auto end_total = high_resolution_clock::now();
    auto tiempo_total = duration_cast<seconds>(end_total - start_total);
    
    cout << "\n========================================\n";
    cout << "TIEMPO TOTAL EJECUCION: " << tiempo_total.count() << " segundos\n";
    cout << "========================================\n";
    
    return 0;
}