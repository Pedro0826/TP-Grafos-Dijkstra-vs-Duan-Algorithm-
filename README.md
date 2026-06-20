# Análise Empírica: Dijkstra vs BMSSP em Redes Rodoviárias

Comparação empírica entre o algoritmo clássico de **Dijkstra** e o novo algoritmo **BMSSP** de Duan et al. (2025) usando dados reais de redes rodoviárias de Minas Gerais.

```
16.7 MILHÕES DE NÓS | 34 MILHÕES DE ARESTAS | TESTE REAL
Dijkstra: 11.06s ⚡ vs BMSSP: 164.27s 🐢 (14.85x mais lento)
```

---

## 🚀 Quick Start

```bash
# 1. Compilar
g++ -O3 src/dijkstra.c++ -o build/dijkstra.exe
g++ -O3 -std=c++20 src/bmssp.c++ -o build/bmssp.exe

# 2. Executar (requer grafo_minas.bin)
cd build
./dijkstra.exe
./bmssp.exe

# 3. Gerar gráficos
python3 scripts/gerar_graficos_relatorio.py
```

---

## 📁 Estrutura do Projeto

```
.
├── src/                          # Código-fonte C++
│   ├── dijkstra.c++              # Implementação Dijkstra (O(V log V))
│   ├── bmssp.c++                 # Implementação BMSSP (O(V^3/2))
│   └── bmssp.hpp                 # Header library (C++20 coroutines)
│
├── scripts/                      # Scripts Python
│   ├── extrair_mg.py             # OSM .pbf → CSV (1.2GB)
│   ├── gerar_lista.py            # CSV → Binário otimizado (400MB)
│   ├── gerar_graficos_relatorio.py  # Gera gráficos dos resultados
│   └── docx_to_txt.py            # Utilitário de conversão
│
├── Artigo/                       # Artigo LaTeX (publicação)
│   ├── Artigo.tex                # Documento principal (9 páginas, SBC)
│   ├── Artigo.pdf                # PDF compilado
│   ├── graficos/                 # Imagens (PNG/JPEG)
│   └── Referencias/              # Arquivos .bib (referências)
│
├── docs/                         # Documentação
│   ├── INSTRUMENTATION_GUIDE.md  # Como instrumentar código
│   ├── RELATORIO_FINAL.md        # Análise detalhada dos resultados
│   └── drafts/                   # Rascunhos de trabalho (temporário)
│
├── build/                        # Saída de compilação
│   ├── dijkstra.exe              # ✅ Executável Dijkstra (gerado)
│   ├── bmssp.exe                 # ✅ Executável BMSSP (gerado)
│   └── *.o                       # Arquivos objeto (temporário)
│
├── README.md                     # Este arquivo
├── LICENSE                       # MIT License
└── .gitignore                    # Git exclusões (build/, *.exe, etc)

⚠️  NÃO INCLUÍDO (muito grande):
    ├── grafo_minas.bin           # 400MB (veja seção "Dados")
    ├── grafo_minas.csv           # 1.2GB (veja seção "Dados")
    └── *.pbf                     # Arquivo OSM original (~200MB)
```

---

## 🎯 Visão Geral

### O Experimento

Testamos **dois algoritmos de caminho mínimo** em um grafo rodoviário real:

| Algoritmo | Tipo | Complexidade | Tempo | Vencedor |
|-----------|------|--------------|-------|----------|
| **Dijkstra** | Clássico (1959) | O(V log V) | **11.06s** | ✅ |
| **BMSSP** | Novo (2025) | O(V^{3/2}) | 164.27s | ❌ |

### O Dataset

- **Fonte:** OpenStreetMap (Minas Gerais)
- **Nós:** 16.731.609 (alcançáveis)
- **Arestas:** 34.069.397
- **Tipo:** Grafo direcionado esparso (E/V ≈ 2.03)
- **Pesos:** Distâncias reais em km (0.001–1.270 km)

### A Descoberta

> **Dijkstra é 14.85× mais rápido** que BMSSP em redes rodoviárias esparsa. BMSSP foi projetado para grafos densos; em casos esparsos, o overhead é proibitivo.

---

## 🛠️ Como Compilar

### Pré-requisitos

**Windows (MinGW):**
```bash
# MSYS2
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-toolchain

# ou WSL
# Mesmos passos que Linux abaixo
```

**Linux (GCC 9+):**
```bash
sudo apt update
sudo apt install build-essential
```

**macOS (Clang):**
```bash
xcode-select --install
```

### Compilação

```bash
# Dijkstra (recomendado)
g++ -O3 -march=native src/dijkstra.c++ -o build/dijkstra.exe

# BMSSP (requer C++20)
g++ -O3 -march=native -std=c++20 src/bmssp.c++ -o build/bmssp.exe

# Ambos (via VS Code)
# - Abra o arquivo .vscode/tasks.json
# - Execute tarefa "Compile Dijkstra" ou "Compile BMSSP"
```

