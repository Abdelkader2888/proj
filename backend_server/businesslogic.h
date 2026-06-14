#ifndef BUSINESSLOGIC_H
#define BUSINESSLOGIC_H

#include <QByteArray>
#include <QString>
#include "graphalgo.h"
#include "rsacrypto.h"

/// Singleton бизнес-логики сервера (Тема №8).
class BusinessLogic
{
public:
    static BusinessLogic& instance();

    QByteArray encryptData(const QString &payload);
    QByteArray applyHalving(const QString &payload);
    QByteArray findShortestPath(const QString &payload);

    RsaCrypto::KeyPair currentKeys() const { return m_keys; }

private:
    BusinessLogic();
    ~BusinessLogic() = default;
    BusinessLogic(const BusinessLogic&) = delete;
    BusinessLogic& operator=(const BusinessLogic&) = delete;

    void initDefaultGraph();

    RsaCrypto::KeyPair m_keys;
    GraphAlgo m_graph;
    bool m_graphReady = false;
};

#endif // BUSINESSLOGIC_H
