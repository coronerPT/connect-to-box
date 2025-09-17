#ifndef GENERATOR_H
#define GENERATOR_H

#include <QObject>
#include <QThread> // Убедитесь, что этот заголовок добавлен!
#include <QTimer>
#include <QDebug>
#include <QtGlobal>
#include <QString>
#include <QRandomGenerator>

#include "ftd2xx.h"

class sniffer_t : public QObject
{
    Q_OBJECT
public slots:
    void doWork();
    void stop();
    void read(int r);
    void readPort(int port);
private:
    //QString generateRandomString(int length);
    //QString readData(FT_HANDLE& ftHandle0);
    QString readDataCycle(FT_HANDLE& ftHandle0);
    bool m_stop = false;
    std::atomic<int> m_read = 0;
    std::atomic<int> m_port = -1;
signals:
    void sendData(const QString &data);
};




#endif // GENERATOR_H
