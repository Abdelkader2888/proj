#ifndef RSACRYPTO_H
#define RSACRYPTO_H

#include <QString>
#include <QPair>

/// Утилиты RSA для шифрования/дешифрования (учебная реализация).
class RsaCrypto
{
public:
    struct KeyPair {
        qint64 n = 0;
        qint64 e = 0;
        qint64 d = 0;
    };

    static KeyPair generateKeys();
    static QString encrypt(const QString &plain, qint64 n, qint64 e);
    static QString decrypt(const QString &cipherHex, qint64 n, qint64 d);
};

#endif // RSACRYPTO_H