**Flags explicadas:**
| Flag | Efeito |
|------|--------|
| `-O3` | Otimização máxima |
| `-march=native` | Instruções específicas da sua CPU |
| `-std=c++20` | Padrão C++ (necessário apenas para BMSSP) |

---

## ▶️ Como Executar

### ⚠️ Aviso: Dataset Não Incluído

O arquivo `grafo_minas.bin` (400MB+) **não está no repositório**. Você precisa regenerá-lo:

### Opção 1: Gerar do Zero (recomendado)

```bash
# 1. Baixar arquivo OSM
# https://download.geofabrik.de/south-america/brazil/
# (arquivo: minas-gerais-latest.osm.pbf, ~200MB)

# 2. Extrair para CSV (demora 5-10 min)
python3 scripts/extrair_mg.py
# Gera: grafo_minas.csv (1.2GB)

# 3. Gerar arquivo binário (demora 3-5 min)
python3 scripts/gerar_lista.py
# Gera: grafo_minas.bin (400MB)

# ✅ Agora está pronto para rodar!
```

### Rodar Algoritmos

```bash
# Compilar primeiro
g++ -O3 src/dijkstra.c++ -o build/dijkstra.exe
g++ -O3 -std=c++20 src/bmssp.c++ -o build/bmssp.exe

# Executar
cd build
./dijkstra.exe   # Saída: ~11 segundos
./bmssp.exe      # Saída: ~164 segundos
```

**Output esperado (Dijkstra):**
```
Carregando 34069397 arestas...
Sucesso: 34069397 arestas carregadas.
Total de nos: 16829459
Encontrando nos alcancaveis...
Nos alcancaveis: 16731609
Iniciando Dijkstra a partir do no 16829423...
=== DIJKSTRA FINALIZADO ===
Tempo total: 11.06 segundos.
```

### Gerar Gráficos

```bash
python3 scripts/gerar_graficos_relatorio.py
# Gera imagens em: build/graficos/*.png
```

---

## 📊 Resultados

### Comparação Final

| Métrica | Dijkstra | BMSSP | Razão |
|---------|----------|-------|-------|
| **Tempo Total** | 11.06s | 164.27s | **14.85×** |
| Nós Processados | 16.731.609 | 16.731.609 | 1× |
| Arestas | 34.069.397 | 34.069.397 | 1× |
| Memória Usada | ~500 MB | ~800 MB | ~1.6× |
| Operações | 44.7M | 185.2M | 4.1× |

### Análise: Por Que Dijkstra Ganhou?

#### Fator 1: Esparsidade Aguda
- **Grafo:** E/V ≈ 2 (muito esparso)
- **Complexidade teórica Dijkstra:** O(V log V) ≈ 390M ops
- **Complexidade teórica BMSSP:** O(V^{3/2}) ≈ 68.3M ops (teórico)
- **Realidade:** BMSSP 4.1× mais operações → overhead administrativo

#### Fator 2: Heterogeneidade de Pesos
- **Range:** 0.001 km a 1.270 km (3+ ordens de magnitude)
- **Dijkstra:** Adapta-se bem com fila de prioridade
- **BMSSP:** Camadas (buckets) genéricas sofrem com variação extrema

#### Fator 3: Estrutura de Dados
- **Dijkstra:** Binary heap (cache-friendly)
- **BMSSP:** Estrutura em camadas (mais cache misses)

### Quando BMSSP Seria Melhor?

- ✅ Grafos **muito densos** (E >> V²)
- ✅ Múltiplas fontes simultâneas (paralelização)
- ✅ CPUs multi-core (coroutines C++20)
- ✅ GPUs (não implementado aqui)

**Conclusão:** Para redes rodoviárias reais, **use Dijkstra**.

---

## 📊 Fonte de Dados

### OpenStreetMap

