#include "commands.h"
#include <QThread>
#include "ftd2xx.h"
#include <QDebug>

void commands_t::sliceString(char* str, char*result, int start, int end){
    strncpy(result, str + start, end - start);
}

void commands_t::runCommand(FT_HANDLE &ftHandle0, char* command){
    DWORD EventDWord;
    DWORD TxBytes;
    DWORD RxBytes;
    FT_STATUS	ftStatus;
    DWORD BytesWritten;
    DWORD BytesReceived;
    int buffer_size = 256;
    char RxBuffer[buffer_size];
    QString output;

    ftStatus = FT_Write(ftHandle0, command, strlen(command), &BytesWritten);
    if (ftStatus == FT_OK) {
        emit sendData(QString::fromUtf8(command));
    }
    else {
        emit sendData(QString::fromUtf8("ERROR SEND command1\n"));
        return;
    }

    while(true){
        QThread::msleep(200);
        ftStatus = FT_GetStatus(ftHandle0,&RxBytes,&TxBytes,&EventDWord);
        if (ftStatus == FT_OK) {
            if(RxBytes > 0) {
                if (RxBytes < 256) {
                    buffer_size = RxBytes;
                }
                FT_Read(ftHandle0, RxBuffer, buffer_size, &BytesReceived);
                int true_buffer_size = buffer_size-2;
                char* result = new char[true_buffer_size];
                sliceString(RxBuffer, result, 0, true_buffer_size);
                output += QString::fromUtf8(result);
                delete [] result;
            }
            else {
                break;
            }
        }
    }
    emit sendData(output);
}

void commands_t::doWork(int port)
{

    FT_STATUS	ftStatus;
    FT_HANDLE	ftHandle0;
    DWORD EventDWord;
    DWORD TxBytes;
    DWORD RxBytes;
    DWORD BytesReceived;
    int buffer_size = 256;
    char RxBuffer[buffer_size];


    ftStatus = FT_SetBaudRate(ftHandle0, 19200);
    ftStatus = FT_Open(port, &ftHandle0);

    // сброс буфера
    while(true){
        ftStatus = FT_GetStatus(ftHandle0,&RxBytes,&TxBytes,&EventDWord);
        if (ftStatus == FT_OK) {
            if(RxBytes > 0) {
                if (RxBytes < 256) {
                    buffer_size = RxBytes;
                }
                FT_Read(ftHandle0, RxBuffer, buffer_size, &BytesReceived);
                qInfo() << "FT_Read:" << RxBuffer;
            }
            else {
                break;
            }
        }
        QThread::msleep(100);
    }

    runCommand(ftHandle0, command1);
    runCommand(ftHandle0, command2);

    FT_Close(ftHandle0);
}

