#ifndef TCP_INFO_WORK_H
#define TCP_INFO_WORK_H

#include <QTcpSocket>
#include <QObject>
#include "global_var.h"

class tcp_info_work : public QObject
{
    Q_OBJECT
public:
    tcp_info_work();
    ~tcp_info_work();


    void tcp_Send_inf_command();// отправка служебной информации

private slots:
    void tcp_recive_cmd();

private:
    QTcpSocket * server_tcp_rx; // сокет приёма команд управления
    QTcpSocket * server_tcp_tx; // сокет отправки команд управления

};

#endif // TCP_INFO_WORK_H
