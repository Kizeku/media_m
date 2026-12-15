#ifndef CLIENT_BASE_WORK_H
#define CLIENT_BASE_WORK_H

// класс управления клиентской базой
// Адресса, именна, информация

#include <QObject.h>
typedef struct{
    int     un_id;                              // уникальный 32-х битный id клиента в диапазоне
    QString name;                               // как клиент именует себя
    bool    status;                             // статус offline online
    std::array<std::string, 10> known_ip_adr;   // список известных адрессов клиента


}client_inf_t;

class client_base_work
{

private:

    std::array<client_inf_t, 10> cli_list;

    void client_Read(); // вычитывание клиентской базы


public:
    client_base_work();
};

#endif // CLIENT_BASE_WORK_H
