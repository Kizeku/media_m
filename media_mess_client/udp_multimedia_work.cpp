#include "udp_multimedia_work.h"

udp_multimedia_work::udp_multimedia_work(QObject *parent)
    : QObject(parent)
    , udpSocket_tx(new QUdpSocket(this)) // передача потока
    , udpSocket_rx(new QUdpSocket(this)) // получение
    , m_remotePort(0)
{
}

udp_multimedia_work::~udp_multimedia_work()
{
    closeSockets();
}

// Открыть оба сокета:
//  rx: привязка к локальному адресу/порту (куда приходят данные)
//  tx: отдельный сокет, привязанный к локальному порту (для ответа/отправки)
bool udp_multimedia_work::openSockets(const QHostAddress &localAddr_rx, quint16 port_rx,
                           const QHostAddress &remoteAddr_tx, quint16 port_tx)
{
    closeSockets();

    m_remoteAddr = remoteAddr_tx;
    m_remotePort = port_tx;

    // Сокет приёма: слушаем указанный порт
    if (!udpSocket_rx->bind(QHostAddress::Any, port_rx, QUdpSocket::ShareAddress)) {
        emit errorOccurred(QStringLiteral("Не удалось привязать rx-сокет к порту %1").arg(port_rx));
        return false;
    }
    connect(udpSocket_rx, &QUdpSocket::readyRead,
            this, &udp_multimedia_work::onReadyRead);

    // Сокет передачи: локальный адрес/порт — любой свободный
    if (!udpSocket_tx->bind(QHostAddress::Any, 0)) {
        emit errorOccurred(QStringLiteral("Не удалось привязать tx-сокет"));
        return false;
    }

    Q_UNUSED(localAddr_rx) // можно использовать для привязки к конкретному интерфейсу
    return true;
}

void udp_multimedia_work::closeSockets()
{
    if (udpSocket_rx && udpSocket_rx->state() != QAbstractSocket::UnconnectedState) {
        udpSocket_rx->close();
    }
    if (udpSocket_tx && udpSocket_tx->state() != QAbstractSocket::UnconnectedState) {
        udpSocket_tx->close();
    }
}
// формат сообщения : [user id][session id][data][crc16]
//
void udp_multimedia_work::sendStream(const QByteArray &data)
{
    if (!udpSocket_tx) {
        emit errorOccurred(QStringLiteral("tx-сокет не открыт"));
        return;
    }

    // UDP-пакет имеет ограниченный размер (MTU ~ 1400 байт безопасно).
    // Если поток больше — режем на фрагменты.
    const int maxFragment = 1400;
    int offset = 0;
    while (offset < data.size()) {
        int chunk = qMin(maxFragment, data.size() - offset);
        qint64 sent = udpSocket_tx->writeDatagram(data.constData() + offset,
                                                  chunk,
                                                  m_remoteAddr,
                                                  m_remotePort);
        if (sent < 0) {
            emit errorOccurred(QStringLiteral("Ошибка отправки: %1")
                                   .arg(udpSocket_tx->errorString()));
            return;
        }
        offset += sent;
    }
}

void udp_multimedia_work::onReadyRead()
{
    // Читаем ВСЕ доступные датаграммы
    while (udpSocket_rx->hasPendingDatagrams()) {
        QByteArray datagram;
        datagram.resize(static_cast<int>(udpSocket_rx->pendingDatagramSize()));

        QHostAddress sender;
        quint16 senderPort = 0;

        qint64 readBytes = udpSocket_rx->readDatagram(datagram.data(),
                                                      datagram.size(),
                                                      &sender,
                                                      &senderPort);
        if (readBytes > 0) {
            emit streamReceived(datagram, sender, senderPort);
        }
    }
}