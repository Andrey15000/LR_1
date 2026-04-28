"""
Лабораторная работа №1, Вариант 7
Конвертер систем счисления.
Перевод из десятичной в двоичную, восьмеричную, шестнадцатеричную и обратно.
Кроссплатформенная реализация на Python.
"""

import sys

def dec_to_all(dec_num: int) -> dict:
    """Переводит целое десятичное число в bin, oct, hex."""
    return {
        "binary": bin(dec_num)[2:],          # убираем '0b'
        "octal": oct(dec_num)[2:],           # убираем '0o'
        "hexadecimal": hex(dec_num)[2:].upper()  # убираем '0x', заглавные
    }

def from_bin(b: str) -> int:
    return int(b, 2)

def from_oct(o: str) -> int:
    return int(o, 8)

def from_hex(h: str) -> int:
    return int(h, 16)

def main():
    print("=== Конвертер систем счисления (Вариант 7) ===")
    print("1. Из десятичной в двоичную, восьмеричную, шестнадцатеричную")
    print("2. Из двоичной / восьмеричной / шестнадцатеричной в десятичную")
    choice = input("Выберите направление (1 или 2): ").strip()

    if choice == "1":
        try:
            num_str = input("Введите целое десятичное число: ")
            num = int(num_str)
        except ValueError:
            print("Ошибка: введите целое число.")
            return

        result = dec_to_all(num)
        print("\n--- Результат ---")
        print(f"Десятичное:    {num}")
        print(f"Двоичное:      {result['binary']}")
        print(f"Восьмеричное:  {result['octal']}")
        print(f"Шестнадцатеричное: {result['hexadecimal']}")

    elif choice == "2":
        print("Выберите исходную систему счисления:")
        print("b - двоичная")
        print("o - восьмеричная")
        print("h - шестнадцатеричная")
        base_choice = input("Ваш выбор: ").strip().lower()

        value = input("Введите число в выбранной системе: ").strip()
        try:
            if base_choice == "b":
                dec = from_bin(value)
                print(f"Двоичное {value} -> десятичное {dec}")
            elif base_choice == "o":
                dec = from_oct(value)
                print(f"Восьмеричное {value} -> десятичное {dec}")
            elif base_choice == "h":
                dec = from_hex(value)
                print(f"Шестнадцатеричное {value} -> десятичное {dec}")
            else:
                print("Неверный выбор системы счисления.")
        except ValueError:
            print("Ошибка: введено некорректное число для выбранной системы.")
    else:
        print("Неверный выбор действия.")

if __name__ == "__main__":
    main()