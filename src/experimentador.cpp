#include "experimentador.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <cmath>
#include <algorithm>
#include <iomanip>

using namespace std;
using namespace std::chrono;

vector<string> inserted_words;

Experimentador::Experimentador(bool es_reciente) {
    trie = new Trie();
    trie->setTipo(es_reciente);
}

Experimentador::~Experimentador() {
    delete trie;
}

void Experimentador::experimentoMemoria(const string& archivo_palabras) {
    cout << "=== EXPERIMENTO MEMORIA ===\n";
    cout << "Leyendo archivo: " << archivo_palabras << endl;
    
    ifstream archivo(archivo_palabras);
    if (!archivo.is_open()) {
        cout << "ERROR: No se pudo abrir " << archivo_palabras << endl;
        return;
    }
    
    string palabra;
    vector<int> puntos;
    
    // Puntos de medición: 2^0 hasta 2^17
    for (int i = 0; i <= 17; i++) {
        puntos.push_back(pow(2, i));
    }
    puntos.push_back(262144); // 2^18
    
    cout << "Palabras\tNodos\tCaracteres\tNodos/Caracter\n";
    
    int palabras_insertadas = 0;
    int caracteres_totales = 0;
    int next_punto = 0;
    
    while (getline(archivo, palabra) && palabras_insertadas <= 262144) {
        // Limpiar palabra
        palabra.erase(remove(palabra.begin(), palabra.end(), '\r'), palabra.end());
        palabra.erase(remove(palabra.begin(), palabra.end(), '\n'), palabra.end());
        
        if (!palabra.empty()) {
            trie->insert(palabra);
            palabras_insertadas++;
            caracteres_totales += palabra.length();
            
            if (next_punto < (int)puntos.size() && palabras_insertadas == puntos[next_punto]) {
                double ratio = (double)trie->getNodos() / caracteres_totales;
                cout << palabras_insertadas << "\t" 
                     << trie->getNodos() << "\t" 
                     << caracteres_totales << "\t"
                     << ratio << endl;
                next_punto++;
            }
        }
    }
    
    archivo.close();
    cout << "Total palabras insertadas: " << palabras_insertadas << endl;
}

void Experimentador::experimentoAutocompletado(const string& archivo_palabras, 
                                              const string& nombre_archivo_texto) {
    cout << "\n=== EXPERIMENTO AUTOCOMPLETADO ===\n";
    cout << "Diccionario: " << archivo_palabras << endl;
    cout << "Texto: " << nombre_archivo_texto << endl;
    
    // Primero cargar el diccionario
    ifstream archivo_dic(archivo_palabras);
    if (!archivo_dic.is_open()) {
        cout << "ERROR: No se pudo abrir " << archivo_palabras << endl;
        return;
    }
    
    string palabra;
    int palabras_diccionario = 0;
    
    cout << "Cargando diccionario...\n";
    while (getline(archivo_dic, palabra) && palabras_diccionario < 262144) {
        palabra.erase(remove(palabra.begin(), palabra.end(), '\r'), palabra.end());
        palabra.erase(remove(palabra.begin(), palabra.end(), '\n'), palabra.end());
        
        if (!palabra.empty()) {
            trie->insert(palabra);
            palabras_diccionario++;
        }
    }
    archivo_dic.close();
    cout << "Diccionario cargado: " << palabras_diccionario << " palabras\n";
    
    // Ahora procesar el texto
    ifstream archivo_texto(nombre_archivo_texto);
    if (!archivo_texto.is_open()) {
        cout << "ERROR: No se pudo abrir " << nombre_archivo_texto << endl;
        return;
    }
    
    vector<int> puntos;
    for (int i = 0; i <= 21; i++) {
        puntos.push_back(pow(2, i));
    }
    puntos.push_back(4194304); // 2^22
    
    cout << "\nProcesando texto...\n";
    cout << "Palabras\t%CaracteresAhorrados\n";
    
    int palabras_procesadas = 0;
    int total_caracteres = 0;
    int caracteres_escritos = 0;
    int next_punto = 0;
    
    while (archivo_texto >> palabra && palabras_procesadas < 4194304) {
        // Limpiar palabra
        palabra.erase(remove(palabra.begin(), palabra.end(), '\r'), palabra.end());
        palabra.erase(remove(palabra.begin(), palabra.end(), '\n'), palabra.end());
        // Remover puntuación
        palabra.erase(remove_if(palabra.begin(), palabra.end(), ::ispunct), palabra.end());
        
        if (!palabra.empty()) {
            int chars_escritos = simularEscritura(palabra);
            caracteres_escritos += chars_escritos;
            total_caracteres += palabra.length();
            palabras_procesadas++;
            
            if (next_punto < (int)puntos.size() && palabras_procesadas == puntos[next_punto]) {
                double porcentaje_ahorro = (1.0 - (double)caracteres_escritos / total_caracteres) * 100;
                cout << palabras_procesadas << "\t" << porcentaje_ahorro << "%" << endl;
                next_punto++;
            }
        }
    }
    
    archivo_texto.close();
    
    double ahorro_total = (1.0 - (double)caracteres_escritos / total_caracteres) * 100;
    cout << "\nRESUMEN FINAL:\n";
    cout << "Palabras procesadas: " << palabras_procesadas << endl;
    cout << "Caracteres totales: " << total_caracteres << endl;
    cout << "Caracteres escritos: " << caracteres_escritos << endl;
    cout << "Ahorro total: " << ahorro_total << "%\n";
}

