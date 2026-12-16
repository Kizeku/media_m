#include "tcp_inf_work.h"

tcp_inf_work::tcp_inf_work()
    : server_tcp_rx(new QTcpSocket) // сокет приёма команд управления
    , server_tcp_tx(new QTcpSocket) // сокет отправки команд управления
{

    connect(server_tcp_rx, &QTcpSocket::readyRead, this, &tcp_inf_work::tcp_recive_cmd);

    // События сокета в сигналы класса (для окна логов)
    connect(server_tcp_rx, &QTcpSocket::connected, this, &tcp_inf_work::sucTcpConnection);
    connect(server_tcp_tx, &QTcpSocket::connected, this, &tcp_inf_work::sucTcpConnection);
    connect(server_tcp_rx, &QTcpSocket::disconnected, this, &tcp_inf_work::discTcpSocket);
    connect(server_tcp_tx, &QTcpSocket::disconnected, this, &tcp_inf_work::discTcpSocket);
    connect(server_tcp_rx, &QTcpSocket::errorOccurred, this,
            [this](QAbstractSocket::SocketError) { emit errorTcpSocket(server_tcp_rx->errorString()); });
    connect(server_tcp_tx, &QTcpSocket::errorOccurred, this,
            [this](QAbstractSocket::SocketError) { emit errorTcpSocket(server_tcp_tx->errorString()); });
}

tcp_inf_work::~tcp_inf_work()
{
    delete server_tcp_rx;
    delete server_tcp_tx;
}

// Отправка служебной информации
void tcp_inf_work::tcp_Send_inf_command()
{
    if (!server_tcp_tx || server_tcp_tx->state() != QAbstractSocket::ConnectedState) {
        // TODO: подключение/переоткрытие соединения (адрес и порт задает пользователь)
        emit errorTcpSocket(QStringLiteral("TCP-сокет не подключён"));
        return;
    }

    QByteArray data = "INF"; // TODO: формат служебной информации определяет пользователь
    server_tcp_tx->write(data);
}

// Приём команд управления
void tcp_inf_work::tcp_recive_cmd()
{
    if (!server_tcp_rx) {
        return;
    }

    // Читаем все доступные данные
    while (server_tcp_rx->bytesAvailable() > 0) {
        QByteArray data = server_tcp_rx->readAll();
        // TODO: разбор и обработка принятой команды
        emit reciveTcpMsg(data.size());
    }
}
