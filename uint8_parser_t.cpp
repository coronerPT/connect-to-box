#include "uint8_parser_t.h"

uint8_parser_t::uint8_parser_t()
{

}

int uint8_parser_t::on_recv_data(uint8_t *pbuf, int len)
{
    int pck_ready_cnt = 0;

    for(int i = 0; i < len; ++i) {
        const uint8_t ch = pbuf[i];
        if('[' == ch) {
            pck_buf_[0]  = ch;
            pck_buf_ind_ = 1;
            fl_pck_      = true;

        } else if(fl_pck_ && pck_buf_ind_ < sizeof(pck_buf_)) {
            pck_buf_[pck_buf_ind_++] = ch;
            if(']' == ch) {
                pck_buf_[pck_buf_ind_++] = '\n';
                on_packet_ready(pck_buf_, pck_buf_ind_);
                ++pck_ready_cnt;
                fl_pck_ = false;
            }
        } else {
            fl_pck_ = false;
        }
    }
    return pck_ready_cnt;
}

void uint8_parser_t::on_packet_ready(uint8_t* pck_buf_, int pck_buf_ind_) {
    FILE *file = fopen("file.log", "a");
    QDateTime currentDateTime = QDateTime::currentDateTime();
    QString dateTimeStr = currentDateTime.toString("yyyy-MM-dd hh:mm:ss.zzz");
    fwrite(dateTimeStr.toStdString().c_str(), 1, 23, file);
    fwrite(pck_buf_, sizeof pck_buf_[0], pck_buf_ind_, file);
    fclose(file);
}
