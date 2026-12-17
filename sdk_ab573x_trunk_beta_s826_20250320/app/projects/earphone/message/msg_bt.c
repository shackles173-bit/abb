#include "include.h"
#include "../../../modules/bluetooth/app/app.h"
#include "func.h"
#include "func_bt.h"
// R-T表（温度与阻值的对应关系）
const int16_t rt_table[][2] = {
    {-10, 628},    {-9,  593},    {-8,  559},    {-7,  528},    {-6,  499},
    {-5,  471},    {-4,  445},    {-3,  421},    {-2,  398},    {-1,  377},
    {0,   357},     {1,   338},     {2,   320},     {3,   303},     {4,   287},
    {5,   272},     {6,   258},     {7,   245},     {8,   232},     {9,   220},
    {10,  209},     {11,  199},     {12,  189},     {14,  171},     {15,  162},
    {16,  154},     {17,  147},     {18,  140},     {19,  133},     {20,  127},
    {21,  121},     {22,  115},     {23,  109},     {24,  104},     {25,  100},
    {26,   95},      {27,   91},      {28,   86},      {29,   82},      {30,   79},
    {31,   75},      {32,   72},      {33,   69},      {34,   66},      {35,   63},
    {36,   60},      {37,   57},      {38,   55},      {39,   52},      {40,   50},
    {41,   48},      {42,   46},      {43,   44},      {44,   42},      {45,   40},
    {46,   39},      {47,   37},      {48,   36},      {49,   34},      {50,   33},
    {51,   31},      {52,   30},      {53,   29},      {54,   28},      {55,   27},
    {56,   26},      {57,   25},      {58,   24},      {59,   23},      {60,   22}
};
// 表格长度
#define RT_TABLE_LENGTH (sizeof(rt_table) / sizeof(rt_table[0]))

// 根据电阻值计算温度（整数运算版本）
int16_t calculate_temperature(uint16_t resistance) {
    // 处理超出范围的情况
    if (resistance >= rt_table[0][1]) {
        return rt_table[0][0];  // 低于最低温度
    }
    if (resistance <= rt_table[RT_TABLE_LENGTH-1][1]) {
        return rt_table[RT_TABLE_LENGTH-1][0];  // 高于最高温度
    }

    // 二分查找法定位阻值所在区间
    uint8_t low = 0;
    uint8_t high = RT_TABLE_LENGTH - 1;

    while (low < high - 1) {
        uint8_t mid = (low + high) / 2;

        if (rt_table[mid][1] < resistance) {
            high = mid;  // 阻值降序排列，因此调整方向
        } else {
            low = mid;
        }
    }

    // 线性插值计算温度（整数运算）
    int16_t r_high = rt_table[low][1];    // 高阻值 (kΩ)
    int16_t r_low = rt_table[high][1];    // 低阻值 (kΩ)
    int16_t t_high = rt_table[low][0];    // 高温度 (℃)
    int16_t t_low = rt_table[high][0];    // 低温度 (℃)

    // 计算插值（避免浮点数，保留一位小数精度）
    int16_t numerator = (resistance - r_low) * (t_high - t_low);
    int16_t denominator = r_high - r_low;
    int16_t temperature = t_low + numerator / denominator;

    return temperature;
}
extern ButtonConfig btconfigs[];
bool KEY_PP_KL = false;
//校验码
uint16_t _crc161(const uint8_t *buffer, uint32_t size)
{
    uint16_t crc = 0xffff;    //init crc is 0xffff初始化校验码
    if (NULL != buffer && size > 0) {
        while (size--) {
            crc = (crc >> 8) | (crc << 8);
            crc ^= *buffer++;
            crc ^= ((unsigned char) crc) >> 4;
            crc ^= crc << 12;
            crc ^= (crc & 0xFF) << 5;
        }
    }
    return crc;
}
#if BT_HID_MANU_EN
//双击VOL-, VOL+的功能处理
void bt_hid_vol_msg(u8 sel)
{
    if (sel == 1) {
        bsp_bt_hid_photo(HID_KEY_VOL_UP);
    } else if (sel == 2) {
        bsp_bt_hid_photo(HID_KEY_VOL_DOWN);
    } else if (sel == 3) {
        bsp_bt_hid_tog_conn();
    }
}
#endif

