#include "rsacrypto.h"
#include <QRandomGenerator>
#include <QtMath>

namespace {
bool isPrime(qint64 n)
{
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (qint64 i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

qint64 randomPrime(qint64 min, qint64 max)
{
    for (int attempt = 0; attempt < 500; ++attempt) {
        qint64 candidate = QRandomGenerator::global()->bounded(min, max);
        if (candidate % 2 == 0) ++candidate;
        if (isPrime(candidate)) return candidate;
    }
    return 1019;
}

qint64 gcd(qint64 a, qint64 b)
{
    while (b != 0) {
        qint64 t = a % b;
        a = b;
        b = t;
    }
    return qAbs(a);
}

qint64 modPow(qint64 base, qint64 exp, qint64 mod)
{
    qint64 result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1) result = (result * base) % mod;
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

qint64 modInverse(qint64 a, qint64 m)
{
    qint64 m0 = m, x0 = 0, x1 = 1;
    if (m == 1) return 0;
    while (a > 1) {
        qint64 q = a / m;
        qint64 t = m;
        m = a % m;
        a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }
    if (x1 < 0) x1 += m0;
    return x1;
}
}

RsaCrypto::KeyPair RsaCrypto::generateKeys()
{
    qint64 p = randomPrime(1000, 5000);
    qint64 q = randomPrime(1000, 5000);
    while (q == p) q = randomPrime(1000, 5000);

    qint64 n = p * q;
    qint64 phi = (p - 1) * (q - 1);
    qint64 e = 65537;
    while (gcd(e, phi) != 1) ++e;

    KeyPair keys;
    keys.n = n;
    keys.e = e;
    keys.d = modInverse(e, phi);
    return keys;
}

QString RsaCrypto::encrypt(const QString &plain, qint64 n, qint64 e)
{
    QStringList blocks;
    for (const QChar &ch : plain) {
        qint64 m = static_cast<quint16>(ch.unicode());
        qint64 c = modPow(m, e, n);
        blocks << QString::number(c, 16);
    }
    return blocks.join(':');
}

QString RsaCrypto::decrypt(const QString &cipherHex, qint64 n, qint64 d)
{
    QStringList parts = cipherHex.split(':', Qt::SkipEmptyParts);
    QString result;
    for (const QString &hex : parts) {
        bool ok = false;
        qint64 c = hex.toLongLong(&ok, 16);
        if (!ok) return QString();
        qint64 m = modPow(c, d, n);
        result.append(QChar(static_cast<ushort>(m)));
    }
    return result;
}
