#ifndef TCP_INF_WORK_H
#define TCP_INF_WORK_H

#include <QTcpSocket>
#include <QObject>
#include "global_var.h"

// класс работы с tcp для отправки и приема служебной информации
class tcp_inf_work : public QObject
{
    Q_OBJECT

public:
    tcp_inf_work();
    ~tcp_inf_work();


    void tcp_Send_inf_command();// отправка служебной информации

private slots:
    void tcp_recive_cmd();

private:
    QTcpSocket * server_tcp_rx; // сокет приёма команд управления
    QTcpSocket * server_tcp_tx; // сокет отправки команд управления

};

#endif // TCP_INF_WORK_H
