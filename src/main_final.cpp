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
    
    auto start_wiki_reciente = high_resolution_clock::now();
    cout << "\n--- ESTRATEGIA RECIENTE ---\n";
    Experimentador exp_reciente(true);
    exp_reciente.experimentoAutocompletado("words.txt", "wikipedia.txt");
    auto end_wiki_reciente = high_resolution_clock::now();
    auto tiempo_wiki_reciente = duration_cast<milliseconds>(end_wiki_reciente - start_wiki_reciente);
    
    auto start_wiki_frecuente = high_resolution_clock::now();
    cout << "\n--- ESTRATEGIA FRECUENTE ---\n";
    Experimentador exp_frecuente(false);
    exp_frecuente.experimentoAutocompletado("words.txt", "wikipedia.txt");
    auto end_wiki_frecuente = high_resolution_clock::now();
    auto tiempo_wiki_frecuente = duration_cast<milliseconds>(end_wiki_frecuente - start_wiki_frecuente);
    
    cout << "\n=== RESUMEN TIEMPOS WIKIPEDIA ===\n";
    cout << "Reciente: " << tiempo_wiki_reciente.count() << " ms\n";
    cout << "Frecuente: " << tiempo_wiki_frecuente.count() << " ms\n";
}

// Hacer lo mismo para ejecutarExperimento31() y ejecutarExperimento32()

void ejecutarExperimento31() {
    cout << "\n=== EXPERIMENTO 4.3 - AUTOCOMPLETADO ===\n";
    
    // Probar con random.txt
    cout << "\n--- TEXTO: random.txt ---\n";
    
    auto start_random_reciente = high_resolution_clock::now();
    cout << "\n--- ESTRATEGIA RECIENTE ---\n";
    Experimentador exp_reciente(true);
    exp_reciente.experimentoAutocompletado("words.txt", "random.txt");
    auto end_random_reciente = high_resolution_clock::now();
    auto tiempo_random_reciente = duration_cast<milliseconds>(end_random_reciente - start_random_reciente);
    
    auto start_random_frecuente = high_resolution_clock::now();
    cout << "\n--- ESTRATEGIA FRECUENTE ---\n";
    Experimentador exp_frecuente(false);
    exp_frecuente.experimentoAutocompletado("words.txt", "random.txt");
    auto end_random_frecuente = high_resolution_clock::now();
    auto tiempo_random_frecuente = duration_cast<milliseconds>(end_random_frecuente - start_random_frecuente);
    
    cout << "\n=== RESUMEN TIEMPOS RANDOM ===\n";
    cout << "Reciente: " << tiempo_random_reciente.count() << " ms\n";
    cout << "Frecuente: " << tiempo_random_frecuente.count() << " ms\n";
}

void ejecutarExperimento32() {
    cout << "\n=== EXPERIMENTO 4.3 - AUTOCOMPLETADO ===\n";
    
    // Probar con random_with_distribution.txt
    cout << "\n--- TEXTO: random_with_distribution.txt ---\n";
    
    auto start_dist_reciente = high_resolution_clock::now();
    cout << "\n--- ESTRATEGIA RECIENTE ---\n";
    Experimentador exp_reciente(true);
    exp_reciente.experimentoAutocompletado("words.txt", "random_with_distribution.txt");
    auto end_dist_reciente = high_resolution_clock::now();
    auto tiempo_dist_reciente = duration_cast<milliseconds>(end_dist_reciente - start_dist_reciente);
    
    auto start_dist_frecuente = high_resolution_clock::now();
    cout << "\n--- ESTRATEGIA FRECUENTE ---\n";
    Experimentador exp_frecuente(false);
    exp_frecuente.experimentoAutocompletado("words.txt", "random_with_distribution.txt");
    auto end_dist_frecuente = high_resolution_clock::now();
    auto tiempo_dist_frecuente = duration_cast<milliseconds>(end_dist_frecuente - start_dist_frecuente);
    
    cout << "\n=== RESUMEN TIEMPOS RANDOM WITH DISTRIBUTION ===\n";
    cout << "Reciente: " << tiempo_dist_reciente.count() << " ms\n";
    cout << "Frecuente: " << tiempo_dist_frecuente.count() << " ms\n";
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
    ejecutarExperimento31();
    ejecutarExperimento32();
    
    auto end_total = high_resolution_clock::now();
    auto tiempo_total = duration_cast<seconds>(end_total - start_total);
    
    cout << "\n========================================\n";
    cout << "TIEMPO TOTAL EJECUCION: " << tiempo_total.count() << " segundos\n";
    cout << "========================================\n";
    
    return 0;
}