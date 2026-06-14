#ifndef FUNCTIONS_TO_SERVER_H
#define FUNCTIONS_TO_SERVER_H

#include <QString>

QString handleRegister(const QString &payload);
QString handleAuth(const QString &payload);
QString handleStats(const QString &payload);
QString handleMyStats(const QString &payload);
QString handleAdminUpdate(const QString &payload);
QString handleSHA512(const QString &payload);
QString handleDivision(const QString &payload);
QString handleShortest(const QString &payload);
QString handleRSA(const QString &payload);

#endif // FUNCTIONS_TO_SERVER_H
