#ifndef CLIENT_H
#define CLIENT_H

#include <QObject>
#include <QString>
#include <QTcpSocket>

class Client : public QObject
{
    Q_OBJECT
  public:
    Client(QString ipAddress, quint16 port, QString username, QObject *parent = nullptr);
    ~Client();

    void        sendMessage(const QString &message);
    void        setUsername(const QString &username);
    QTcpSocket *getSocket();
    QString     getUsername() const;
    bool        isConnected() const;

  signals:
    void clientConnected();
    void clientDisconnected();
    void messageReceived(QByteArray data);

  public slots:
    void on_connectClient();
    void on_disconnectClient();
    void on_disconnectedFromServer();
    void on_readyRead();

  private:
    QTcpSocket *m_socket;
    QString     m_username;
    bool        m_connected;
    QByteArray  m_buffer;
};

#endif // CLIENT_H
