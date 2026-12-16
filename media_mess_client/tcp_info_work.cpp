#include "tcp_info_work.h"

tcp_info_work::tcp_info_work()
    : server_tcp_rx(new QTcpSocket) // сокет приёма команд управления
    , server_tcp_tx(new QTcpSocket) // сокет отправки команд управления
{

    connect(server_tcp_rx, &QTcpSocket::readyRead, this, &tcp_info_work::tcp_recive_cmd);
}

tcp_info_work::~tcp_info_work()
{
    delete server_tcp_rx;
    delete server_tcp_tx;
}

// Отправка служебной информации
// формат сообщения : [user id][session id][data]
void tcp_info_work::tcp_Send_inf_command()
{
    if (!server_tcp_tx || server_tcp_tx->state() != QAbstractSocket::ConnectedState) {
        // TODO: подключение/переоткрытие соединения (адрес и порт задает пользователь)
        return;
    }

    QByteArray data = "INF"; // TODO: формат служебной информации определяет пользователь
    server_tcp_tx->write(data);
}

// Приём команд управления
void tcp_info_work::tcp_recive_cmd()
{
    if (!server_tcp_rx) {
        return;
    }

    // Читаем все доступные данные
    while (server_tcp_rx->bytesAvailable() > 0) {
        QByteArray data = server_tcp_rx->readAll();
        // TODO: разбор и обработка принятой команды
        Q_UNUSED(data)
    }
}