bool bt_tws_pair_mode(u8 method)
{
#if BT_TWS_EN
    if ((xcfg_cb.bt_tws_en) && (xcfg_cb.bt_tws_pair_mode == method) && (!bt_is_connected())) {
        if(bt_tws_is_connected()) {
            bt_tws_disconnect();
        } else {
            bt_tws_search_slave(15000);
        }
        return true;
    }
#endif
    return false;
}

AT(.text.func.bt.msg)
void func_bt_message_do(u16 msg)
{
    switch (msg) {
    case MSG_MUSIC_PLAY:
        bt_music_play();
        break;
    case MSG_MUSIC_PAUSE:
        bt_music_pause();
        break;
    case MSG_MUSIC_PLAY_PAUSE:

        //bt_music_play_pause();
        printf("111111111111111\n");
        switch(btconfigs[0].sk_func){
                 case FUNC_NO:      //无功能
                    break;

                case FUNC_PLAY_PAUSE:       //播放暂停
                    bt_music_play_pause();
                    break;

                case FUNC_LAST:         //上一曲
                    bt_music_prev();
                    break;

                case FUNC_NEXT:         //下一曲
                    bt_music_next();
                    break;

                case FUNC_INCREASE:     //音量加
                    func_volume_up();
                    break;

                case FUNC_DECREASE:     //音量减
                    func_volume_down();
                    break;

                case FUNC_ASSISTANT:    //语音助手
                    if (bt_is_connected()) {
                        bt_hfp_siri_switch();
                    }
                    break;

                case FUNC_MODE:         //切换模式
                    sys_cb.anc_user_mode++;
                    if (sys_cb.anc_user_mode > 2) {
                        sys_cb.anc_user_mode = 0;
                    }
                    bsp_anc_set_mode(sys_cb.anc_user_mode);
                    break;
                default:
                    return;
            }
        break;
    case MSG_MUSIC_PREV:
        bt_music_prev();
        sys_cb.key2unmute_cnt = 15 * sys_cb.mute;
        break;
    case MSG_MUSIC_NEXT:
        bt_music_next();
        sys_cb.key2unmute_cnt = 15 * sys_cb.mute;
        break;

    case MSG_MUSIC_FB_START:
        bt_music_rewind();
        break;
    case MSG_MUSIC_FB_END:
        bsp_clr_mute_sta();
        bt_music_rewind_end();
        break;
    case MSG_MUSIC_FF_START:
        bt_music_fast_forward();
        break;
    case MSG_MUSIC_FF_END:
        bsp_clr_mute_sta();
        bt_music_fast_forward_end();
        break;

    case MSG_CALL_REDIAL_LAST:
//        if (bt_is_connected()) {
//            if(bsp_res_play(RES_IDX_REDIALING) == RES_ERR_INVALID) {
//                bt_call_redial_last_number();       //回拨电话
//            }
//        }
            switch(btconfigs[2].sk_func){
                case FUNC_NO:
                    break;

                case FUNC_PLAY_PAUSE:
                    bt_music_play_pause();
                    break;

                case FUNC_LAST:
                    bt_music_prev();
                    break;

                case FUNC_NEXT:
                    bt_music_next();
                    break;

                case FUNC_INCREASE:
                    func_volume_up();
                    break;

                case FUNC_DECREASE:
                    func_volume_down();
                    break;

                case FUNC_ASSISTANT:
                    if (bt_is_connected()) {
                        bt_hfp_siri_switch();
                    }
                    break;

                case FUNC_MODE:
                    sys_cb.anc_user_mode++;
                    if (sys_cb.anc_user_mode > 2) {
                        sys_cb.anc_user_mode = 0;
                    }
                    bsp_anc_set_mode(sys_cb.anc_user_mode);
                    break;
                default:
                    return;
            }
        break;

    case MSG_MUSIC_LOW_LATENCY:
        bool low_latency = bt_is_low_latency();
        if (low_latency) {
            bsp_res_play(RES_IDX_MUSIC_MODE);
        } else {
            bsp_res_play(RES_IDX_GAME_MODE);
        }
        break;

    case MSG_CHANGE_LANGUAGE:
        func_bt_switch_voice_lang();
        break;

    case MSG_SWITCH_SIRI:
//        if (bt_is_connected()) {
//            bt_hfp_siri_switch();
//        }
switch(btconfigs[3].sk_func){
                 case FUNC_NO:
                    break;

                case FUNC_PLAY_PAUSE:
                    bt_music_play_pause();
                    break;

                case FUNC_LAST:
                    bt_music_prev();
                    break;

                case FUNC_NEXT:
                    bt_music_next();
                    break;

                case FUNC_INCREASE:
                    func_volume_up();
                    break;

                case FUNC_DECREASE:
                    func_volume_down();
                    break;

                case FUNC_ASSISTANT:
                    if (bt_is_connected()) {
                        bt_hfp_siri_switch();
                    }
                    break;

                case FUNC_MODE:
                    sys_cb.anc_user_mode++;
                    if (sys_cb.anc_user_mode > 2) {
                        sys_cb.anc_user_mode = 0;
                    }
                    bsp_anc_set_mode(sys_cb.anc_user_mode);
                    break;
                default:
                    return;
            }
        break;

    case MSG_HID_HOME:
        bt_hid_consumer(HID_KEY_IOS_HOME);
        break;
    case MSG_AUTO_DOWN:
        ab_mate_poweroff_proc();
        break;
    case EVT_MSG_SYS_10S:
    // 构造电量回复
    uint16_t data_len = 0x01;
    uint8_t response[256];
    int idx = 0;
    response[idx++] = 0xFE;
    response[idx++] = 0x03;
    response[idx++] = 0x00;

    response[idx++] = (data_len >> 8) & 0xFF; // 数据长度高字节
    response[idx++] = data_len & 0xFF;        // 数据长度低字节


    response[idx++] = bsp_get_bat_level();

    // 计算并填充 CRC
    uint16_t crc = _crc161(response, idx);
    response[idx++] = (crc >> 8) & 0xFF; // CRC 高字节
    response[idx++] = crc & 0xFF;     // CRC 低字节

    bt_spp_tx(SPP_SERVICE_CH0, response, idx);
        break;
    case MSG_SYS_1S:

//    uint16_t adc_value = saradc_get_value10(ADCCH_NTC);
//    uint16_t voltage_mv = adc_value * 3000 / 1024;  // 计算毫伏值 (mV)
//    // 分离整数部分和小数部分（保留两位小数）
//    uint16_t volts = voltage_mv / 1000;       // 整数部分（伏）
//    uint16_t millivolts = (voltage_mv % 1000) / 10;  // 小数部分（两位）
//    uint16_t resistance = 100*voltage_mv/(3000-voltage_mv);
//    int16_t temperature = calculate_temperature(resistance);
//    printf("电压: %u.%02uV\n", volts, millivolts);  // 输出格式：1.50V
//
//    printf("阻值: %ukΩ\n", resistance);
//
//    printf("当前温度: %d℃\n", temperature);  // 输出: 25℃
        bt_hfp_report_bat();
#if BT_TWS_DBG_EN
        bt_tws_report_dgb();
#endif
        break;

    case EVT_KEY_2_UNMUTE:
        bsp_clr_mute_sta();
        break;

    default:
        func_message(msg);
        break;
    }
}

