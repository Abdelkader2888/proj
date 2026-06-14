# Project Diagrams — Option #8

This document contains all the structural and functional diagrams for the Qt client-server application (Option #8).

---

## 1. Git Branch Structure Diagram
Describes the branch branching model, roles, and flow of integration.

```mermaid
gitGraph
   commit id: "Initial commit"
   branch dev
   checkout dev
   commit id: "Setup dev environment"
   branch docs
   checkout docs
   commit id: "Create REQUIREMENTS.md"
   checkout dev
   branch feature-back
   commit id: "Implement BusinessLogic algorithms"
   checkout dev
   merge feature-back
   branch feature-front
   commit id: "Design Qt widgets UI"
   checkout dev
   merge feature-front
   checkout master
   merge dev tag: "v1.0"
```

---

## 2. Use-Case Diagram
Illustrates the actions allowed for Guest, User, and Admin actors.

```mermaid
graph TD
    %% Actors
    Guest((Guest))
    User((User))
    Admin((Admin))
    
    %% Use Cases
    UC1(Sign up / Register)
    UC2(Sign in / Authenticate)
    UC3(RSA Encryption / Decryption)
    UC4(SHA-512 Hash Generation)
    UC5(Halving Method Equation Solving)
    UC6(Shortest Path Dijkstra Search)
    UC7(View Personal Statistics)
    UC8(View All Users Statistics)
    UC9(Manage & Update Roles)

    %% Connections
    Guest --> UC1
    Guest --> UC2
    
    User --> UC3
    User --> UC4
    User --> UC5
    User --> UC6
    User --> UC7

    Admin --> UC8
    Admin --> UC9
```

---

## 3. UML Server Class Diagram
Presents the classes, associations, and architecture of the `backend_server` component.

```mermaid
classDiagram
    class MyTcpServer {
        - QTcpServer* m_server
        - QList~QTcpSocket*~ m_clients
        - QHash~QTcpSocket*, QByteArray~ m_buffers
        + MyTcpServer(quint16 port, QObject* parent)
        + ~MyTcpServer()
        - onNewConnection() void
        - onReadyRead() void
        - onClientDisconnected() void
        - sendResponse(QTcpSocket* client, const QByteArray& response) void
    }

    class DbTcpServer {
        - QTcpServer* m_server
        - QList~QTcpSocket*~ m_clients
        - QHash~QTcpSocket*, QByteArray~ m_buffers
        + DbTcpServer(quint16 port, QObject* parent)
        + ~DbTcpServer()
        - onNewConnection() void
        - onReadyRead() void
        - onClientDisconnected() void
        - sendResponse(QTcpSocket* client, const QByteArray& response) void
    }

    class DatabaseManager {
        - QSqlDatabase m_db
        - DatabaseManager()
        + instance() DatabaseManager$
        + init(const QString& dbPath) bool
        + ensureOpen() bool
        + execute(const QString& sql) QString
    }

    class BusinessLogic {
        - KeyPair m_keys
        - GraphAlgo m_graph
        - BusinessLogic()
        + instance() BusinessLogic$
        + encryptData(const QString& payload) QByteArray
        + applyHalving(const QString& payload) QByteArray
        + findShortestPath(const QString& payload) QByteArray
    }

    class RsaCrypto {
        + generateKeys() KeyPair$
        + encrypt(const QString& plain, qint64 n, qint64 e) QString$
        + decrypt(const QString& cipher, qint64 n, qint64 d) QString$
    }

    class Dichotomy {
        + solve(double a, double b, double eps, function f) Result$
    }

    class GraphAlgo {
        - QHash~int, QVector~QPair~int,int~~~~ m_adj
        + addEdge(int u, int v, int w) void
        + shortestPath(int s, int t) QPair~int, QVector~int~~
        + reset() void
    }

    MyTcpServer ..> BusinessLogic : uses
    DbTcpServer ..> DatabaseManager : uses
    BusinessLogic --> GraphAlgo : uses
    BusinessLogic ..> RsaCrypto : uses
    BusinessLogic ..> Dichotomy : uses
```

---

## 4. UML Client Class Diagram
Presents the layout structure, Singleton manager, and GUI panels of the `client_ready` component.

```mermaid
classDiagram
    class Client {
        - Client* p_instance$
        - QTcpSocket* mTcpSocket
        - QString m_currentUser
        - Client(QObject* parent)
        + getInstance() Client*$
        + sendMsgToServer(const QString& msg) void
        + setCurrentUser(const QString& login) void
        + currentUser() QString
        + msgFromServer(const QString& msg) signal
        - slotServerRead() slot
    }

    class RegAndAuth {
        - Ui::RegAndAuth* ui
        - mainwindow* m_mainWindow
        + RegAndAuth(QWidget* parent)
        + ~RegAndAuth()
        + setmainwindow(mainwindow* w) void
        - on_showRegisterButton_clicked() slot
        - on_showLoginButton_clicked() slot
        - on_regButton_clicked() slot
        - on_logButton_clicked() slot
        - on_statsButton_clicked() slot
        - onServerResponse(const QString& response) slot
    }

    class mainwindow {
        - Ui::mainwindow* ui
        - QString m_role
        + mainwindow(QWidget* parent)
        + ~mainwindow()
        + setUserRole(const QString& role) void
        - on_rsaButton_clicked() slot
        - on_shaButton_clicked() slot
        - on_divButton_clicked() slot
        - on_graphButton_clicked() slot
        - on_mystatsButton_clicked() slot
        - on_adminButton_clicked() slot
        - on_backButton_clicked() slot
        - onServerResponse(const QString& response) slot
        - updateRoleVisibility() void
        - fillStatsTable(const QString& response) void
    }

    RegAndAuth ..> Client : uses
    mainwindow ..> Client : uses
    RegAndAuth --> mainwindow : opens
```
