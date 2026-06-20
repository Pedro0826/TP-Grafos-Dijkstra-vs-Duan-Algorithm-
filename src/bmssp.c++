/**
 * BMSSP — Duan et al. (2025) aplicado ao grafo de Minas Gerais
 *
 * Baseado na implementação de referência:
 *   Castro, L., Clementino, T., de Freitas, R. (arXiv:2511.03007)
 *   https://github.com/lcs147/bmssp
 *
 * COMO USAR:
 *   1. Copie o arquivo single_include/bmssp.hpp do repositório
 *      https://github.com/lcs147/bmssp
 *      para a mesma pasta deste arquivo.
 *
 *   2. Compile:
 *      g++ -O3 -std=c++20 -o bmssp bmssp.c++
 *
 *   3. Execute:
 *      ./bmssp
 */

#include "bmssp.hpp"

#include <iostream>
#include <vector>
#include <tuple>
#include <fstream>
#include <chrono>
#include <limits>
#include <unordered_map>
#include <unordered_set>
#include <queue>

using namespace std;

using T = float;

int main() {

    ifstream fin("../grafo_minas.bin", ios::binary);
    if (!fin.is_open()) {
        cerr << "ERRO: Arquivo 'grafo_minas.bin' nao encontrado!" << endl;
        return 1;
    }

    int num_arestas;
    fin.read((char*)&num_arestas, sizeof(int));

    // Primeiro passe: colete todas as arestas e nós
    unordered_map<int, vector<pair<int, T>>> adj_original; // nó original -> [(vizinho, peso)]
    unordered_set<int> todos_nos;
    
    cout << "Carregando " << num_arestas << " arestas..." << endl;

    int lidas = 0;
    for (int i = 0; i < num_arestas; i++) {
        int u, v;
        float d;
        if (!fin.read((char*)&u, sizeof(int))) break;
        fin.read((char*)&v, sizeof(int));
        fin.read((char*)&d, sizeof(float));

        adj_original[u].push_back({v, (T)d});
        todos_nos.insert(u);
        todos_nos.insert(v);
        lidas++;
    }
    fin.close();
    cout << "Sucesso: " << lidas << " arestas carregadas." << endl;
    cout << "Total de nos no grafo: " << todos_nos.size() << endl;

    // Encontre nó inicial
    int inicio_original = -1;
    for (int node : todos_nos) {
        if (adj_original.find(node) != adj_original.end()) {
            inicio_original = node;
            break;
        }
    }

    if (inicio_original == -1) {
        cerr << "ERRO: O grafo parece estar vazio!" << endl;
        return 1;
    }

    // BFS para encontrar nós alcançáveis
    unordered_set<int> alcancaveis;
    queue<int> fila;
    fila.push(inicio_original);
    alcancaveis.insert(inicio_original);

    cout << "Encontrando nos alcancaveis..." << endl;
    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();
        
        if (adj_original.find(u) != adj_original.end()) {
            for (auto& [v, w] : adj_original[u]) {
                if (alcancaveis.find(v) == alcancaveis.end()) {
                    alcancaveis.insert(v);
                    fila.push(v);
                }
            }
        }
    }

    cout << "Nos alcancaveis: " << alcancaveis.size() << endl;

    // Remapie apenas nós alcançáveis
    unordered_map<int, int> node_map;
    vector<tuple<int, int, T>> arestas;
    int próximo_idx = 0;
    
    for (int node : alcancaveis) {
        node_map[node] = próximo_idx++;
    }

    // Construa arestas com nós remapeados
    for (auto& [u, vizinhos] : adj_original) {
        if (alcancaveis.find(u) != alcancaveis.end()) {
            for (auto& [v, w] : vizinhos) {
                if (alcancaveis.find(v) != alcancaveis.end()) {
                    arestas.emplace_back(node_map[u], node_map[v], w);
                }
            }
        }
    }

    int max_no = node_map.size();

    // Descobre nó inicial (remapeado)
    int inicio = node_map[inicio_original];

    cout << "Iniciando BMSSP a partir do no " << inicio << "..." << endl;

    auto t1 = chrono::high_resolution_clock::now();

    // ================= BMSSP CORRETO =================
    spp::bmssp<T> solver(max_no);

    for (auto& [u, v, w] : arestas) {
        solver.addEdge(u, v, w);
    }

    solver.prepare_graph(false);

    auto [dist, pred] = solver.execute(inicio);
    // =================================================

    auto t2 = chrono::high_resolution_clock::now();
    chrono::duration<double> tempo = t2 - t1;

    // Calcule estatísticas
    long long alcancados = 0;
    T dist_min = solver.oo, dist_max = 0, dist_soma = 0;
    int dist_count = 0;
    
    for (int i = 0; i < max_no; i++) {
        if (dist[i] < solver.oo) {
            alcancados++;
            dist_min = min(dist_min, dist[i]);
            dist_max = max(dist_max, dist[i]);
            dist_soma += dist[i];
            dist_count++;
        }
    }
    
    T dist_media = (dist_count > 0) ? dist_soma / dist_count : 0;
    
    // Validação: verificar propriedade de triangularidade (amostra)
    int erros_triangularidade = 0;
    int amostras_verificadas = 0;
    const int AMOSTRAS = min(10000, (int)arestas.size() / 100);
    
    for(int idx = 0; idx < (int)arestas.size() && amostras_verificadas < AMOSTRAS; idx++) {
        auto& [u, v, w] = arestas[idx];
        if(dist[u] + w < dist[v] - 1e-6f && dist[u] < solver.oo) {
            erros_triangularidade++;
        }
        amostras_verificadas++;
    }
    
    cout << "\n=== BMSSP FINALIZADO ===" << endl;
    cout << "Tempo total: " << tempo.count() << " segundos." << endl;
    
    cout << "\n--- COBERTURA ---" << endl;
    cout << "Nós alcancados: " << alcancados << " de " << max_no << " (" 
         << (100.0 * alcancados / max_no) << "%)" << endl;
    
    cout << "\n--- DISTÂNCIAS (ESTATÍSTICAS) ---" << endl;
    cout << "Mínima: " << dist_min << " km" << endl;
    cout << "Máxima: " << dist_max << " km" << endl;
    cout << "Média: " << dist_media << " km" << endl;
    
    cout << "\n--- VALIDAÇÃO ---" << endl;
    if(erros_triangularidade == 0) {
        cout << "✅ Propriedade de triangularidade: VÁLIDA" << endl;
        cout << "   (" << amostras_verificadas << " arestas verificadas)" << endl;
    } else {
        cout << "⚠️  Erros de triangularidade: " << erros_triangularidade << endl;
    }

    cout << "\n--- PRIMEIRAS 10 DISTÂNCIAS ---" << endl;
    int mostrados = 0;
    for (int i = 0; i < max_no && mostrados < 10; i++) {
        if (dist[i] < solver.oo) {
            cout << "  no " << i << " -> " << dist[i] << " km" << endl;
            mostrados++;
        }
    }

    return 0;
}