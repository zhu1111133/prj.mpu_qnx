# String demonstration

There is a small example which demonstrates how to use the string in general.

The expected output of the example looks as follows:

```
ara::core::stoi('45'): 45; pos: 2
ara::core::stoi('+45'): 45; pos: 3
ara::core::stoi(' -45'): -45; pos: 4
ara::core::stoi('3.14159'): 3; pos: 1
ara::core::stoi('31337 with words'): 31337; pos: 5
ara::core::stoi('words and 2'): std::invalid_argument::what(): ara::core::stoi
ara::core::stoi('12345678901'): std::out_of_range::what(): ara::core::stoi
ra::core::stoll('12345678901'): 12345678901; pos: 11

Calling with different radixes:
std::stoi('11', 2): 3
std::stoi('22', 3): 8
std::stoi('33', 4): 15
std::stoi('77', 8): 63
std::stoi('99', 10): 99
std::stoi('FF', 16): 255
std::stoi('jJ', 20): 399
std::stoi('Zz', 36): 1295
```
