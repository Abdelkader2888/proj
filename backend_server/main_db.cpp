#include <QCoreApplication>
#include <QDebug>
#include "databasemanager.h"
#include "dbtcpserver.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    // Initialize Database
    if (!DatabaseManager::instance().init("project.db")) {
        qCritical() << "Fatal error: Could not initialize DatabaseManager.";
        return -1;
    }

    // Start DB TCP server on port 33334
    DbTcpServer dbServer(33334);

    return a.exec();
}
