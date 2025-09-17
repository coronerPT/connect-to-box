#ifndef COMMANDS_THREAD_H
#define COMMANDS_THREAD_H
#include <QThread>
#include "commands.h"

class commands_thread_t : public QThread
{
    Q_OBJECT

public:
    commands_t *commands;
    int port_;
protected:
    void run() override;

public:
    explicit commands_thread_t(int port, QObject *parent = nullptr) : QThread(parent), commands(new commands_t()), port_(port) {}

    ~commands_thread_t() override;
signals:
    void updateTextEdit(const QString& text);
};

#endif // COMMANDS_THREAD_H
