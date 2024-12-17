#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QString>
#include <QTcpSocket>

class Client : public QObject {
    Q_OBJECT
public:
    Client(QString ipAddress, quint16 port, QString username, QObject* parent = nullptr);
    ~Client();

    // void sendMessage(const QString& message); // TODO: slanje poruke serveru
    void setUsername(const QString& username);

    QTcpSocket* getSocket();
    bool isConnected() const;

signals:
    void clientConnected();
    void clientDisconnected();
    //void messageReceived(const QString& message); // TODO: signal da je poruka primljena

public slots:
    void on_connectClient();
    void on_disconnectClient();
    void on_disconnectedFromServer();
    void on_readyRead();
    // void on_readMessageFromServer(); // TODO: citanje pristigle poruke sa servera

private:
    QTcpSocket* m_socket;
    QString m_username;
    bool m_connected;
};

#endif // CLIENT_H
