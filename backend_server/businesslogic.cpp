#include "businesslogic.h"
#include "dichotomy.h"
#include <QCryptographicHash>
#include <QtMath>

BusinessLogic& BusinessLogic::instance()
{
    static BusinessLogic inst;
    return inst;
}

BusinessLogic::BusinessLogic()
{
    m_keys = RsaCrypto::generateKeys();
}

void BusinessLogic::initDefaultGraph()
{
    if (m_graphReady) return;
    m_graph.reset();
    // Пример графа: 1-2(4), 2-3(2), 3-4(3), 1-4(10), 2-4(5)
    m_graph.addEdge(1, 2, 4);
    m_graph.addEdge(2, 3, 2);
    m_graph.addEdge(3, 4, 3);
    m_graph.addEdge(1, 4, 10);
    m_graph.addEdge(2, 4, 5);
    m_graphReady = true;
}

QByteArray BusinessLogic::encryptData(const QString &payload)
{
    if (payload.isEmpty())
        return "RSA_ERR: No input";

    QString cipher = RsaCrypto::encrypt(payload, m_keys.n, m_keys.e);
    QString plain = RsaCrypto::decrypt(cipher, m_keys.n, m_keys.d);

    return QString("RSA_OK: cipher=%1; verify=%2; n=%3; e=%4")
        .arg(cipher, plain)
        .arg(m_keys.n)
        .arg(m_keys.e)
        .toUtf8();
}

QByteArray BusinessLogic::applyHalving(const QString &payload)
{
    // payload: a,b,epsilon[,target]  — решаем x^2-target=0
    QStringList parts = payload.split(',', Qt::KeepEmptyParts);
    if (parts.size() < 3)
        return "DIV_ERR: Format a,b,epsilon[,target]";

    bool okA = false, okB = false, okE = false, okT = false;
    double a = parts[0].trimmed().toDouble(&okA);
    double b = parts[1].trimmed().toDouble(&okB);
    double eps = parts[2].trimmed().toDouble(&okE);
    double target = (parts.size() >= 4) ? parts[3].trimmed().toDouble(&okT) : 2.0;

    if (!okA || !okB || !okE || (parts.size() >= 4 && !okT))
        return "DIV_ERR: Bad numeric format";

    auto f = [target](double x) { return x * x - target; };
    Dichotomy::Result r = Dichotomy::solve(a, b, eps, f);

    if (!r.error.isEmpty() && !r.converged)
        return QString("DIV_ERR: %1").arg(r.error).toUtf8();

    return QString("DIV_RESULT: root=%1; iterations=%2; f(x)=%3")
        .arg(r.root, 0, 'g', 12)
        .arg(r.iterations)
        .arg(f(r.root), 0, 'g', 12)
        .toUtf8();
}

QByteArray BusinessLogic::findShortestPath(const QString &payload)
{
    QStringList parts = payload.split(',', Qt::KeepEmptyParts);
    if (parts.size() != 2)
        return "GRAPH_ERR: Format source,target";

    bool ok1 = false, ok2 = false;
    int s = parts[0].trimmed().toInt(&ok1);
    int t = parts[1].trimmed().toInt(&ok2);
    if (!ok1 || !ok2)
        return "GRAPH_ERR: Invalid vertices";

    initDefaultGraph();
    auto result = m_graph.shortestPath(s, t);
    if (result.first < 0)
        return "GRAPH: No path";

    QStringList pathStr;
    for (int v : result.second)
        pathStr << QString::number(v);

    return QString("GRAPH: distance=%1; path=%2")
        .arg(result.first)
        .arg(pathStr.join('-'))
        .toUtf8();
}
