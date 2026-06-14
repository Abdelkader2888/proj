# Project Diagrams — Option #8

This document contains all the structural and functional diagrams for the Qt client-server application (Option #8).

---

## 1. Git Branch Structure Diagram
Describes the branch branching model, roles, and flow of integration.

```mermaid
graph LR
    Master[master - Stable Release]
    Dev[dev - Integration & Testing]
    FeatureBack[feature/back-*]
    FeatureFront[feature/front-*]
    Docs[docs - Documentation]

    Master -->|Branch| Dev
    Dev -->|Branch| FeatureBack
    Dev -->|Branch| FeatureFront
    FeatureBack -->|Merge / Pull Request| Dev
    FeatureFront -->|Merge / Pull Request| Dev
    Dev -->|Merge / Release| Master
    Docs -.->|Parallel Doc updates| Master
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
        -QTcpServer m_server
        -QList m_clients
        -QHash m_buffers
        +MyTcpServer(quint16 port, QObject parent)
        +onNewConnection() void
        +onReadyRead() void
        +onClientDisconnected() void
    }

    class DbTcpServer {
        -QTcpServer m_server
        -QList m_clients
        -QHash m_buffers
        +DbTcpServer(quint16 port, QObject parent)
        +onNewConnection() void
        +onReadyRead() void
        +onClientDisconnected() void
    }

    class DatabaseManager {
        -QSqlDatabase m_db
        +instance() DatabaseManager
        +init(QString dbPath) bool
        +ensureOpen() bool
        +execute(QString sql) QString
    }

    class BusinessLogic {
        -KeyPair m_keys
        -GraphAlgo m_graph
        +instance() BusinessLogic
        +encryptData(QString payload) QByteArray
        +applyHalving(QString payload) QByteArray
        +findShortestPath(QString payload) QByteArray
    }

    class RsaCrypto {
        +generateKeys() KeyPair
        +encrypt(QString plain, qint64 n, qint64 e) QString
        +decrypt(QString cipher, qint64 n, qint64 d) QString
    }

    class Dichotomy {
        +solve(double a, double b, double eps, function f) Result
    }

    class GraphAlgo {
        -QHash m_adj
        +addEdge(int u, int v, int w) void
        +shortestPath(int s, int t) QPair
        +reset() void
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
        -Client p_instance
        -QTcpSocket mTcpSocket
        -QString m_currentUser
        +getInstance() Client
        +sendMsgToServer(QString msg) void
        +setCurrentUser(QString login) void
        +currentUser() QString
        +msgFromServer(QString msg) signal
        -slotServerRead() slot
    }

    class RegAndAuth {
        -Ui_RegAndAuth ui
        -mainwindow m_mainWindow
        +RegAndAuth(QWidget parent)
        +setmainwindow(mainwindow w) void
        -on_showRegisterButton_clicked() slot
        -on_showLoginButton_clicked() slot
        -on_regButton_clicked() slot
        -on_logButton_clicked() slot
        -on_statsButton_clicked() slot
        -onServerResponse(QString response) slot
    }

    class mainwindow {
        -Ui_mainwindow ui
        -QString m_role
        +mainwindow(QWidget parent)
        +setUserRole(QString role) void
        -on_rsaButton_clicked() slot
        -on_shaButton_clicked() slot
        -on_divButton_clicked() slot
        -on_graphButton_clicked() slot
        -on_mystatsButton_clicked() slot
        -on_adminButton_clicked() slot
        -on_backButton_clicked() slot
        -onServerResponse(QString response) slot
        -updateRoleVisibility() void
        -fillStatsTable(QString response) void
    }

    RegAndAuth ..> Client : uses
    mainwindow ..> Client : uses
    RegAndAuth --> mainwindow : opens
```
