#include <QtTest>
#include "rsacrypto.h"
#include "dichotomy.h"
#include "graphalgo.h"

class Var8Tests : public QObject
{
    Q_OBJECT

private slots:
    void rsa_roundtrip();
    void dichotomy_sqrt2();
    void dijkstra_shortest();
};

void Var8Tests::rsa_roundtrip()
{
    auto keys = RsaCrypto::generateKeys();
    QString plain = "HelloRSA";
    QString cipher = RsaCrypto::encrypt(plain, keys.n, keys.e);
    QString decrypted = RsaCrypto::decrypt(cipher, keys.n, keys.d);
    QCOMPARE(decrypted, plain);
}

void Var8Tests::dichotomy_sqrt2()
{
    auto f = [](double x) { return x * x - 2.0; };
    auto r = Dichotomy::solve(0.0, 2.0, 1e-6, f);
    QVERIFY(r.converged);
    QVERIFY(qAbs(r.root - qSqrt(2.0)) < 1e-4);
}

void Var8Tests::dijkstra_shortest()
{
    GraphAlgo g;
    g.addEdge(1, 2, 4);
    g.addEdge(2, 3, 2);
    g.addEdge(3, 4, 3);
    g.addEdge(1, 4, 10);
    g.addEdge(2, 4, 5);
    auto res = g.shortestPath(1, 4);
    QCOMPARE(res.first, 9);
}

QTEST_MAIN(Var8Tests)
#include "test_var8.moc"
