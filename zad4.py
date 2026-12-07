import re
import sys

WORD_PATTERN = re.compile(r"[A-Za-zА-Яа-яЁё]+")


def count_unique_words(text: str) -> int:
    unique_words = {word.lower() for word in WORD_PATTERN.findall(text)}
    return len(unique_words)


def main() -> None:
    print("Введите текст:", flush=True)
    try:
        text = sys.stdin.buffer.readline().decode("utf-8")
    except UnicodeDecodeError:
        print("Ошибка: введите текст в кодировке UTF-8.", file=sys.stderr)
        sys.exit(1)

    print(f"Количество уникальных слов: {count_unique_words(text)}")


if __name__ == "__main__":
    main()