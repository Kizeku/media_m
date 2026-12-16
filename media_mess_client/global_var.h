#ifndef GLOBAL_VAR_H
#define GLOBAL_VAR_H

#define SERVER_IP   "100.104.31.8"
#define SERVER_PORT_UDP 55009
#define SERVER_PORT_TCP 55010



enum{
    ACCEPT,     // команда попытка установить соединение
    RINGING,    // команда повторной попытки установить соединение
    CANCEL,     // команда отмены попыток установить соединение
    ACK,        // готов к обмену видео-/аудио- потоком
    BYE        // команда отвязки от сокетов(прекрашение общения)
}sip_command_like;

#endif // GLOBAL_VAR_H
