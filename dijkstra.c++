#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <chrono>
#include <unordered_map>
#include <unordered_set>

using namespace std;

const float INF = 1e9f; 

struct Aresta {
    int destino;
    float peso;
};

struct ElementoFila {
    float d;
    int u;
    bool operator>(const ElementoFila& o) const { return d > o.d; }
};

int main() {
    ifstream fin("../grafo_minas.bin", ios::binary);
    if (!fin.is_open()) {
        cerr << "ERRO: Arquivo 'grafo_minas.bin' nao encontrado!" << endl;
        return 1;
    }

    int num_arestas;
    fin.read((char*)&num_arestas, sizeof(int));
    
    // Primeiro passe: carregue grafo em adjacência original
    unordered_map<int, vector<pair<int, float>>> adj_original;
    unordered_set<int> todos_nos;
    
    cout << "Carregando " << num_arestas << " arestas..." << endl;
    
    int lidas = 0;
    for(int i = 0; i < num_arestas; i++) {
        int u, v;
        float d;
        if(!fin.read((char*)&u, sizeof(int))) break;
        fin.read((char*)&v, sizeof(int));
        fin.read((char*)&d, sizeof(float));
        
        adj_original[u].push_back({v, d});
        todos_nos.insert(u);
        todos_nos.insert(v);
        lidas++;
    }
    fin.close();
    cout << "Sucesso: " << lidas << " arestas carregadas." << endl;
    cout << "Total de nos: " << todos_nos.size() << endl;

    // Encontre nó inicial
    int inicio_original = -1;
    for (int node : todos_nos) {
        if (adj_original.find(node) != adj_original.end()) {
            inicio_original = node;
            break;
        }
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
    int próximo_idx = 0;
    
    for (int node : alcancaveis) {
        node_map[node] = próximo_idx++;
    }

    int max_no = node_map.size();
    vector<vector<Aresta>> adj(max_no);
    
    // Construa lista de adjacência com nós remapeados
    for (auto& [u, vizinhos] : adj_original) {
        if (alcancaveis.find(u) != alcancaveis.end()) {
            for (auto& [v, w] : vizinhos) {
                if (alcancaveis.find(v) != alcancaveis.end()) {
                    adj[node_map[u]].push_back({node_map[v], w});
                }
            }
        }
    }
    cout << "Sucesso: " << lidas << " arestas carregadas." << endl;

    int inicio = -1;
    for(int i = 0; i < max_no; i++) {
        if(!adj[i].empty()) {
            inicio = i;
            break;
        }
    }

    if(inicio == -1) {
        cerr << "ERRO: O grafo parece estar vazio!" << endl;
        return 1;
    }

    vector<float> dist(max_no, INF);
    dist[0] = 0;
    priority_queue<ElementoFila, vector<ElementoFila>, greater<ElementoFila>> pq;
    pq.push({0.0f, 0});

    cout << "Iniciando Dijkstra a partir do no " << inicio_original << " (indice 0)..." << endl;
    auto t1 = chrono::high_resolution_clock::now();

    // Contadores para estatísticas
    long long visitados = 0;
    long long relaxamentos = 0;
    long long decrease_key = 0;
    float dist_min = INF, dist_max = 0, dist_soma = 0;
    int dist_count = 0;
    
    while(!pq.empty()) {
        float d = pq.top().d;
        int u = pq.top().u;
        pq.pop();

        if(d > dist[u]) continue;
        visitados++;

        for(auto& edge : adj[u]) {
            float nova_dist = dist[u] + edge.peso;
            relaxamentos++;
            
            if(nova_dist < dist[edge.destino]) {
                dist[edge.destino] = nova_dist;
                pq.push({nova_dist, edge.destino});
                decrease_key++;
            }
        }
    }

    auto t2 = chrono::high_resolution_clock::now();
    chrono::duration<double> tempo = t2 - t1;
    
    // Calcule estatísticas de distâncias
    int nós_alcançáveis = 0;
    for(int i = 0; i < max_no; i++) {
        if(dist[i] < INF) {
            nós_alcançáveis++;
            dist_min = min(dist_min, dist[i]);
            dist_max = max(dist_max, dist[i]);
            dist_soma += dist[i];
            dist_count++;
        }
    }
    
    float dist_media = (dist_count > 0) ? dist_soma / dist_count : 0;
    
    // Validação: verificar propriedade de triangularidade (amostra)
    int erros_triangularidade = 0;
    int amostras_verificadas = 0;
    const int AMOSTRAS = min(10000, (int)lidas / 100);
    
    for(int i = 0; i < max_no && amostras_verificadas < AMOSTRAS; i++) {
        for(auto& edge : adj[i]) {
            if(dist[i] + edge.peso < dist[edge.destino] - 1e-6f) {
                erros_triangularidade++;
            }
            amostras_verificadas++;
        }
    }
    
    cout << "\n=== DIJKSTRA FINALIZADO ===" << endl;
    cout << "Tempo total: " << tempo.count() << " segundos." << endl;
    
    cout << "\n--- ESTATÍSTICAS DE EXECUÇÃO ---" << endl;
    cout << "Nós processados: " << visitados << endl;
    cout << "Relaxamentos totais: " << relaxamentos << endl;
    cout << "Operações decrease-key: " << decrease_key << endl;
    cout << "Taxa: " << (double)relaxamentos / tempo.count() / 1e6 << " M ops/s" << endl;
    
    cout << "\n--- COBERTURA ---" << endl;
    cout << "Nós alcançáveis: " << nós_alcançáveis << " / " << max_no << " (" 
         << (100.0 * nós_alcançáveis / max_no) << "%)" << endl;
    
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
        if (dist[i] < INF) {
            cout << "  no " << i << " -> " << dist[i] << " km" << endl;
            mostrados++;
        }
    }

    return 0;
}