void Experimentador::experimentoMemoriaYTiempo(const string& archivo_palabras) {
    cout << "\n=== EXPERIMENTO 4.2 - TIEMPO DE INSERCION ===\n";
    cout << "Archivo: " << archivo_palabras << endl;
    
    ifstream archivo(archivo_palabras);
    if (!archivo.is_open()) {
        cout << "ERROR: No se pudo abrir " << archivo_palabras << endl;
        return;
    }
    
    const int M = 16;
    const int N = 262144; // 2^18
    const int grupo_size = N / M;
    
    cout << "\nConfiguración:\n";
    cout << "N = " << N << " palabras\n";
    cout << "M = " << M << " grupos\n"; 
    cout << "Tamaño de grupo = " << grupo_size << " palabras\n";
    
    cout << "\nTabla 4.2 - Tiempo de Inserción por Grupo:\n";
    cout << "Grupo\tPalabras\tTiempo(ms)\tCaracteres\tTiempo/Caracter(ms)\n";
    cout << fixed << setprecision(6);
    
    string palabra;
    int palabras_insertadas = 0;
    int grupo_actual = 0;
    int caracteres_grupo = 0;
    
    // Reiniciar el trie para este experimento
    delete trie;
    trie = new Trie();
    trie->setTipo(true);
    
    auto start_grupo = high_resolution_clock::now();
    
    while (getline(archivo, palabra) && palabras_insertadas < N) {
        palabra.erase(remove(palabra.begin(), palabra.end(), '\r'), palabra.end());
        palabra.erase(remove(palabra.begin(), palabra.end(), '\n'), palabra.end());
        
        if (!palabra.empty()) {
            trie->insert(palabra);
            palabras_insertadas++;
            caracteres_grupo += palabra.length();
            
            // Cuando completamos un grupo
            if (palabras_insertadas % grupo_size == 0) {
                auto end_grupo = high_resolution_clock::now();
                auto tiempo_grupo = duration_cast<milliseconds>(end_grupo - start_grupo);
                double tiempo_por_caracter = (double)tiempo_grupo.count() / caracteres_grupo;
                
                cout << (grupo_actual + 1) << "\t"
                     << palabras_insertadas << "\t"
                     << tiempo_grupo.count() << "\t"
                     << caracteres_grupo << "\t"
                     << tiempo_por_caracter << endl;
                
                grupo_actual++;
                start_grupo = high_resolution_clock::now();
                caracteres_grupo = 0;
            }
        }
    }
    
    archivo.close();
    
    cout << "\nResumen Experimento 4.2:\n";
    cout << "Grupos procesados: " << grupo_actual << "/" << M << endl;
    cout << "Nodos totales en el trie: " << trie->getNodos() << endl;
}

int Experimentador::simularEscritura(const string& palabra) {
    Nodo* actual = trie->getRaiz();
    int caracteres_escritos = 0;
    string palabra_clean = palabra;
    
    // Convertir a minúsculas
    transform(palabra_clean.begin(), palabra_clean.end(), palabra_clean.begin(), ::tolower);
    
    for (size_t i = 0; i < palabra_clean.length(); i++) {
        char c = palabra_clean[i];
        Nodo* siguiente = trie->descend(actual, c);
        
        if (siguiente == nullptr) {
            return palabra_clean.length(); // Escribir toda la palabra
        }
        
        actual = siguiente;
        caracteres_escritos++;
        
        // Verificar autocompletado
        Nodo* sugerencia = trie->autocomplete(actual);
        if (sugerencia != nullptr && sugerencia->str != nullptr) {
            string palabra_sugerida = *(sugerencia->str);
            // Remover $
            if (!palabra_sugerida.empty() && palabra_sugerida.back() == '$') {
                palabra_sugerida.pop_back();
            }
            
            if (palabra_sugerida == palabra_clean) {
                trie->update_priority(sugerencia);
                return caracteres_escritos;
            }
        }
    }
    
    // Buscar nodo terminal para la palabra completa
    Nodo* terminal = trie->descend(actual, '$');
    if (terminal != nullptr && terminal->str != nullptr) {
        trie->update_priority(terminal);
    }
    
    return palabra_clean.length();
}