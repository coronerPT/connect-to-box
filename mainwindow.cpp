#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "ftd2xx.h"

#include <stdlib.h>
#include <sys/time.h>
#include <QDebug>
#include <QThread>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->lineEdit->setText("[HELP]");
    // Перемещаем рабочий объект в новый поток
    snifferWorker.moveToThread(&snifferThread);
    // Подключаем сигнал finished() потока к слоту quit()
    connect(&snifferThread, &QThread::finished, &snifferWorker, &QObject::deleteLater);
    // Подключаем старт работы в потоке к методу doWork
    connect(&snifferThread, &QThread::started, &snifferWorker, &sniffer_t::doWork);

    connect(&snifferWorker, &sniffer_t::sendData, this, &MainWindow::receiveSnifferData);
    // Запускаем поток
    snifferThread.start();



    FT_STATUS ftStatus;
    FT_DEVICE_LIST_INFO_NODE *devInfo;
    DWORD numDevs;
    // create the device information list
    FT_CreateDeviceInfoList(&numDevs);

    checkDevices();
    if (deviceCounter > 2) {
        QMessageBox msgBox;
        msgBox.setText("Two or more devices, please disconnect all devices except UPU.");
        msgBox.exec();
    }

    commandsThread = new commands_thread_t(port0, this);
    // Подключаем сигнал потока к слоту обновления TextEdit
    connect(commandsThread, &commands_thread_t::updateTextEdit, this, &MainWindow::onUpdateTextEdit);
    // Передача сигнала от worker'а к сигнальному методу потока
    connect(commandsThread->commands, &commands_t::sendData, commandsThread, &commands_thread_t::updateTextEdit);
}

void MainWindow::checkDevices() {
    FT_STATUS ftStatus;
    FT_DEVICE_LIST_INFO_NODE *devInfo;
    DWORD numDevs;
    // create the device information list
    ftStatus = FT_CreateDeviceInfoList(&numDevs);
    if (ftStatus == FT_OK) {
        qInfo() << "Number of devices is " << numDevs;
    }

    if (numDevs > 0) {
        // allocate storage for list based on numDevs
        // devInfo = (FT_DEVICE_LIST_INFO_NODE*)malloc(sizeof(FT_DEVICE_LIST_INFO_NODE)*numDevs);
        devInfo = new FT_DEVICE_LIST_INFO_NODE[numDevs];
        // get the device information list
        ftStatus = FT_GetDeviceInfoList(devInfo,&numDevs);
        if (ftStatus == FT_OK) {
            for (int i = 0; i < numDevs; i++) {

                qInfo() << "Dev " << i;
                qInfo() << " Flags=" << devInfo[i].Flags;
                qInfo() << " Type=" << devInfo[i].Type;
                qInfo() << " ID=" << devInfo[i].ID;
                qInfo() << " LocId=" << devInfo[i].LocId;
                qInfo() << " SerialNumber=" << devInfo[i].SerialNumber;
                qInfo() << " Description=" << devInfo[i].Description;
                qInfo() << " ftHandle=" << devInfo[i].ftHandle;
                ui->comboBox->addItem(devInfo[i].Description);
                if(strcmp(devInfo[i].Description, "Axel S/N 2301-035 A") == 0) {
                    ++deviceCounter;
                    port0 = i;
                } else if (strcmp(devInfo[i].Description, "Axel S/N 2301-035 B") == 0) {
                    ++deviceCounter;
                    port1 = i;
                }
            }
        }
        delete [] devInfo;
    }
}


//void MainWindow::startThread() {
//    if (!commandsThread->isRunning()) {
//        commandsThread->start(); // Стартуем поток
//    }
//}

MainWindow::~MainWindow()
{
    snifferWorker.stop();
    snifferThread.quit();
    snifferThread.wait();
    delete ui;
}

void MainWindow::receiveSnifferData(const QString &data) {
    ui->textEdit->setText(data); // Обновление метки с полученными данными
}

void MainWindow::receiveCommandsData(const QString &data) {
    ui->commandsTextEdit->setText(ui->commandsTextEdit->toPlainText() + data);
}

