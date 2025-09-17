#include "mainwindow.h"

#include <QApplication>
#include <QThread>
#include <QTimer>
#include <QDebug>
#include <QtGlobal>
#include <QString>
#include <QRandomGenerator>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
//    // Создаем объект рабочего класса
//    Generator_t worker;

//    // Создаем поток
//    QThread thread;

//    // Перемещаем рабочий объект в новый поток
//    worker.moveToThread(&thread);

//    // Подключаем сигнал finished() потока к слоту quit()
//    QObject::connect(&thread, &QThread::finished, &worker, &QObject::deleteLater);

//    // Подключаем старт работы в потоке к методу doWork
//    QObject::connect(&thread, &QThread::started, &worker, &Generator_t::doWork);

//    // Запускаем поток
//    thread.start();

    // Ожидаем завершения приложения
    return a.exec();

    // Останавливаем поток после завершения основного цикла событий
//    worker.stop();
//    thread.quit();
//    thread.wait();
}
