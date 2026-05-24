import subprocess
import random

EXECUTABLE = "./string_sort_research"

ALGORITHMS = [
    "quick",
    "merge",
    "string_quick",
    "string_merge",
    "radix",
    "radix_quick",
]

ALPHABET = "!#%&()*-0123456789:;@ABCDEFGHIJKLMNOPQRSTUVWXYZ^abcdefghijklmnopqrstuvwxyz"


def run_sort(algorithm, data):
    input_text = str(len(data)) + "\n" + "\n".join(data) + "\n"

    result = subprocess.run(
        [EXECUTABLE, "--check", algorithm],
        input=input_text,
        text=True,
        capture_output=True,
    )

    if result.returncode != 0:
        print("Ошибка при запуске алгоритма:", algorithm)
        print("stderr:")
        print(result.stderr)
        print("stdout:")
        print(result.stdout)
        raise RuntimeError("C++ программа завершилась с ошибкой")

    output = result.stdout.splitlines()
    return output


def random_string(min_length=10, max_length=200):
    length = random.randint(min_length, max_length)
    return "".join(random.choice(ALPHABET) for _ in range(length))


def check_case(name, data):
    expected = sorted(data)

    for algorithm in ALGORITHMS:
        actual = run_sort(algorithm, data)

        if actual != expected:
            print("Тест не пройден")
            print("Набор данных:", name)
            print("Алгоритм:", algorithm)
            print("Ожидалось:")
            print(expected)
            print("Получено:")
            print(actual)
            raise AssertionError("Результат сортировки неверный")

    print("Тест пройден:", name)


def make_nearly_sorted(data):
    result = sorted(data)
    swaps_count = max(1, len(result) // 20)

    for _ in range(swaps_count):
        i = random.randint(0, len(result) - 1)
        j = random.randint(0, len(result) - 1)
        result[i], result[j] = result[j], result[i]

    return result


def main():
    random.seed(42)

    check_case(
        "маленький ручной тест",
        [
            "abcABC123",
            "abcABC122",
            "ZZZZZZZZZZ",
            "aaaaaaaaaa",
            "AAAAAAAAAA",
            "1234567890",
            "!!!!!!!!!!",
        ],
    )

    check_case(
        "одинаковые строки",
        [
            "sameSTRING123",
            "sameSTRING123",
            "sameSTRING123",
            "sameSTRING123",
        ],
    )

    check_case(
        "строки с общими префиксами",
        [
            "prefixprefixAAA",
            "prefixprefixAAB",
            "prefixprefixAAC",
            "prefixprefixAA!",
            "prefixprefixAA1",
            "prefixprefixAAZ",
        ],
    )

    random_data = [random_string() for _ in range(100)]
    check_case("случайный массив", random_data)

    sorted_data = sorted([random_string() for _ in range(100)])
    check_case("отсортированный массив", sorted_data)

    reverse_data = sorted([random_string() for _ in range(100)], reverse=True)
    check_case("обратно отсортированный массив", reverse_data)

    nearly_sorted_data = make_nearly_sorted([random_string() for _ in range(100)])
    check_case("почти отсортированный массив", nearly_sorted_data)

    prefix_data = ["AAAAAAAAAAAAAAAAAAAA" + random_string(10, 50) for _ in range(100)]
    check_case("массив с длинным общим префиксом", prefix_data)

    print("Все тесты успешно пройдены")


if __name__ == "__main__":
    main()