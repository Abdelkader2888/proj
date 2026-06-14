# Спецификация требований — Переменная №8

## Акторы
- **Guest** — регистрация и вход
- **User** — RSA, SHA-512, Halving, Shortest path, личная статистика
- **Admin** — общая статистика, обновление ролей в БД

## Функциональные требования
1. Client-Server по TCP (порты 33333 / 33334)
2. Singleton: Client, DatabaseManager
3. BusinessLogic: encryptData, applyHalving, findShortestPath
4. SHA-512 для паролей в БД
5. RSA для шифрования пользовательских данных
6. Метод деления пополам для f(x)=x²-target=0
7. Dijkstra для кратчайшего пути во взвешенном графе

## Нефункциональные требования
- Qt 5/6, C++17
- Docker-контейнеризация
- Doxygen-документация
- Unit-тесты (Qt Test)