AT(.text.func.bt.msg)
void func_bt_message(u16 msg)
{
    if(msg){
        func_bt_message_do(msg);
    }
}

AT(.text.func.btring.msg)
void sfunc_bt_ring_message_do(u16 msg)
{
    switch (msg) {
    case MSG_CALL_ANSWER:
    case MSG_CALL_ANSWER_AND_HOLD:
    case MSG_CALL_ANSWER_AND_REJECT:
    case MSG_KEY_PP_KU:
//        if(bsp_res_play(RES_IDX_CALL_HANGUP) == RES_ERR_INVALID) {
//            bt_call_answer_incoming();  //接听
//        }
          switch(callconfigs[0].call_func){
                 case FUNC_NO:
                    break;

                case FUNC_ANSWER:
                    bt_call_answer_incoming();  //接听
                    break;

                case FUNC_HANG_UP:
                    bt_call_terminate();    //挂断
                    break;

                case FUNC_ACCESS:
                    bt_call_terminate();    //挂断
                    break;
                case FUNC_DEFAULT:
                    bt_call_answer_incoming();  //接听
                    break;
                default:
                    return;
        }
        break;
    case MSG_KEY_PP_THREE:
         switch(callconfigs[2].call_func){
                case FUNC_NO:
                    break;

                case FUNC_ANSWER:
                    bt_call_answer_incoming();  //接听
                    break;

                case FUNC_HANG_UP:
                    bt_call_terminate();    //挂断
                    break;

                case FUNC_ACCESS:
                    bt_call_terminate();    //挂断
                    break;
                default:
                    return;
                }
                break;
    case MSG_KEY_PP_DOUBLE:
            switch(callconfigs[1].call_func){
                case FUNC_NO:
                    break;

                case FUNC_ANSWER:
                    bt_call_answer_incoming();  //接听
                    break;

                case FUNC_HANG_UP:
                    bt_call_terminate();    //挂断
                    break;

                case FUNC_ACCESS:
                    bt_call_terminate();    //挂断
                    break;
                default:
                    return;
                }
                break;
    case MSG_CALL_REJECT:
    case MSG_KEY_PP_KL:
//        if(bsp_res_play(RES_IDX_CALL_REJECT) == RES_ERR_INVALID) {
//            bt_call_terminate();        //拒接
//        }
            switch(callconfigs[3].call_func){
                    case FUNC_NO2:
                        break;

                    case FUNC_ANSWER:
                        bt_call_answer_incoming();  //接听
                        break;

                    case FUNC_HANG_UP:
                        bt_call_terminate();    //挂断
                        break;

                    case FUNC_ACCESS:
                        bt_call_terminate();    //挂断
                        break;
                    case FUNC_DEFAULT:
                    if(bsp_res_play(RES_IDX_CALL_REJECT) == RES_ERR_INVALID) {
                        bt_call_terminate();        //拒接
                    }
                    break;
                    default:
                        return;
                }
        break;

    case MSG_PWR_HOLD:
    case MSG_PWR_OFF:
        //ring不响应关机消息，解决关机时间1.5时长按拒接偶尔触发关机的问题。
        break;

    case MSG_VOL_UP:
    case MSG_VOL_DOWN:
        //屏蔽来电响铃调音量
        break;

    case MSG_SYS_1S:
        bt_hfp_report_bat();
        break;

    default:
        func_message(msg);
        break;
    }
}

