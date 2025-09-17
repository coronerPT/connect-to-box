#ifndef COMMANDS_H
#define COMMANDS_H
#include <atomic>
#include <QObject>
#include "ftd2xx.h"

class commands_t : public QObject
{
    Q_OBJECT
public slots:
    void doWork(int port);
    void runCommand(FT_HANDLE &ftHandle0, char* command);
private:
    void sliceString(char* str, char*result, int start, int end);
    static constexpr char* command1 = "[MODE]";
    static constexpr char* command2 = "[SELECT_MODE: INC2]";
signals:
    void sendData(const QString &data);
};

#endif // COMMANDS_H
