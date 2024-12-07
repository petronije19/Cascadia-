#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>

class Server : public QObject {
    Q_OBJECT

public:
    Server();
    ~Server();

private:
    QTcpServer *server;
    QVector<QTcpSocket*> clients;

};
