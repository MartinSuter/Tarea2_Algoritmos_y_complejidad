from pathlib import Path

import matplotlib
import pandas as pd

matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import PercentFormatter


CARPETA_DATOS = Path(__file__).resolve().parent.parent / "data"
ARCHIVO_MEDICIONES = CARPETA_DATOS / "measurements" / "mediciones.csv"
CARPETA_GRAFICOS = CARPETA_DATOS / "plots"

TIPOS = ("libre", "murallas", "minas", "mixta")
ALGORITMOS = {
    "bruteforce": ("Fuerza bruta", "o", "tab:blue", "-"),
    "dp": ("Programación dinámica", "s", "tab:orange", "--"),
    "greedy": ("Greedy", "^", "tab:green", "-."),
}
DOMINIOS = {
    "D10": ("D10", "o", "tab:blue", "-"),
    "D1000": ("D1000", "s", "tab:orange", "--"),
}


def leer_mediciones():

    datos = pd.read_csv(ARCHIVO_MEDICIONES)
    columnas = {"instancia", "n", "m", "algoritmo", "estado", "tiempo_us", "memoria_kib", "brecha"}
    faltantes = columnas - set(datos.columns)

    if faltantes:
        raise ValueError(f"Faltan columnas en mediciones.csv: {', '.join(sorted(faltantes))}")
    if datos.empty:
        raise ValueError("mediciones.csv no contiene resultados")

    grupos = datos["instancia"].str.extract(
        r"^\d+_\d+_(?P<tipo>libre|murallas|minas|mixta)_(?P<dominio>D10|D1000)_[abc]$"
    )
    if grupos.isna().any(axis=None):
        instancia = datos.loc[grupos["tipo"].isna(), "instancia"].iloc[0]
        raise ValueError(f"Nombre de instancia fuera del formato del enunciado: {instancia}")

    datos = datos.join(grupos)
    datos["celdas"] = datos["n"] * datos["m"]
    datos["memoria_mib"] = datos["memoria_kib"] / 1024
    return datos


def graficar(datos, tamanos, columna, agrupacion, series, resumen, titulo, eje_y, nombre, escala):

    figura, ejes = plt.subplots(2, 2, figsize=(12, 8), sharex=True, sharey=True, layout="constrained")
    figura.suptitle(titulo, fontsize=16)
    figura.supxlabel("Tamaño de la grilla (N × M)")
    figura.supylabel(eje_y)
    celdas = tamanos["celdas"]
    etiquetas = [f"{n}×{m}" for n, m in zip(tamanos["n"], tamanos["m"])]

    for tipo, eje in zip(TIPOS, ejes.flat):

        datos_tipo = datos[datos["tipo"] == tipo]
        eje.set_title(tipo.capitalize())
        eje.set_xscale("log")
        eje.set_yscale(escala)
        eje.set_xticks(celdas, etiquetas, rotation=45, ha="right")
        eje.minorticks_off()
        eje.grid(axis="y", alpha=0.3)

        if columna == "fallo":
            eje.set_ylim(-0.04, 1.04)
            eje.yaxis.set_major_formatter(PercentFormatter(xmax=1))

        for clave, (etiqueta, marcador, color, linea) in series.items():

            valores = datos_tipo[datos_tipo[agrupacion] == clave].groupby("celdas")[columna].agg(resumen)
            if valores.empty:
                continue

            eje.plot(celdas, valores.reindex(celdas), label=etiqueta,
                     marker=marcador, color=color, linestyle=linea, markerfacecolor="none")

        if eje.lines:
            eje.legend()
        else:
            eje.text(0.5, 0.5, "Sin observaciones", ha="center", va="center", transform=eje.transAxes)

    figura.savefig(CARPETA_GRAFICOS / nombre, dpi=180)
    plt.close(figura)


def main():

    datos = leer_mediciones()
    tamanos = datos[["n", "m", "celdas"]].drop_duplicates().sort_values(["celdas", "n", "m"])
    greedy = datos[datos["algoritmo"] == "greedy"].copy()
    greedy["fallo"] = greedy["estado"] == "SIN SOLUCION"
    exitos = greedy[(greedy["estado"] == "OK") & greedy["brecha"].notna()]

    CARPETA_GRAFICOS.mkdir(parents=True, exist_ok=True)

    graficar(datos, tamanos, "tiempo_us", "algoritmo", ALGORITMOS, "median",
             "Tiempo mediano por tamaño y tipo de grilla", "Tiempo (µs)", "tiempo.png", "log")
    graficar(datos, tamanos, "memoria_mib", "algoritmo", ALGORITMOS, "median",
             "Pico de memoria residente mediano por tamaño y tipo de grilla", "Memoria (MiB)", "memoria.png", "log")
    graficar(exitos, tamanos, "brecha", "dominio", DOMINIOS, "median",
             "Brecha mediana de greedy en las instancias resueltas", "Óptimo − greedy (puntos)", "brecha.png", "symlog")
    graficar(greedy, tamanos, "fallo", "dominio", DOMINIOS, "mean",
             "Tasa de falla de greedy", "Instancias sin solución", "tasa_falla.png", "linear")

    print(f"Gráficos guardados en {CARPETA_GRAFICOS}")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError) as error:
        raise SystemExit(f"Error: {error}") from None
