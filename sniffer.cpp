#include "sniffer.h"
#include <fstream>
#include <QDateTime>
#include "uint8_parser_t.h"

void sniffer_t::doWork() {

    FT_STATUS	ftStatus;
    DWORD EventDWord;
    DWORD TxBytes;
    DWORD RxBytes;
    DWORD BytesReceived;
    int buffer_size = 256;
    uint8_t RxBuffer[buffer_size];
    uint8_parser_t output;
    FT_HANDLE	ftHandle0;
    DWORD BytesWritten;
    int package_count;

    bool init_flag = true;

    while (!m_stop) {
        if(m_port > -1 and init_flag) {
            FT_Open(m_port, &ftHandle0);
            FT_SetBaudRate(ftHandle0, 19200);
            qInfo() << "port1:" << ftHandle0;
            init_flag = false;
        }
        if(m_read == 2){
            ftStatus = FT_GetStatus(ftHandle0,&RxBytes,&TxBytes,&EventDWord);
            if (ftStatus == FT_OK) {
                if(RxBytes > 0) {

                    if(RxBytes > buffer_size) {
                        FT_Read(ftHandle0, RxBuffer, buffer_size, &BytesReceived);
                        package_count = output.on_recv_data(RxBuffer, buffer_size);

                    } else {
                        FT_Read(ftHandle0, RxBuffer, RxBytes, &BytesReceived);
                        package_count = output.on_recv_data(RxBuffer, RxBytes);
                    }
                }
            }
            std::string result = "packages:" + std::to_string(package_count);
            emit sendData(QString::fromUtf8(result));
            QThread::msleep(200);
        }
        QThread::msleep(200);
    }
    FT_Close(ftHandle0);
}

//QString sniffer_t::generateRandomString(int length)
//{
//    QString result;
//    const QString possibleCharacters("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");

//    for (int i = 0; i < length; ++i) {
//        // Выбираем случайный символ из возможных
//        int index = QRandomGenerator::global()->bounded(possibleCharacters.length());
//        result.append(possibleCharacters.at(index));
//    }

//    return result;
//}

void sniffer_t::stop() {
    m_stop = true;
}

void sniffer_t::read(int r) {
    m_read = r;
}

void sniffer_t::readPort(int p){
    m_port = p;
}
