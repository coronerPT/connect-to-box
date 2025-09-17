#include "commands_thread.h"


commands_thread_t::~commands_thread_t() {
    wait();
    delete commands;
}

void commands_thread_t::run() {
    commands->doWork(port_); // Запускаем выполнение рабочего задания
}
