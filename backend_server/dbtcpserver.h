#ifndef DBTCPSERVER_H
#define DBTCPSERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QList>
#include <QHash>
#include <QByteArray>

class DbTcpServer : public QObject
{
    Q_OBJECT
public:
    explicit DbTcpServer(quint16 port, QObject *parent = nullptr);
    ~DbTcpServer();

private slots:
    void onNewConnection();
    void onReadyRead();
    void onClientDisconnected();

private:
    QTcpServer *m_server;
    QList<QTcpSocket*> m_clients;
    QHash<QTcpSocket*, QByteArray> m_buffers;
};

#endif // DBTCPSERVER_H
