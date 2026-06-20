import os

import matplotlib.pyplot as plt


def ensure_dir(path: str) -> None:
    if not os.path.isdir(path):
        os.makedirs(path, exist_ok=True)


def savefig(path: str) -> None:
    plt.tight_layout()
    plt.savefig(path, dpi=200)
    plt.close()


def main() -> None:
    out_dir = os.path.join(os.path.dirname(__file__), "output", "graficos")
    ensure_dir(out_dir)

    plt.rcParams.update({
        "figure.dpi": 120,
        "axes.titlesize": 12,
        "axes.labelsize": 11,
        "xtick.labelsize": 10,
        "ytick.labelsize": 10,
        "font.family": "DejaVu Sans",
    })

    # Data from RELATORIO_FINAL.md (May 30, 2026 run)
    tempo_dijkstra = 11.0624
    tempo_bmssp = 164.272
    fator_lentidao = tempo_bmssp / tempo_dijkstra

    dist_dijkstra = {
        "Minima": 0.0,
        "Media": 653.422,
        "Maxima": 1408.19,
    }
    dist_bmssp = {
        "Minima": 0.0,
        "Media": 374.778,
        "Maxima": 897.117,
    }

    relaxamentos = 33_873_717
    decrease_key = 16_875_817

    # 1) Tempo total (barras)
    plt.figure(figsize=(6.5, 4.2))
    plt.bar(["Dijkstra", "BMSSP"], [tempo_dijkstra, tempo_bmssp], color=["#2b6cb0", "#c05621"])
    plt.ylabel("Tempo total (s)")
    plt.title("Tempo total de execucao")
    plt.grid(axis="y", linestyle="--", alpha=0.35)
    ymax = max(tempo_dijkstra, tempo_bmssp) * 1.15
    plt.ylim(0, ymax)
    for i, v in enumerate([tempo_dijkstra, tempo_bmssp]):
        plt.text(i, v + ymax * 0.02, f"{v:.2f}s", ha="center", va="bottom")
    savefig(os.path.join(out_dir, "tempo_total.png"))

    # 2) Fator de lentidao (barra unica)
    plt.figure(figsize=(6.5, 2.8))
    plt.barh(["BMSSP / Dijkstra"], [fator_lentidao], color="#4a5568")
    plt.xlabel("Fator")
    plt.title("Fator de lentidao")
    plt.grid(axis="x", linestyle="--", alpha=0.35)
    xmax = fator_lentidao * 1.2
    plt.xlim(0, xmax)
    plt.text(fator_lentidao + xmax * 0.02, 0, f"{fator_lentidao:.2f}x", va="center")
    savefig(os.path.join(out_dir, "fator_lentidao.png"))

    # 3) Estatisticas de distancias (barras agrupadas)
    labels = list(dist_dijkstra.keys())
    d_vals = [dist_dijkstra[k] for k in labels]
    b_vals = [dist_bmssp[k] for k in labels]

    x = range(len(labels))
    width = 0.35

    plt.figure(figsize=(7.2, 4.6))
    plt.bar([i - width / 2 for i in x], d_vals, width=width, label="Dijkstra", color="#2b6cb0")
    plt.bar([i + width / 2 for i in x], b_vals, width=width, label="BMSSP", color="#c05621")
    plt.xticks(list(x), labels)
    plt.ylabel("Distancia (km)")
    plt.title("Estatisticas de distancia")
    plt.grid(axis="y", linestyle="--", alpha=0.35)
    plt.legend()
    savefig(os.path.join(out_dir, "distancias_estatisticas.png"))

    # 4) Operacoes internas Dijkstra (barras)
    plt.figure(figsize=(6.5, 4.2))
    plt.bar(["Relaxamentos", "Decrease-key"], [relaxamentos, decrease_key], color="#2f855a")
    plt.ylabel("Quantidade")
    plt.title("Operacoes internas (Dijkstra)")
    plt.grid(axis="y", linestyle="--", alpha=0.35)
    ymax = max(relaxamentos, decrease_key) * 1.2
    plt.ylim(0, ymax)
    for i, v in enumerate([relaxamentos, decrease_key]):
        plt.text(i, v + ymax * 0.02, f"{v:,}".replace(",", "."), ha="center", va="bottom")
    savefig(os.path.join(out_dir, "operacoes_dijkstra.png"))

    print("Graficos gerados em:", out_dir)


if __name__ == "__main__":
    main()
