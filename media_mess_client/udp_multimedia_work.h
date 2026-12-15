#ifndef UDP_MULTIMEDIA_WORK_H
#define UDP_MULTIMEDIA_WORK_H

#include <QObject>
#include <QUdpSocket>

class udp_multimedia_work : public QObject
{
    Q_OBJECT
public:
    udp_multimedia_work(QObject *parent = nullptr);
    ~udp_multimedia_work();
    // Настройка
    bool openSockets(const QHostAddress &localAddr_rx, quint16 port_rx,
                     const QHostAddress &remoteAddr_tx, quint16 port_tx);
    void closeSockets();

public slots:
    // Отправка потока данных (байтов) на удалённый адрес
    void sendStream(const QByteArray &data);

signals:
    // Приём потока данных
    void streamReceived(const QByteArray &data, const QHostAddress &sender, quint16 senderPort);
    void errorOccurred(const QString &message);

private slots:
    void onReadyRead();

private:
    QUdpSocket *udpSocket_tx; // передача потока
    QUdpSocket *udpSocket_rx; // получение

    QHostAddress m_remoteAddr; // адрес назначения
    quint16      m_remotePort; // порт назначения
};

#endif // UDP_MULTIMEDIA_WORK_H
