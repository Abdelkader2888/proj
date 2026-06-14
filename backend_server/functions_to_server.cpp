#include "functions_to_server.h"
#include "businesslogic.h"
#include <QTcpSocket>
#include <QCryptographicHash>
#include <QStringList>
#include <QAbstractSocket>

namespace {
class DbClient {
public:
    static DbClient& instance() {
        static DbClient inst;
        return inst;
    }

    QString sendQuery(const QString& sql) {
        if (socket.state() != QAbstractSocket::ConnectedState) {
            socket.connectToHost("127.0.0.1", 33334);
            if (!socket.waitForConnected(2000))
                return "ERROR: Cannot connect to DB server";
        }

        QByteArray req = sql.toUtf8() + '\n';
        socket.write(req);
        if (!socket.waitForBytesWritten(1000))
            return "ERROR: Write timeout";

        QByteArray resp;
        if (!socket.waitForReadyRead(2000))
            return "ERROR: Read timeout";
        resp += socket.readAll();

        while (socket.waitForReadyRead(100))
            resp += socket.readAll();

        return QString::fromUtf8(resp).trimmed();
    }

private:
    QTcpSocket socket;
    DbClient() {}
    ~DbClient() { socket.disconnectFromHost(); }
    Q_DISABLE_COPY(DbClient)
};

static QStringList splitLines(const QString& resp) {
    return resp.split("\r\n", Qt::SkipEmptyParts);
}

static QString sha512Hex(const QString& text) {
    return QCryptographicHash::hash(text.toUtf8(), QCryptographicHash::Sha512).toHex();
}

static QString escapeSql(const QString &s) {
    return QString(s).replace("'", "''");
}
}

QString handleRegister(const QString &payload) {
    QStringList parts = payload.split(',', Qt::KeepEmptyParts);
    if (parts.size() != 2)
        return "REGISTER_ERR: Bad format";

    QString login = parts[0].trimmed();
    QString password = parts[1].trimmed();
    QString passHash = sha512Hex(password);

    QString checkSql = QString("SELECT COUNT(*) FROM User WHERE login='%1';")
                           .arg(escapeSql(login));
    QString checkResp = DbClient::instance().sendQuery(checkSql);
    if (checkResp.startsWith("ERROR:"))
        return "REGISTER_ERR: DB error";

    auto checkLines = splitLines(checkResp);
    int count = (checkLines.size() > 1) ? checkLines[1].toInt() : 0;
    if (count > 0)
        return "REGISTER_ERR: User exists";

    QString insSql = QString(
        "INSERT INTO User(login,password,status,role) VALUES('%1','%2','offline','user');")
                         .arg(escapeSql(login), passHash);

    QString insResp = DbClient::instance().sendQuery(insSql);
    if (insResp.startsWith("ERROR:"))
        return "REGISTER_ERR: DB error";

    return "REGISTER_OK: User created";
}

QString handleAuth(const QString &payload) {
    QStringList parts = payload.split(',', Qt::KeepEmptyParts);
    if (parts.size() != 2)
        return "AUTH_ERR: Bad format";

    QString login = parts[0].trimmed();
    QString password = parts[1].trimmed();
    QString passHash = sha512Hex(password);

    QString sql = QString(
        "SELECT login, role FROM User WHERE login='%1' AND password='%2';")
                      .arg(escapeSql(login), passHash);

    QString resp = DbClient::instance().sendQuery(sql);
    if (resp.startsWith("ERROR:"))
        return "AUTH_ERR: DB error";

    auto lines = splitLines(resp);
    if (lines.size() < 2)
        return "AUTH_ERR: Invalid credentials";

    QStringList cols = lines[1].split('\t');
    QString role = cols.size() > 1 ? cols[1] : "user";
    return QString("AUTH_OK: Welcome %1; role=%2").arg(login, role);
}

QString handleStats(const QString &payload) {
    Q_UNUSED(payload);
    QString resp = DbClient::instance().sendQuery(
        "SELECT login, role, status FROM User ORDER BY login;");
    if (resp.startsWith("ERROR:"))
        return "STATS_ERR: DB error";
    return QString("STATS:\r\n%1").arg(resp);
}

QString handleMyStats(const QString &payload) {
    QString login = payload.trimmed();
    if (login.isEmpty())
        return "MYSTATS_ERR: No login";

    QString sql = QString(
        "SELECT login, role, status FROM User WHERE login='%1';")
                      .arg(escapeSql(login));
    QString resp = DbClient::instance().sendQuery(sql);
    if (resp.startsWith("ERROR:"))
        return "MYSTATS_ERR: DB error";

    auto lines = splitLines(resp);
    if (lines.size() < 2)
        return "MYSTATS_ERR: User not found";

    return QString("MYSTATS:\r\n%1").arg(resp);
}

QString handleAdminUpdate(const QString &payload) {
    QStringList parts = payload.split(',', Qt::KeepEmptyParts);
    if (parts.size() != 4)
        return "ADMIN_ERR: Format admin_login,admin_pass,target_login,new_role";

    QString adminLogin = parts[0].trimmed();
    QString adminPass = parts[1].trimmed();
    QString targetLogin = parts[2].trimmed();
    QString newRole = parts[3].trimmed();

    QString authSql = QString(
        "SELECT role FROM User WHERE login='%1' AND password='%2';")
                          .arg(escapeSql(adminLogin), sha512Hex(adminPass));
    QString authResp = DbClient::instance().sendQuery(authSql);
    auto authLines = splitLines(authResp);
    if (authLines.size() < 2 || !authLines[1].contains("admin"))
        return "ADMIN_ERR: Access denied";

    QString updSql = QString("UPDATE User SET role='%1' WHERE login='%2';")
                         .arg(escapeSql(newRole), escapeSql(targetLogin));
    QString updResp = DbClient::instance().sendQuery(updSql);
    if (updResp.startsWith("ERROR:"))
        return "ADMIN_ERR: DB error";

    return "ADMIN_OK: Role updated";
}

QString handleSHA512(const QString &payload) {
    if (payload.isEmpty())
        return "SHA512_ERR: No input";
    return QString("SHA512: %1").arg(sha512Hex(payload));
}

QString handleDivision(const QString &payload) {
    return QString::fromUtf8(BusinessLogic::instance().applyHalving(payload));
}

QString handleShortest(const QString &payload) {
    return QString::fromUtf8(BusinessLogic::instance().findShortestPath(payload));
}

QString handleRSA(const QString &payload) {
    return QString::fromUtf8(BusinessLogic::instance().encryptData(payload));
}
