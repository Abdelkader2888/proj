#include "dbtcpserver.h"
#include "databasemanager.h"
#include <QDebug>

DbTcpServer::DbTcpServer(quint16 port, QObject *parent)
    : QObject(parent),
      m_server(new QTcpServer(this))
{
    connect(m_server, &QTcpServer::newConnection,
            this, &DbTcpServer::onNewConnection);

    if (!m_server->listen(QHostAddress::Any, port)) {
        qCritical() << "DB Server could not start on port" << port;
    } else {
        qDebug() << "DB Server started, listening on port" << port;
    }
}

DbTcpServer::~DbTcpServer()
{
    m_server->close();
    qDeleteAll(m_clients);
}

void DbTcpServer::onNewConnection()
{
    while (m_server->hasPendingConnections()) {
        QTcpSocket *client = m_server->nextPendingConnection();
        m_clients.append(client);
        m_buffers[client].clear();

        connect(client, &QTcpSocket::readyRead, this, &DbTcpServer::onReadyRead);
        connect(client, &QTcpSocket::disconnected, this, &DbTcpServer::onClientDisconnected);

        qDebug() << "DB Server: New connection from:" << client->peerAddress().toString();
    }
}

void DbTcpServer::onReadyRead()
{
    QTcpSocket *client = qobject_cast<QTcpSocket*>(sender());
    if (!client) return;

    m_buffers[client] += client->readAll();

    int idx;
    while ((idx = m_buffers[client].indexOf('\n')) != -1) {
        QByteArray raw = m_buffers[client].left(idx).trimmed();
        m_buffers[client].remove(0, idx + 1);

        QString query = QString::fromUtf8(raw);
        qDebug() << "DB Server executing:" << query;

        QString result = DatabaseManager::instance().execute(query);

        // Send back result with CRLF
        QByteArray response = result.toUtf8() + "\r\n";
        client->write(response);
        client->flush();
    }
}

void DbTcpServer::onClientDisconnected()
{
    QTcpSocket *client = qobject_cast<QTcpSocket*>(sender());
    if (!client) return;

    qDebug() << "DB Server: Client disconnected:" << client->peerAddress().toString();
    m_clients.removeAll(client);
    m_buffers.remove(client);
    client->deleteLater();
}
