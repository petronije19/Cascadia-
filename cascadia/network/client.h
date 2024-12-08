#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QString>
#include <QTcpSocket>

class Client : public QObject {
    Q_OBJECT
public:
    Client(QString ipAddress, QString username, QObject* parent = nullptr);
    ~Client();

    //void sendMessage(const QString& message); // TODO: slanje poruke serveru
    void setUsername(const QString& username);

    QTcpSocket* getSocket();

signals:
    void clientConnected();
    void clientDisconnected();
    //void messageReceived(const QString& message); // TODO: signal da je poruka primljena

public slots:
    bool connectClient(QString ipAddress, quint16 port);
    void disconnectClient();
    void disconnectedFromServer();
    // void readMessageFromServer(); // TODO: citanje pristigle poruke sa servera

private:
    QTcpSocket* m_socket;
    QString m_username;
};

#endif // CLIENT_H
