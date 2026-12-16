#ifndef CLIENT_BASE_WORK_H
#define CLIENT_BASE_WORK_H

// класс управления клиентской базой
// Адресса, именна, информация

#include <QObject.h>
#include <QString>
#include <QByteArray>
#include <array>
#include <string>

typedef struct{
    quint32     un_id;                              // уникальный 32-х битный id клиента в диапазоне который мы считаем по его нику получая hash-ключ
    QString name;                               // как клиент именует себя
    bool    status;                             // статус offline online
    std::array<std::string, 10> known_ip_adr;   // список известных адрессов клиента


}client_inf_t;

class client_base_work
{

private:

    std::array<client_inf_t, 10> cli_list{}; // обнуление, чтобы пустые слоты были детерминированы

    void client_Read(); // вычитывание клиентской базы


public:
    client_base_work();

    // Уникальный 32-битный id клиента по нику (FNV-1a 32-bit)
    static quint32 calcUnId(const QString &name);

    // Регистрация клиента: id по нику; если такой id уже есть — имя занято.
    // Возвращает true, если клиент добавлен, false — если id занят или нет свободных слотов.
    bool registerClient(const QString &name);
};

#endif // CLIENT_BASE_WORK_H