void MainWindow::on_pushButton_clicked()
{
    ui->EEPROMreadinfo->clear();

    FT_STATUS	ftStatus;
    FT_HANDLE	ftHandle0;
    int iport;
    DWORD libraryVersion = 0;
    int retCode = 0;


    DWORD BytesWritten;
    char TxBuffer[256];
    strcpy(TxBuffer, ui->lineEdit->text().toLocal8Bit().data());
    ftStatus = FT_SetBaudRate(ftHandle0, 19200); // Set baud rate to 115200
    ftStatus = FT_Open(port0, &ftHandle0);
    qInfo() << "port0:" << ftHandle0;
    if(ftStatus != FT_OK) {
        qInfo() << "ERROR ftStatus";
        return;
    }
    ftStatus = FT_Write(ftHandle0, TxBuffer, strlen(TxBuffer), &BytesWritten);
    if (ftStatus == FT_OK) {
        qInfo() << "Written";
    }
    else {
        qInfo() << "NOT WRITTEN";
    }

    QThread::msleep(200);

    DWORD EventDWord;
    DWORD TxBytes;
    DWORD RxBytes;
    DWORD BytesReceived;
    int buffer_size = 256;
    char RxBuffer[buffer_size];
    QString output;

    bool flag = false;
    QThread::msleep(100);
    while(true){
        ftStatus = FT_GetStatus(ftHandle0,&RxBytes,&TxBytes,&EventDWord);
        if (ftStatus == FT_OK) {
            if(RxBytes > 0) {
                if (RxBytes < 256) {
                    buffer_size = RxBytes;
                }
                FT_Read(ftHandle0, RxBuffer, buffer_size, &BytesReceived);
                output += QString::fromUtf8(RxBuffer);
                if(RxBytes > buffer_size){
                    flag = true;
                } else {
                    flag = false;
                }
            }
        }
        if(!flag){
            qInfo() << "break";
            break;
        }
    }

    ui->EEPROMreadinfo->setText(output);
    FT_Close(ftHandle0);
}


void MainWindow::on_checkBox_stateChanged(int arg1)
{
    snifferWorker.readPort(port1);
    if(arg1 == 2) {
        snifferWorker.read(2);
    } else {
        snifferWorker.read(1);
    }
}


void MainWindow::on_pushButton_3_clicked()
{
    FT_STATUS ftStatus;
    FT_DEVICE_LIST_INFO_NODE *devInfo;
    DWORD numDevs;
    // create the device information list
    ftStatus = FT_CreateDeviceInfoList(&numDevs);
    if (ftStatus == FT_OK) {
        qInfo() << "Number of devices is " << numDevs;
    }
    if (numDevs > 0) {
        // allocate storage for list based on numDevs
        // devInfo = (FT_DEVICE_LIST_INFO_NODE*)malloc(sizeof(FT_DEVICE_LIST_INFO_NODE)*numDevs);
        devInfo = new FT_DEVICE_LIST_INFO_NODE[numDevs];
        // get the device information list
        ftStatus = FT_GetDeviceInfoList(devInfo,&numDevs);
        if (ftStatus == FT_OK) {
            for (int i = 0; i < numDevs; i++) {
                qInfo() << "Dev " << i;
                qInfo() << " Flags=" << devInfo[i].Flags;
                qInfo() << " Type=" << devInfo[i].Type;
                qInfo() << " ID=" << devInfo[i].ID;
                qInfo() << " LocId=" << devInfo[i].LocId;
                qInfo() << " SerialNumber=" << devInfo[i].SerialNumber;
                qInfo() << " Description=" << devInfo[i].Description;
                qInfo() << " ftHandle=" << devInfo[i].ftHandle;
                if(strcmp(devInfo[i].Description, "Axel S/N 2301-035 A") == 0) {
                    qInfo() << "!!!AXEL";
                }
            }
        }
        delete [] devInfo;
    }
}

void MainWindow::onUpdateTextEdit(const QString& text) {
    ui->commandsTextEdit->append(text);
}

void MainWindow::on_commandsButton_clicked()
{
    commandsThread->start();
    commandsThread->wait();
}

