#include <QCoreApplication>
#include "mytcpserver.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    // Start main server on port 33333
    MyTcpServer server(33333);

    return a.exec();
}
