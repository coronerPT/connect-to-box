#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "sniffer.h"
#include "commands.h"
#include "commands_thread.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void receiveSnifferData(const QString &data);

    void receiveCommandsData(const QString &data);

    void onUpdateTextEdit(const QString& text);

    //void startThread();

    void on_pushButton_clicked();

    void on_checkBox_stateChanged(int arg1);

    void on_commandsButton_clicked();

    void on_pushButton_3_clicked();

private:
    Ui::MainWindow *ui;
    sniffer_t snifferWorker;
    commands_thread_t *commandsThread;
    QThread snifferThread;
    int port0;
    int port1;
    int deviceCounter = 0;
    void checkDevices();
};
#endif // MAINWINDOW_H
