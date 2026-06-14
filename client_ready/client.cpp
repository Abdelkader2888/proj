#include "client.h"

Client* Client::p_instance = nullptr;
Client::ClientDestroyer Client::destroyer;

Client::Client(QObject *parent)
    : QObject(parent),
      mTcpSocket(new QTcpSocket(this))
{
    connect(mTcpSocket, &QTcpSocket::readyRead, this, &Client::slotServerRead);
    mTcpSocket->connectToHost("127.0.0.1", 33333);
}

Client* Client::getInstance()
{
    if (!p_instance) {
        p_instance = new Client();
        destroyer.init(p_instance);
    }
    return p_instance;
}

Client::~Client()
{
    mTcpSocket->disconnectFromHost();
}

void Client::sendMsgToServer(const QString &msg)
{
    if (mTcpSocket->state() == QAbstractSocket::ConnectedState) {
        mTcpSocket->write(msg.toUtf8() + "\n");
        mTcpSocket->flush();
    }
}

void Client::slotServerRead()
{
    QByteArray data = mTcpSocket->readAll();
    if (!data.isEmpty()) {
        emit msgFromServer(QString::fromUtf8(data).trimmed());
    }
}
