# TaMP — Переменная №8 (индивидуальный проект)

**Студент:** Шердуд Абд Элькадер
**Группа:** 251-353  
**Roster Index:** N = 33 → **V = 33 mod 25 = 8**

## Тема №8

| Компонент         | Реализация                 |
| ----------------- | -------------------------- |
| Шифрование        | RSA                        |
| Хэширование       | SHA-512                    |
| Численный метод   | Метод деления пополам      |
| Прикладная задача | Кратчайший путь (Dijkstra) |

## Структура репозитория

```
backend_server/   — TCP-сервер, BusinessLogic, БД (Singleton)
client_ready/     — Qt GUI клиент (Singleton Client)
tests/            — Unit-тесты алгоритмов
docker/           — Docker Compose
docs/             — Требования, стратегия тестирования
```

## Ветки Git (рекомендуемая структура)

| Ветка      | Назначение               |
| ---------- | ------------------------ |
| master     | Стабильная версия        |
| dev        | Разработка               |
| feature/\* | Отдельные задачи         |
| docs       | Диаграммы и документация |

## Запуск

### 1. Сервер БД

```bash
cd backend_server && cmake -B build && cmake --build build
./build/db_server
```

### 2. Основной сервер

```bash
./build/main_server
```

### 3. Клиент (Qt)

```bash
cd client_ready && qmake && make && ./Client
```

**Учётная запись admin:** login `admin`, password `admin`

## Docker

```bash
docker compose -f docker/docker-compose.yml up --build
```

## Тесты

```bash
cmake -S tests -B build-tests && cmake --build build-tests && ctest --test-dir build-tests
```

## Doxygen

```bash
doxygen Doxyfile
```

## Протокол команд (Client → Server)

| Команда  | Формат                                         |
| -------- | ---------------------------------------------- |
| reg      | `reg&login,password`                           |
| auth     | `auth&login,password`                          |
| rsa      | `rsa&text`                                     |
| sha512   | `sha512&text`                                  |
| division | `division&a,b,epsilon,target`                  |
| graph    | `graph&source,target`                          |
| stats    | `stats`                                        |
| mystats  | `mystats&login`                                |
| admin    | `admin&admin_login,pass,target_login,new_role` |