AT(.text.func.btring.msg)
void sfunc_bt_ring_message(u16 msg)
{
    if(msg){
        sfunc_bt_ring_message_do(msg);
    }
}

void sfunc_bt_call_message_do(u16 msg)
{
    u8 call_status;

    switch (msg) {

    ///短按
    case MSG_CALL_ANSWER_AND_HOLD:
    case MSG_KEY_PP_KU:
            switch(callconfigs[0].call_func){
                 case FUNC_NO:
                    break;

                case FUNC_ANSWER:
                    bt_call_answer_incoming();  //接听
                    break;

                case FUNC_HANG_UP:
                    bt_call_terminate();    //挂断
                    break;

                case FUNC_ACCESS:
                    bt_call_terminate();    //挂断
                    break;
                default:
                    call_status = bt_get_call_indicate();
                    if(call_status == BT_CALL_INCOMING) {
                        bt_call_answer_incoming();                  //接听第2路通话，挂起当前通话
                    } else {
                        bt_call_terminate();                        //挂断当前通话
                    }
                    return;
        }

        break;

    ///长按，拒接第2路通话, 或私密接听切换
    case MSG_CALL_SWITCH_PRIV:
    case MSG_KEY_PP_KL:
                    switch(callconfigs[3].call_func){
                    case FUNC_NO2:
                        break;

                    case FUNC_ANSWER:
                        bt_call_answer_incoming();  //接听
                        break;

                    case FUNC_HANG_UP:
                        bt_call_terminate();    //挂断
                        break;

                    case FUNC_ACCESS:
                        bt_call_terminate();    //挂断
                        break;
                    default:
                                call_status = bt_get_call_indicate();
                                if(call_status == BT_CALL_ACTIVE)
                                {
                                    KEY_PP_KL = true;
                                }
                                if(call_status == BT_CALL_INCOMING) {
                                    bt_call_terminate();                        //拒接第2路通话
                                } else {
                                    bt_call_private_switch();
                                }
                        return;
                }
        break;
    case MSG_KEY_PP_THREE:
         switch(callconfigs[2].call_func){
                case FUNC_NO:
                    break;

                case FUNC_ANSWER:
                    bt_call_answer_incoming();  //接听
                    break;

                case FUNC_HANG_UP:
                    bt_call_terminate();    //挂断
                    break;

                case FUNC_ACCESS:
                    bt_call_terminate();    //挂断
                    break;
                default:
                    return;
                }
                break;


    ///双击，保持当前通话并接通第2路通话，或者切换两路通话
    case MSG_CALL_SWITCH_3WAY_CALL:
    case MSG_KEY_PP_DOUBLE:
        switch(callconfigs[3].call_func){
                    case FUNC_NO2:
                        break;

                    case FUNC_ANSWER:
                        bt_call_answer_incoming();  //接听
                        break;

                    case FUNC_HANG_UP:
                        bt_call_terminate();    //挂断
                        break;

                    case FUNC_ACCESS:
                        bt_call_terminate();    //挂断
                        break;
                    default:
                        return;
                }
        call_status = bt_get_call_indicate();
        if(call_status == BT_CALL_INCOMING) {
            bt_call_answer_incom_hold_other();          //接听第2路通话
        } else if(call_status >= BT_CALL_ACTIVE) {
            bt_call_swap();                             //切换两路通话或切换私密通话
        }
        break;
    case MSG_CALL_ANSWER_AND_REJECT:
        call_status = bt_get_call_indicate();
        if(call_status == BT_CALL_INCOMING) {
            bt_call_answer_incom_rej_other();           //接听第2路通话，挂断当前通话
        } else if(call_status >= BT_CALL_ACTIVE) {
            bt_call_terminate();                        //挂断当前通话
        }
        break;
    case EVT_HFP_SET_VOL:
        if(sys_cb.incall_flag & INCALL_FLAG_SCO) {
            bsp_change_volume(bsp_bt_get_hfp_vol(sys_cb.hfp_vol));
            sys_cb.cm_times = 0;
            sys_cb.cm_vol_change = 1;
        }
        break;

    case MSG_SYS_1S:
        bt_hfp_report_bat();
        break;

    default:
        func_message(msg);
        break;
    }
}

void sfunc_bt_call_message(u16 msg)
{
    if(msg){
        sfunc_bt_call_message_do(msg);
    }
}

#if FUNC_BTHID_EN

AT(.text.func.bt.msg)
void func_bthid_message_do(u16 msg)
{
    switch (msg) {
    case MSG_MUSIC_PLAY_PAUSE:
        if (bt_get_status() < BT_STA_DISCONNECTING) {
            bt_connect();
        } else {
            bsp_bt_hid_photo(HID_KEY_VOL_UP);
            bsp_res_play(RES_IDX_TAKE_PHOTO);
        }
        break;

    case MSG_BT_CONNECT:
        bt_release(0);
        break;

    default:
        func_message(msg);
        break;
    }
}

AT(.text.func.bt.msg)
void func_bthid_message(u16 msg)
{
    if(msg){
        func_bthid_message_do(msg);
    }
}
#endif
