#include "client_base_work.h"

client_base_work::client_base_work() {

    // тестовые клиенты
    client_inf_t client1;
    client1.un_id = 1002314;
    client1.name = "Serg";
    client1.status = false;
    client1.known_ip_adr[0] = "192.168.0.1";

    client_inf_t client2;
    client2.un_id = 6347612;
    client2.name = "Boro";
    client2.status = false;
    client2.known_ip_adr[0] = "192.168.0.11";


}
