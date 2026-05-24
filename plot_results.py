import sys
from pathlib import Path
import pandas as pd
import matplotlib.pyplot as plt


def main():
    if len(sys.argv) < 2:
        raise SystemExit("usage: python plot_results.py results.csv")
    csv_path = Path(sys.argv[1])
    out_dir = csv_path.parent / "plots"
    out_dir.mkdir(exist_ok=True)
    df = pd.read_csv(csv_path)
    for data_type in sorted(df["type"].unique()):
        part = df[df["type"] == data_type]
        plt.figure(figsize=(10, 6))
        for algorithm in sorted(part["algorithm"].unique()):
            curve = part[part["algorithm"] == algorithm].sort_values("size")
            plt.plot(curve["size"], curve["time_us"], marker="o", label=algorithm)
        plt.xlabel("Размер массива")
        plt.ylabel("Среднее время, мкс")
        plt.title(f"Время сортировки: {data_type}")
        plt.legend()
        plt.grid(True)
        plt.tight_layout()
        plt.savefig(out_dir / f"time_{data_type}.png", dpi=160)
        plt.close()

        plt.figure(figsize=(10, 6))
        for algorithm in sorted(part["algorithm"].unique()):
            curve = part[part["algorithm"] == algorithm].sort_values("size")
            plt.plot(curve["size"], curve["char_comparisons"], marker="o", label=algorithm)
        plt.xlabel("Размер массива")
        plt.ylabel("Количество посимвольных операций")
        plt.title(f"Посимвольные операции: {data_type}")
        plt.legend()
        plt.grid(True)
        plt.tight_layout()
        plt.savefig(out_dir / f"chars_{data_type}.png", dpi=160)
        plt.close()
    print(f"plots saved to {out_dir}")


if __name__ == "__main__":
    main()
