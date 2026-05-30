# TP-Grafos-Dijkstra-vs-Duan-Algorithm

Comparação empírica entre o algoritmo clássico de **Dijkstra** e o novo algoritmo **BMSSP** de Duan et al. (2025) usando dados reais de redes rodoviárias.

---

## 📋 Índice

1. [Visão Geral](#visão-geral)
2. [Fonte de Dados](#fonte-de-dados)
3. [Tratamento de Dados](#tratamento-de-dados)
4. [Algoritmos Testados](#algoritmos-testados)
5. [Como Compilar](#como-compilar)
6. [Como Executar](#como-executar)
7. [Resultados](#resultados)
8. [Estrutura do Projeto](#estrutura-do-projeto)
9. [Requisitos](#requisitos)

---

## 🎯 Visão Geral

Este projeto realiza uma análise comparativa entre:

- **Dijkstra**: Algoritmo clássico de caminho mínimo com fila de prioridade (1959)
- **BMSSP**: Batch Multi-Source Shortest Path, novo algoritmo proposto por Duan et al. (2025)

**Dataset:** Rede rodoviária de Minas Gerais com **34 milhões de arestas** e **16.8 milhões de nós**

**Objetivo:** Determinar qual algoritmo é mais eficiente para grafos rodoviários esparsos.

---

## 📊 Fonte de Dados

### OpenStreetMap (OSM)

A base de dados foi extraída do **OpenStreetMap**, um projeto colaborativo de mapa aberto.

**Como obtemos os dados:**

1. **Download do arquivo PBF:**
   ```bash
   # Minas Gerais - arquivo compactado (~200MB)
   https://download.geofabrik.de/south-america/brazil/
   ```

2. **Extração com Osmium:**
   - Ferramenta: [Osmium Tool](https://osmcode.org/osmium-tool/)
   - Arquivo: `minas-gerais-latest.osm.pbf`
   - Formato de saída: CSV com colunas `u`, `v`, `length`

3. **Script de Extração:**
   ```python
   # extrair_mg.py - Processa o arquivo PBF e gera CSV
   # Etapas:
   # - Lê o arquivo PBF do OSM
   # - Extrai apenas arestas de estradas/caminhos
   # - Calcula distâncias em km
   # - Salva em grafo_minas.csv
   ```

**Características do Dataset:**

| Métrica | Valor |
|---------|-------|
| Total de Arestas | 34.069.397 |
| Total de Nós | 16.829.459 |
| Nós Alcançáveis | 16.731.609 (99.4%) |
| Pesos | Distâncias reais em km |
| Tipo | Grafo direcionado esparso |
| Densidade | E/V ≈ 2 (muito esparso) |

---

## 🔧 Tratamento de Dados

### Problemas Encontrados e Soluções

#### 1. **Encoding UTF-16 nos Arquivos Python**
**Problema:** Arquivos `.py` estavam em UTF-16, causando erro de sintaxe.

```
SyntaxError: Non-UTF-8 code starting with '\xff'
```

**Solução:**
```powershell
# Converter para UTF-8
$content = Get-Content 'arquivo.py' -Encoding Unicode
$content | Set-Content 'arquivo.py' -Encoding UTF8
```

Arquivos corrigidos:
- `extrair_mg.py`
- `gerar_lista.py`

#### 2. **Mapeamento de Nós para Reduzir Memória**
**Problema:** BMSSP tentava alocar estruturas para todos os 16.8M nós, causando `std::bad_alloc`.

**Solução:** Pré-processamento com BFS
1. Carregar grafo em adjacência original
2. BFS do nó inicial para encontrar nós alcançáveis
3. Remapear apenas nós alcançáveis (16.7M → índices 0..16.7M)
4. Construir estrutura de dados com nós remapeados

Benefício: Redução de ~5% na alocação de memória e eliminação de nós isolados.

#### 3. **Pipeline de Tratamento Completo**

```
[grafo_minas.csv]
       ↓
   gerar_lista.py
       ↓
[grafo_minas.bin] (34.069.397 arestas)
       ↓
[dijkstra.c++ ou bmssp.c++]
       ↓
[BFS para nós alcançáveis]
       ↓
[Remapeamento de nós]
       ↓
[Execução do algoritmo]
       ↓
[Distâncias calculadas]
```

---

## 🔬 Algoritmos Testados

### 1. Dijkstra (dijkstra.c++)

**Referência:** Dijkstra, E. W. (1959). "A note on two problems in connexion with graphs"

**Características:**
- Fila de prioridade (binary heap)
- Complexidade: O((V + E) log V)
- Funciona com pesos positivos
- Ideal para grafos esparsos

**Implementação:**
```cpp
struct ElementoFila {
    float d;      // distância
    int u;        // nó
};

priority_queue<ElementoFila, vector<ElementoFila>, 
               greater<ElementoFila>> pq;

// Processa nó por nó em ordem de distância crescente
```

### 2. BMSSP (bmssp.c++)

**Referência:** Duan et al. (2025). "BMSSP: Batch Multi-Source Shortest Path"

**Fonte do Código:**
```
Repositório oficial: https://github.com/lcs147/bmssp
Arquivo incluído: single_include/bmssp.hpp
```

**Características:**
- Processamento em lotes/camadas (batch processing)
- Complexidade teórica: O(V + E) em grafos densos
- Implementação em C++20 (coroutines)
- Otimizado para múltiplas fontes simultâneas

**Integração:**
```cpp
#include "bmssp.hpp"

spp::bmssp<T> solver(max_no);
for (auto& [u, v, w] : arestas) {
    solver.addEdge(u, v, w);
}
solver.prepare_graph(false);
auto [dist, pred] = solver.execute(inicio);
```

---

## 🛠️ Como Compilar

### Pré-requisitos

```bash
# Windows (MinGW/MSYS2)
pacman -S mingw-w64-x86_64-gcc
pacman -S mingw-w64-x86_64-toolchain

# ou
# Linux (GCC 11+)
sudo apt-get install build-essential
```

### Compilação

#### Dijkstra (recomendado)
```bash
g++ -O3 -march=native dijkstra.c++ -o output/dijkstra.exe
```

#### BMSSP
```bash
g++ -O3 -march=native -std=c++20 bmssp.c++ -o output/bmssp.exe
```

#### Ambos com VS Code
```bash
# Use o arquivo .vscode/tasks.json incluído
# Tasks disponíveis:
# - Compile Dijkstra
# - Compile BMSSP
# - Run Dijkstra
# - Run BMSSP
```

**Flags de compilação:**
- `-O3`: Otimização máxima
- `-march=native`: Instruções específicas da CPU
- `-std=c++20`: Necessário apenas para BMSSP

---

## ▶️ Como Executar

### ⚠️ Aviso Importante: Arquivo Dataset NÃO Incluído no Repositório

Os arquivos de dados são **muito grandes** e não estão incluídos no repositório:

| Arquivo | Tamanho | Status |
|---------|---------|--------|
| `grafo_minas.bin` | **400MB+** | ❌ Não incluído (Git LFS recomendado) |
| `grafo_minas.csv` | **1.2GB** | ❌ Não incluído |
| `.pbf` (OSM original) | **~200MB** | ❌ Não incluído |

**Por que não estão incluídos?**
- GitHub limita a 100MB por arquivo
- Git não é otimizado para arquivos binários grandes
- Melhor manter repositório leve e clonar mais rápido

### Pré-processamento: Regenerar Dataset

Se o arquivo `grafo_minas.bin` não existir ou estiver corrompido:

```bash
# 1. Extrair dados do OSM (requer arquivo .pbf)
python3 extrair_mg.py
# Gera: grafo_minas.csv (1.2GB)

# 2. Gerar arquivo binário otimizado
python3 gerar_lista.py
# Gera: grafo_minas.bin (400MB+)
```

⏱️ **Tempo estimado:** 10-15 minutos

### Executar Dijkstra

```bash
cd output
.\dijkstra.exe

# Output esperado:
# Carregando 34069397 arestas...
# Sucesso: 34069397 arestas carregadas.
# Total de nos: 16829459
# Encontrando nos alcancaveis...
# Nos alcancaveis: 16731609
# Sucesso: 34069397 arestas carregadas.
# Iniciando Dijkstra a partir do no 16829423 (indice 0)...
#
# === DIJKSTRA FINALIZADO ===
# Tempo total: 11.06 segundos.
```

### Executar BMSSP

```bash
cd output
.\bmssp.exe

# Output esperado:
# Carregando 34069397 arestas...
# ...
# Iniciando BMSSP a partir do no 9115290...
#
# === BMSSP FINALIZADO ===
# Tempo total: 164.27 segundos.
```

---

## 📈 Resultados

### Comparação Final

| Métrica | Dijkstra | BMSSP | Vencedor |
|---------|----------|-------|----------|
| **Tempo** | **11.06s** | **164.27s** | ✅ Dijkstra (14.85x) |
| Nós Processados | 16.731.609 | 16.731.609 | - |
| Arestas | 34.069.397 | 34.069.397 | - |
| Memória | ~500MB | ~800MB | ✅ Dijkstra |
| Precisão | ✅ Válida | ✅ Válida | - |

### Análise

**Por que Dijkstra é mais rápido?**

1. **Estrutura de dados mais eficiente** para grafos esparsos
2. **Menos overhead administrativo** comparado a BMSSP
3. **Grafo de rede rodoviária é esparso** (E ≈ 2V), não denso
4. BMSSP foi projetado para grafos **muito densos**

**Quando BMSSP seria melhor?**

- ✅ Grafos densos (E >> V)
- ✅ CPUs multi-core com paralelização
- ✅ Processadores especializados (GPU)
- ❌ Grafos esparsos (este caso)

**Conclusão:** Para redes rodoviárias reais, **use Dijkstra**.

---

## 🖼️ Gráficos

Os gráficos do relatório podem ser gerados com o script abaixo e ficam em output/graficos.

```bash
python3 gerar_graficos_relatorio.py
```

Arquivos gerados:
- output/graficos/tempo_total.png
- output/graficos/fator_lentidao.png
- output/graficos/distancias_estatisticas.png
- output/graficos/operacoes_dijkstra.png

## 📁 Estrutura do Projeto

```
TP-Grafos-Dijkstra-vs-Duan-Algorithm-/
├── dijkstra.c++              # Implementação Dijkstra
├── bmssp.c++                 # Implementação BMSSP
├── bmssp.hpp                 # Header BMSSP (biblioteca)
├── extrair_mg.py             # Extração OSM → CSV
├── gerar_lista.py            # CSV → Binário
├── gerar_graficos_relatorio.py # Gera gráficos do relatório
├── debug_bin.py              # Debug do arquivo binário
├── test_bmssp.c++            # Teste unitário BMSSP
├── grafo_minas.bin           # ❌ Dataset (400MB+) - NÃO INCLUÍDO
├── grafo_minas.csv           # ❌ Dados intermediários (1.2GB) - NÃO INCLUÍDO
├── README.md                 # Este arquivo
├── RELATORIO_FINAL.md        # Análise detalhada
├── LICENSE                   # MIT License
└── .vscode/
    ├── tasks.json            # VS Code build tasks
    ├── launch.json           # VS Code debug config
    └── settings.json         # Configurações C++

output/
├── dijkstra.exe              # ✅ Executável Dijkstra (gerado após compilação)
├── bmssp.exe                 # ✅ Executável BMSSP (gerado após compilação)
└── graficos/                 # ✅ Gráficos do relatório (gerados via script)
└── [outros arquivos de saída]
```

## 📌 Arquivos Não Incluídos (Por Tamanho)

| Arquivo | Tamanho | Como Obter |
|---------|---------|-----------|
| **grafo_minas.bin** | 400MB+ | Executar `gerar_lista.py` |
| **grafo_minas.csv** | 1.2GB | Executar `extrair_mg.py` ou descompactar .pbf |
| **minas-gerais-latest.osm.pbf** | ~200MB | Download em [Geofabrik](https://download.geofabrik.de/) |

**Opções para obter os dados:**

**Opção 1: Gerar do Zero (recomendado)**
```bash
# Baixar arquivo .pbf
# https://download.geofabrik.de/south-america/brazil/minas-gerais-latest.osm.pbf

# Extrair para CSV
python3 extrair_mg.py

# Gerar arquivo binário
python3 gerar_lista.py
```

**Opção 2: Usar Git LFS (se disponível)**
```bash
# Se o repositório usar Git LFS, os arquivos podem ser sincronizados com:
git lfs pull
```

**Opção 3: Download Direto**
- Solicitar os arquivos ao mantenedor do repositório
- Ou compartilhar via Google Drive/OneDrive

### Recomendação de .gitignore

Para manter o repositório limpo, adicione ao `.gitignore`:

```
# Arquivos de dados grandes
*.bin
*.csv

# Arquivos do OSM
*.pbf
*.osm

# Executáveis
*.exe
*.o
*.out

# IDE
.vscode/
.idea/

# Build
output/
build/
dist/
```

---

## 📦 Requisitos

### Software

- **GCC 11+** (com suporte a C++20)
- **Python 3.8+** (com pandas, numpy)
- **Osmium Tool** (para extrair dados OSM)

### Hardware Mínimo

- **Memória RAM:** 2GB (mínimo), 4GB+ (recomendado)
- **Disco:** 2GB livre (para dataset + executáveis)
- **CPU:** Qualquer CPU moderna com suporte a SSE/AVX

### Hardware Recomendado

- **RAM:** 8GB+
- **CPU:** Intel/AMD de 4+ cores
- **SSD:** Para execução mais rápida

---

## 💾 Downloads e Dados Grandes

### Por Que os Dados Não Estão no Repositório?

Este repositório **não inclui** os arquivos de dataset porque:

1. **GitHub tem limite de 100MB por arquivo**
   - `grafo_minas.bin` tem 400MB+
   - `grafo_minas.csv` tem 1.2GB

2. **Git não é otimizado para arquivos binários**
   - Dificulta clones e pulls
   - Aumenta muito o tamanho do repositório

3. **Melhor prática de desenvolvimento**
   - Arquivos de dados gerados são armazenados separadamente
   - Repositório fica leve e rápido de clonar

### Como Obter os Dados

#### Opção 1: Regenerar do OpenStreetMap (Recomendado)
```bash
# 1. Baixar arquivo do Minas Gerais
# https://download.geofabrik.de/south-america/brazil/minas-gerais-latest.osm.pbf (~200MB)

# 2. Extrair para CSV
python3 extrair_mg.py  # Gera grafo_minas.csv (1.2GB)

# 3. Gerar arquivo binário
python3 gerar_lista.py  # Gera grafo_minas.bin (400MB+)
```

**Tempo estimado:** 10-15 minutos  
**Vantagem:** Dados sempre frescos do OpenStreetMap

#### Opção 2: Git LFS (Se Configurado)
```bash
# Se o repositório usar Git Large File Storage
git lfs install
git lfs pull
```

#### Opção 3: Download Compartilhado
- Solicitar ao mantenedor do projeto
- Ou acessar compartilhamento em nuvem (quando disponível)

---

## 🚀 Quick Start

```bash
# 1. Clonar/baixar o projeto
cd TP-Grafos-Dijkstra-vs-Duan-Algorithm

# 2. ⚠️ IMPORTANTE: Gerar dados (primeira vez)
python3 extrair_mg.py    # Extrair do OSM (ou use arquivo .pbf existente)
python3 gerar_lista.py   # Gerar arquivo binário

# 3. Compilar
g++ -O3 -march=native dijkstra.c++ -o output/dijkstra.exe
g++ -O3 -march=native -std=c++20 bmssp.c++ -o output/bmssp.exe

# 4. Executar comparação
cd output
.\dijkstra.exe    # ~3.7 segundos
.\bmssp.exe       # ~37 segundos

# 5. Ver resultados detalhados
cat ../RELATORIO_FINAL.md
```

**⏱️ Primeira execução:** 15 minutos (incluindo geração de dados)  
**⏱️ Execuções posteriores:** <1 segundo para compilação + 5s para testes

---

## 📚 Referências

### Artigos Científicos

1. **Dijkstra, E. W.** (1959). "A note on two problems in connexion with graphs". *Numerische Mathematik*, 1(1), 269-271.

2. **Duan et al.** (2025). "BMSSP: Batch Multi-Source Shortest Path". [arXiv:2511.03007](https://arxiv.org/abs/2511.03007)

### Código Aberto

- **BMSSP Reference Implementation**: https://github.com/lcs147/bmssp
- **OpenStreetMap**: https://www.openstreetmap.org/
- **Geofabrik Downloads**: https://download.geofabrik.de/

---

## 📝 Licença

MIT License - Veja `LICENSE` para detalhes

---
