#ifndef CUSTOM_UINT8_T_H
#define CUSTOM_UINT8_T_H
#include <stdint.h>
#include <cstring>
#include <QDebug>
#include <memory>
#include <fstream>
#include <QDateTime>

class uint8_parser_t
{
private:
    uint8_t *data_;
    int len_ = 0;

    bool fl_pck_ = false;
    int pck_buf_ind_ = 0;
    static constexpr int buf_size_ = 512;
    uint8_t pck_buf_[buf_size_];
public:

    uint8_parser_t();

    int on_recv_data(uint8_t *pbuf, int len);

    void on_packet_ready(uint8_t* pck_buf_, int pck_buf_ind_);
};

#endif // CUSTOM_UINT8_T_H
