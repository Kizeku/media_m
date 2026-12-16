#include "client_base_work.h"

client_base_work::client_base_work() {

    // тестовые клиенты (id считается тем же генератором, что и при регистрации)
    cli_list[0].un_id = (calcUnId(QStringLiteral("Serg")));
    cli_list[0].name = "Serg";
    cli_list[0].status = false;
    cli_list[0].known_ip_adr[0] = "192.168.0.1";

    cli_list[1].un_id = (calcUnId(QStringLiteral("Boro")));
    cli_list[1].name = "Boro";
    cli_list[1].status = false;
    cli_list[1].known_ip_adr[0] = "192.168.0.11";
}

// FNV-1a 32-bit по UTF-8 байтам ника
quint32 client_base_work::calcUnId(const QString &name)
{
    const QByteArray utf8 = name.toUtf8();
    quint32 hash = 2166136261u; // FNV offset basis
    for (char byte : utf8) {
        hash ^= static_cast<quint8>(byte);
        hash *= 16777619u;      // FNV prime
    }
    return hash;
}

// Регистрация: проверка занятости id по нику в "базе" (заглушка — cli_list)
bool client_base_work::registerClient(const QString &name)
{
    const quint32 id = calcUnId(name);

    // есть ли такой id уже в базе
    for (const client_inf_t &client : cli_list) {
        if (client.un_id == id) {
            return false; // имя занято
        }
    }

    // занимаем первый пустой слот
    for (client_inf_t &client : cli_list) {
        if (client.un_id == 0 && client.name.isEmpty()) {
            client.un_id = id;
            client.name = name;
            client.status = false;
            return true;
        }
    }

    return false; // свободных слотов нет
}