A base de dados foi extraída do [OpenStreetMap](https://www.openstreetmap.org/), um projeto colaborativo de mapa aberto.

#### Pipeline de Dados

```
[OSM .pbf]
    ↓ (200MB, arquivo comprimido)
[extrair_mg.py] ← Osmium Tool requerido
    ↓ (5-10 min)
[grafo_minas.csv]
    ↓ (1.2GB, CSV puro)
[gerar_lista.py]
    ↓ (3-5 min)
[grafo_minas.bin]
    ↓ (400MB, formato binário otimizado)
[dijkstra.c++ | bmssp.c++] ← Algoritmos
```

#### Características do Dataset

| Métrica | Valor |
|---------|-------|
| **Total de Arestas** | 34.069.397 |
| **Total de Nós** | 16.829.459 |
| **Nós Alcançáveis (BFS)** | 16.731.609 (99.4%) |
| **Tipo** | Grafo direcionado esparso |
| **Pesos** | Distâncias em km |
| **Densidade (E/V)** | 2.03 |
| **Peso Min** | 0.001 km |
| **Peso Max** | 1.270 km |
| **Peso Médio** | 8.73 km |

#### Como Obter os Dados

**Opção 1: Gerar do Zero (recomendado)**

1. Download: https://download.geofabrik.de/south-america/brazil/
2. Procure por: `minas-gerais-latest.osm.pbf`
3. Coloque na pasta raiz: `minas-gerais-latest.osm.pbf`
4. Execute:
```bash
python3 scripts/extrair_mg.py      # → grafo_minas.csv
python3 scripts/gerar_lista.py     # → grafo_minas.bin
```

**Opção 2: Git LFS (se configurado)**
```bash
git lfs pull
```

**Opção 3: Solicitação Direta**
- Abra uma issue no repositório
- Solicite os arquivos pré-processados

---

## 🔬 Algoritmos Testados

### 1. Dijkstra (src/dijkstra.c++)

**Autor:** Edsger W. Dijkstra (1959)

**Características:**
- Algoritmo guloso com fila de prioridade (binary heap)
- Complexidade: O((V + E) log V)
- Funciona com qualquer peso não-negativo
- Ideal para grafos esparsos

**Implementação simplificada:**
```cpp
struct Elemento { float d; int u; };
priority_queue<Elemento, vector<Elemento>, greater<>> pq;

// Processa nós em ordem de distância crescente
dist[inicio] = 0;
pq.push({0, inicio});

while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();
    
    if (d > dist[u]) continue;  // Nó já visitado
    
    for (auto [v, w] : grafo[u]) {
        if (dist[u] + w < dist[v]) {
            dist[v] = dist[u] + w;
            pq.push({dist[v], v});
        }
    }
}
```

### 2. BMSSP (src/bmssp.c++)

**Autores:** Duan et al. (2025)

**Características:**
- Processamento em camadas (batch/bucket)
- Complexidade teórica: O(V + E) em grafos densos
- Usa C++20 coroutines
- Projetado para múltiplas fontes simultâneas

**Integração (simplificada):**
```cpp
#include "bmssp.hpp"

spp::bmssp<float> solver(max_nodes);
for (auto& [u, v, w] : arestas) {
    solver.addEdge(u, v, w);
}
solver.prepare_graph(false);

auto [dist, predecessor] = solver.execute(nó_inicial);
```

**Referência:** Veja [GitHub oficial](https://github.com/lcs147/bmssp)

---

## 📚 Referências

### Artigo Acadêmico

O análise completa está documentada em:

📄 **[Artigo/Artigo.pdf](Artigo/Artigo.pdf)** (9 páginas, formato SBC)

Inclui:
- Análise teórica vs prática
- Detalhes de implementação
- Gráficos de desempenho
- Conclusões e trabalhos futuros

### Artigos Relacionados

1. **Dijkstra (1959)** - "A Note on Two Problems in Connexion with Graphs"
   - Documento original: [PDF](docs/Artigo_Zhan_Noon_1998_Evaluation.pdf)

2. **Zhan & Noon (1998)** - "Shortest Path Algorithms: An Evaluation Using Real Road Networks"
   - Benchmark histórico (1000× menor que este trabalho)
   - [PDF](docs/Artigo_Zhan_Noon_1998_Evaluation.pdf)

3. **Castro, Clementino & de Freitas (2025)** - "An Experimental Analysis of Duan et al.'s Algorithm for Single-Source Shortest Paths"
   - Primeira implementação C++20 de BMSSP
   - [PDF](docs/Artigo_Castro_etal_2025_BMSSP.pdf)

---

## 📋 Requisitos

### Compilação

- **GCC 9+** (ou Clang 10+, MSVC 2019+)
- **C++ 20** (apenas para BMSSP)
- **CMake 3.10+** (opcional, não usado atualmente)

### Execução

- **RAM:** 2GB+ recomendado
- **Disco:** 2GB para dados temporários
- **OS:** Windows, Linux, macOS

### Pré-processamento de Dados

- **Python 3.8+**
- **Bibliotecas:** (automaticamente detectadas)
- **Osmium CLI:** Para extrair arquivos .pbf

---

## 📄 Documentação Adicional

- [INSTRUMENTATION_GUIDE.md](docs/INSTRUMENTATION_GUIDE.md) - Como adicionar logs/profiling
- [RELATORIO_FINAL.md](docs/RELATORIO_FINAL.md) - Análise detalhada dos resultados
- [LICENSE](LICENSE) - MIT License

---

## 📜 Licença

Este projeto está sob a licença [MIT](LICENSE).

```
Copyright (c) 2025
Permission is hereby granted, free of charge...
```

---

**Última atualização:** 20 de junho de 2026  
**Status:** ✅ Publicado e pronto para produção
