# Консольный поисковик по документам

## Сборка

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Запуск

```
./build/apps/search --docs <файл> [<файл> ...] --query "<запрос>" [--top K]
```

- `--docs` — один или несколько файлов `.csv`, `.json`, `.xlsx`
- `--query` — поисковый запрос
- `--top` — необзательный, сколько документов вывести (K > 0)


## Как добавить новый формат

Например, `.tsv`:

1. В `include/document.hpp` объявить класс `TSVReader`, унаследованный от `DocumentReader`.
2. В новом файле `src/tsv_reader.cpp` реализовать его метод `read`: прочитать файл и вернуть вектор из элементов `Document`.
3. В `src/make_reader.cpp` добавить ветку: для расширения `.tsv` возвращать `std::make_unique<TSVReader>()`.
4. Добавить `src/tsv_reader.cpp` в `add_library` в `CMakeLists.txt`.

Поиск, спеллчекер и вывод при этом не меняются.

## Тесты

Юнит-тесты лежат в `tests/` и проверяют токенизатор, релевантность, ридеры, выбор ридера по расширению, спеллчекер и разбор аргументов.

```
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug
ctest --test-dir build-debug --output-on-failure
```
