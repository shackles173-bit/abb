#include "include.h"
#include "app.h"
#include "func.h"
#include "ab_mate_app.h"

ButtonConfig btconfigs[] = {
        {0x01,MY_CLICK,FUNC_PLAY_PAUSE},
        {0x01,MY_DOUBLE,FUNC_LAST},
        {0x01,MY_TRIPLE,FUNC_NEXT},
        {0x01,MY_LONG,FUNC_ASSISTANT},
};

CallConfig callconfigs[] = {
        {0x01,MY_CLICK,FUNC_DEFAULT},
        {0x01,MY_DOUBLE,FUNC_HANG_UP},
        {0x01,MY_TRIPLE,FUNC_ACCESS},
        {0x01,MY_LONG,FUNC_DEFAULT},
};
static gatt_characteristic_cb_info_t *characteristic_cb_info[ATT_NUM] AT(.ble_cache.att);
static uint8_t  gatts_profile_table[ATT_NUM * 10] AT(.ble_cache.att);
void ble_txpkt_init(void);
void latt_txpkt_init(void);
void priv_ble_gatts_service_init(void);

void app_ble_connect_callback(void)
{
#if LE_AB_FOT_EN
    fot_ble_connect_callback();
#endif
    app_ctrl_ble_connect_callback();
}

void app_ble_disconnect_callback(void)
{
#if LE_AB_FOT_EN
    fot_ble_disconnect_callback();
#endif
    app_ctrl_ble_disconnect_callback();
}

void app_process(void)
{
#if FOT_EN
    bsp_fot_process();
#endif
    app_ctrl_process();
}

void app_var_init(void)
{
#if FOT_EN
    fot_var_init();
#endif
    app_ctrl_var_init();
}

void app_txpkt_init(void)
{
#if LE_EN
    ble_txpkt_init();
#endif
#if BT_ATT_EN
    latt_txpkt_init();
#endif
}

void app_gatt_init(void)
{
    gatts_init(gatts_profile_table, sizeof(gatts_profile_table),
                    characteristic_cb_info,
                    ATT_NUM);
#if BLE_PRIV_EN
    priv_ble_gatts_service_init();
#endif
    app_ctrl_gatt_init();
}

void app_init_do(void)
{
    app_ctrl_init_do();
}

u8 app_eq_set(void)
{
    return app_ctrl_eq_set();
}

void app_enter_sleep(void)
{
    app_ctrl_enter_sleep();
}

void app_exit_sleep(void)
{
    app_ctrl_exit_sleep();
}

bool app_need_wakeup(void)
{
#if FOT_EN
    if (bsp_fot_is_connect()) {
        return true;
    }
#endif
    return app_ctrl_need_wakeup();
}

void app_bt_evt_notice(uint evt, void *params)
{
    app_ctrl_bt_evt_notice(evt, params);
}

uint16_t app_ble_role_switch_get_data(uint8_t *data_ptr)
{
    return app_ctrl_ble_role_switch_get_data(data_ptr);
}

uint16_t app_ble_role_switch_set_data(uint8_t *data_ptr, uint16_t len)
{
    return app_ctrl_ble_role_switch_set_data(data_ptr, len);
}

void app_sleep_mode_process(void)
{
    app_ctrl_sleep_mode_process();
}

void app_tws_user_key_process(uint32_t *opcode)
{
    app_ctrl_tws_user_key_process(opcode);
}

void app_tws_connect_callback(void)
{
#if FOT_EN
    fot_tws_connect_callback();
#endif
}

void app_tws_disconnect_callback(void)
{
#if FOT_EN
    fot_tws_disconnect_callback();
#endif
}

void app_spp_connect_callback(uint8_t index, uint8_t ch)
{
    if (ch == SPP_SERVICE_CH0) {
#if FOT_EN
        fot_spp_connect_callback();
#endif
        app_ctrl_spp_connect_callback(index);
    } else if (ch == SPP_SERVICE_CH1){
        app_ctrl_spp1_connect_callback(index);
    } else if (ch == SPP_SERVICE_CH2){
        app_ctrl_spp2_connect_callback(index);
    }
}

void app_spp_disconnect_callback(uint8_t index, uint8_t ch)
{
    if (ch == SPP_SERVICE_CH0) {
#if FOT_EN
        fot_spp_disconnect_callback();
#endif
        app_ctrl_spp_disconnect_callback(index);
    } else if (ch == SPP_SERVICE_CH1){
        app_ctrl_spp1_disconnect_callback(index);
    } else if (ch == SPP_SERVICE_CH2){
        app_ctrl_spp2_disconnect_callback(index);
    }
}
//校验码
uint16_t _crc16(const uint8_t *buffer, uint32_t size)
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

//数据发送函数
void spp_send_data(uint8_t cmd_id,uint16_t data_len,uint8_t *data)
{
    uint8_t response[256];
    int idx = 0;

    response[idx++] = 0xFE;
    response[idx++] = cmd_id;
    response[idx++] = 0x00;

    response[idx++] = (data_len >> 8) & 0xFF; // 数据长度高字节
    response[idx++] = data_len & 0xFF;        // 数据长度低字节

    for(int i= 0; i<data_len; i++){
        response[idx++] = data[i];
    }

    // 计算并填充 CRC
    uint16_t crc = _crc16(response, idx);
    response[idx++] = (crc >> 8) & 0xFF; // CRC 高字节
    response[idx++] = crc & 0xFF;     // CRC 低字节

    bt_spp_tx(SPP_SERVICE_CH0, response, idx);//发的16进制数，自己转十进制就好啦...比如收到FE 03 00 00 03 32 64 64 E1 F5 (03 表示后3个字节 32 转 2 进制0011 0010)就表示 0（未充电）50%电量
}

//数据发送错误码函数
void spp_send_wrong_data(uint8_t cmd_id,uint16_t data_len,uint8_t *data,uint8_t status)
{
    uint8_t response[256];
    int idx = 0;

    response[idx++] = 0xFE;
    response[idx++] = cmd_id;
    response[idx++] = status;

    response[idx++] = (data_len >> 8) & 0xFF; // 数据长度高字节
    response[idx++] = data_len & 0xFF;        // 数据长度低字节

    for(int i= 0; i<data_len; i++){
        response[idx++] = data[i];
    }

    // 计算并填充 CRC
    uint16_t crc = _crc16(response, idx);
    response[idx++] = (crc >> 8) & 0xFF; // CRC 高字节
    response[idx++] = crc & 0xFF;     // CRC 低字节

    bt_spp_tx(SPP_SERVICE_CH0, response, idx);//发的16进制数，自己转十进制就好啦...比如收到FE 03 00 00 03 32 64 64 E1 F5 (03 表示后3个字节 32 转 2 进制0011 0010)就表示 0（未充电）50%电量
}

//电量获取
void get_elec(uint8_t index, uint8_t ch, uint8_t *data, uint16_t len)
{
    // 构造电量回复
    uint8_t left_bat = bsp_get_bat_level(); // 左耳获取真实电量值

    uint8_t response_data[1] = {left_bat};
    spp_send_data(CMD_GET_ELECTRICITY,0x01,response_data);
}
//正常状态下的按键设置
void set_key(uint8_t index, uint8_t ch, uint8_t *data, uint16_t len)
{
    // 解析数据长度
    uint16_t data_len = (data[3] << 8) | data[4];           //获取接收到的数据长度
    uint8_t response[256];
//    memcpy(data_len,(data+5),32);

    // 检查是否是请求初始按键设置
    if (data_len == 0) {
        // 计算初始设置的数据长度
        uint16_t initial_data_len = 12;           //获取初始按键设置长度

        int idx = 0;
        response[idx++] = 0xFE;         // 起始符
        response[idx++] = 0x04;         // 指令
        response[idx++] = 0x00;         // 状态码
        response[idx++] = (initial_data_len >> 8) & 0xFF; // 数据长度高字节
        response[idx++] = initial_data_len & 0xFF;        // 数据长度低字节

        // 填充初始按键设置数据
        for (size_t i = 0; i < 12; i++) {
            response[idx++] = ((uint8_t *)&btconfigs)[i];
        }

        // 计算并填充 CRC
        uint16_t crc = _crc16(response, idx);
        response[idx++] = (crc >> 8) & 0xFF; // CRC 高字节
        response[idx++] = crc & 0xFF;     // CRC 低字节

        bt_spp_tx(SPP_SERVICE_CH0, response, idx);
    } else if(data_len % 3 == 0 && data_len <= (len - 5)){
        // 更新按键设置
        size_t num_configs = data_len / 3;
        for (size_t i = 0; i < num_configs; i++) {
            btconfigs[i].sk_bt = data[5 + i * 3];
            btconfigs[i].sk_act = data[5 + i * 3 + 1];
            btconfigs[i].sk_func = data[5 + i * 3 + 2];
        }
            ab_mate_cm_write(&btconfigs[0].sk_bt, AB_SK_BT, 1, 2);
            ab_mate_cm_write(&btconfigs[0].sk_act, AB_SK_ACT, 1, 2);
            ab_mate_cm_write(&btconfigs[0].sk_func, AB_SK_FUNC, 1, 2);
            ab_mate_cm_write(&btconfigs[1].sk_bt, AB_SK_BT1, 1, 2);
            ab_mate_cm_write(&btconfigs[1].sk_act, AB_SK_ACT1, 1, 2);
            ab_mate_cm_write(&btconfigs[1].sk_func, AB_SK_FUNC1, 1, 2);
            ab_mate_cm_write(&btconfigs[2].sk_bt, AB_SK_BT2, 1, 2);
            ab_mate_cm_write(&btconfigs[2].sk_act, AB_SK_ACT2, 1, 2);
            ab_mate_cm_write(&btconfigs[2].sk_func, AB_SK_FUNC2, 1, 2);
            ab_mate_cm_write(&btconfigs[3].sk_bt, AB_SK_BT3, 1, 2);
            ab_mate_cm_write(&btconfigs[3].sk_act, AB_SK_ACT3, 1, 2);
            ab_mate_cm_write(&btconfigs[3].sk_func, AB_SK_FUNC3, 1, 2);
        // 复制数据
        for (uint16_t i = 0; i < len; i++) {
            response[i] = data[i];
        }

        // 计算并填充 CRC
        uint16_t crc = _crc16(response, len);
        response[len] = (crc >> 8) & 0xFF; // CRC 高字节
        response[len + 1] = crc & 0xFF;     // CRC 低字节

        bt_spp_tx(SPP_SERVICE_CH0, response, len);
    }
    else
    {
         spp_send_wrong_data(data[1],0x00,NULL,BT_ERROR_PARAMETER);
         return;
    }
}

//通话状态下的按键设置
void set_call_key(uint8_t index, uint8_t ch, uint8_t *data, uint16_t len)
{
// 解析数据长度
    uint16_t data_len = (data[3] << 8) | data[4];           //获取接收到的数据长度
    uint8_t response[256];
//    memcpy(data_len,(data+5),32);

    // 检查是否是请求初始按键设置
    if (data_len == 0) {
        // 计算初始设置的数据长度
        uint16_t initial_data_len = 12;           //获取初始按键设置长度

        int idx = 0;
        response[idx++] = 0xFE;         // 起始符
        response[idx++] = 0x05;         // 指令
        response[idx++] = 0x00;         // 状态码
        response[idx++] = (initial_data_len >> 8) & 0xFF; // 数据长度高字节
        response[idx++] = initial_data_len & 0xFF;        // 数据长度低字节

        // 填充初始按键设置数据
        for (int i = 0; i < 12; i++) {
            response[idx++] = ((uint8_t *)&callconfigs)[i];
        }

        // 计算并填充 CRC
        uint16_t crc = _crc16(response, idx);
        response[idx++] = (crc >> 8) & 0xFF; // CRC 高字节
        response[idx++] = crc & 0xFF;     // CRC 低字节

        bt_spp_tx(SPP_SERVICE_CH0, response, idx);
    }
    else if(data_len % 3 == 0 && data_len <= (len - 5)){
        // 更新按键设置
        int num_configs = data_len / 3;
        for (int i = 0; i < num_configs; i++) {
            callconfigs[i].call_bt = data[5 + i * 3];
            callconfigs[i].call_act = data[5 + i * 3 + 1];
            callconfigs[i].call_func = data[5 + i * 3 + 2];
        }
        ab_mate_cm_write(&callconfigs[0].call_bt, AB_SK_BT4, 1, 2);
        ab_mate_cm_write(&callconfigs[0].call_act, AB_SK_ACT4, 1, 2);
        ab_mate_cm_write(&callconfigs[0].call_func, AB_SK_FUNC4, 1, 2);
        ab_mate_cm_write(&callconfigs[1].call_bt, AB_SK_BT5, 1, 2);
        ab_mate_cm_write(&callconfigs[1].call_act, AB_SK_ACT5, 1, 2);
        ab_mate_cm_write(&callconfigs[1].call_func, AB_SK_FUNC5, 1, 2);
        ab_mate_cm_write(&callconfigs[2].call_bt, AB_SK_BT6, 1, 2);
        ab_mate_cm_write(&callconfigs[2].call_act, AB_SK_ACT6, 1, 2);
        ab_mate_cm_write(&callconfigs[2].call_func, AB_SK_FUNC6, 1, 2);
        ab_mate_cm_write(&callconfigs[3].call_bt, AB_SK_BT7, 1, 2);
        ab_mate_cm_write(&callconfigs[3].call_act, AB_SK_ACT7, 1, 2);
        ab_mate_cm_write(&callconfigs[3].call_func, AB_SK_FUNC7, 1, 2);
        // 复制数据
        for (uint16_t i = 0; i < len; i++) {
            response[i] = data[i];
        }

        // 计算并填充 CRC
        uint16_t crc = _crc16(response, len);
        response[len] = (crc >> 8) & 0xFF;  // CRC 高字节
        response[len + 1] = crc & 0xFF;     // CRC 低字节



        bt_spp_tx(SPP_SERVICE_CH0, response, len);
    }
    else
    {
         spp_send_wrong_data(data[1],0x00,NULL,BT_ERROR_PARAMETER);
         return;
    }
}

//聆听模式设置
void listening_mode_setting(uint8_t index, uint8_t ch, uint8_t *data, uint16_t len)
{

    if(data[5] == 0x00){
        printf("----------ANC关闭----------\n");
        sys_cb.anc_user_mode = 0;           //ANC关闭
        bsp_anc_set_mode(sys_cb.anc_user_mode);

    }else if(data[5] == 0x01){
        printf("----------ANC开启----------\n");
        sys_cb.anc_user_mode = 1;           //ANC开启
        bsp_anc_set_mode(sys_cb.anc_user_mode);

    }else if(data[5] == 0x02){
        printf("----------通透模式----------\n");
        sys_cb.anc_user_mode = 2;           //通透模式
        bsp_anc_set_mode(sys_cb.anc_user_mode);
    }
    else
    {
        spp_send_wrong_data(data[1],0x00,NULL,BT_ERROR_PARAMETER);
        return;
    }
    uint8_t response_data[1] = {sys_cb.anc_user_mode};
    spp_send_data(CMD_LISTENING_MODE,0x01,response_data);
}

//低延迟模式开关
void low_delay_switch(uint8_t index, uint8_t ch, uint8_t *data, uint16_t len)
{
    u8 mode_switch;
    mode_switch = 0;
    if(len > 7){
        if(data[5] == 0x00){
                bt_low_latency_disable();           //关闭低延时
                mode_switch = 0;
        }
        else if(data[5] == 0x01){
                bt_low_latency_enable();            //使能低延时
                mode_switch = 1;
        }
        else
        {
             spp_send_wrong_data(data[1],0x00,NULL,BT_ERROR_PARAMETER);
             return;
        }
    }
    else
    {
        mode_switch = bt_is_low_latency() ? 1:0;        //获取低延时状态，是返回1，不是返回0
    }
    uint8_t response_data[1] = {mode_switch};
    spp_send_data(CMD_LOW_DELAY_MODE,0x01,response_data);
}

// 将十六进制字符转换为对应的数值
u8 hex_char_to_value(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return 0; // 非法字符
}

//ASCII范围：英文字符通常在ASCII范围内（0x00-0x7F），而中文字符不在这个范围内。
// 判断字符串是中文还是英文
int is_chinese_or_english(const u8* hex_str, int hex_len) {
    for (int i = 0; i < hex_len; i += 2) {
        u8 byte = (hex_char_to_value(hex_str[i]) << 4) | hex_char_to_value(hex_str[i + 1]);
        if ((byte & 0x80) != 0) { // 如果最高位为1，可能是中文
            return 1;
        }
    }
    return 0; // 全部为英文
}

// 将十六进制字符串解码为UTF-8字符串
void hex_to_utf8(const u8* hex_str, int hex_len, char* output) {
    for (int i = 0; i < hex_len; i += 2) {
            u8 high = hex_char_to_value(hex_str[i]);
            u8 low = hex_char_to_value(hex_str[i+1]);
            *output++ = (high << 4) |low;
    }
    *output = '\0'; // 添加字符串结束符
}

// 将字节数组转换为ASCII字符串
void hex_to_ascii(const uint8_t* byte_array, int byte_len, char* output) {
    for (int i = 0; i < byte_len; i++) {
        *output++ = byte_array[i]; // 直接将字节存储到输出字符串中
    }
    *output = '\0'; // 添加字符串结束符
}
//蓝牙名称设置
void bl_name(uint8_t index, uint8_t ch, uint8_t *data, uint16_t len)
{
    uint8_t hex_str[32];

    int hex_len = data[4];      //名称数据长度为data[4]
    char decoded_name[32];      //临时存储解码的名称
    memcpy(hex_str,(data+5),32);


    if(is_chinese_or_english(hex_str, hex_len))
    {
        hex_to_utf8(hex_str,hex_len,decoded_name);
    }
    else if(is_chinese_or_english(hex_str, hex_len) == 0)
    {
        hex_to_ascii(hex_str,hex_len,decoded_name);
    }
    else
    {
         spp_send_wrong_data(data[1],0x00,NULL,BT_ERROR_PARAMETER);
         return;
    }

    bt_set_stack_local_name(decoded_name);      //设置蓝牙名称

    u8 name_len = strlen(decoded_name);
    u8 name_tag = AB_MATE_BT_NAME_TAG;

    ab_mate_cm_write(decoded_name, AB_MATE_CM_BT_NAME, name_len,2);       //将数据写入flash中
    ab_mate_cm_write(&name_len, AB_MATE_CM_BT_NAME_LEN, 1, 2);
    ab_mate_cm_write(&name_tag, AB_MATE_CM_BT_NAME_FLAG, 1, 2);

    uint8_t response[5] = {
        0xFE,0x0A,0x00,
        0x00,0x00
    };

    bt_spp_tx(SPP_SERVICE_CH0, response, 5);//SPP回复函数
}

uint8_t pr_time = 0; //定义一个全局变量
//自动关机
void auto_down(uint8_t index, uint8_t ch, uint8_t *data, uint16_t len)
{
    uint8_t auto_state = 0;     //定义一个自动关机状态
    uint8_t auto_time = 0;      //定义一个要自动关机的时间
    printf("Received data length: %d\n", len);

    if(len > 7)                     //app发送的数据长度大于7，说明客户端需要修改自动关机状态
    {
        printf("Modifying auto - poweroff state\n");
        if(data[5] == 0x00)         //app发送的数据中，设置自动关机状态为关闭
        {
            ab_mate_app.poweroff_time = 0xff;   //说明不关机
            auto_time = 0;          //device回复时间00，状态已经为00，无需更改
            printf("Auto - poweroff disabled\n");
        }
        else if(data[5] == 0x01)
        {
            pr_time = data[6];      //先将接收的关机时间赋值给一个全局变量，作为存储
            ab_mate_app.poweroff_time = pr_time * 60;    //将接收的关机时间传给这个变量，进入循环
            auto_time  = pr_time;       //赋值给要回复的数据
            auto_state = 1;         //设置device回复的状态为01
            //ab_mate_poweroff_proc();
            printf("Auto - poweroff enabled, time: %d minutes\n", pr_time);
        }
        else
        {
             spp_send_wrong_data(data[1],0x00,NULL,BT_ERROR_PARAMETER);
             return;
        }
    }
    else            // app发送的数据长度不大于7，说明客户端需要查询自动关机状态
    {
        printf("Querying auto - poweroff state\n");
        if(ab_mate_app.poweroff_time == 0xff){
            auto_state= 0;
            printf("Auto - poweroff is disabled\n");
        }else{
            auto_state = 1;
            auto_time = pr_time;
            printf("Auto - poweroff is enabled, time: %d minutes\n", pr_time);
        }
    }

    uint8_t response_data[2] = {auto_state,auto_time};
    spp_send_data(CMD_AUTO_SHUTDOWN,0x02,response_data);
}

//设备操作
void operation_equipment(uint8_t index, uint8_t ch, uint8_t *data, uint16_t len)
{
    uint8_t operate = 0x00;
    if(data[5] == 0x01){            //关机
        operate = 0x01;
        //sys_cb.pwroff.low_bat_ind = 1
        func_cb.sta = FUNC_PWROFF;
    }
    else if(data[5] == 0x02){       //重启
        sw_reset_kick(SW_RST_FLAG);
    }
    else if(data[5] == 0x03){       //恢复出厂设置
//        if(bt_is_connected())
//            bt_disconnect();
        operate = 0x03;
//        ab_mate_device_reset_do();
        bt_clr_all_link_info();
        func_cb.sta = FUNC_NULL;
        delay_5ms(6);
        WDT_RST();
    }
        else
    {
         spp_send_wrong_data(data[1],0x00,NULL,BT_ERROR_PARAMETER);
         return;
    }

    uint8_t response_data[1] = {operate};
    spp_send_data(CMD_DEVICE_OPERATION,0x01,response_data);
}

bool app_spp_rx_callback(uint8_t index, uint8_t ch, uint8_t *data, u16 len)
{
    if (ch == SPP_SERVICE_CH0) {
        if (len < 7 || data[0] != 0xFE ) {      //判断数据长度与起始符是否符合指令格式
            if(data[0]!=0xFE)
            {
            spp_send_wrong_data(data[1],0x00,NULL,BT_ERROR_INVALID_CMD);
            return false;
            }
            if(len<7){
            spp_send_wrong_data(data[1],0x00,NULL,BT_ERROR_LENGTH);
            return false;
            }
        }

        // 提取接收到的CRC（最后两个字节）
        uint16_t received_crc = (data[len-2] << 8) | data[len-1];
        // 计算接收数据的CRC（排除最后两个字节）
        uint16_t calculated_crc = _crc16(data, len-2);

        if (received_crc != calculated_crc) {   //判断提取的crc是否与计算的一致
            spp_send_wrong_data(data[1],0x00,NULL,BT_ERROR_CHECKSUM);
            return false; // CRC校验失败
        }

        if(len >= 7 && data[0] == 0xFE) {
        switch(data[1]){        //查看数据的第二个字节
            case CMD_GET_ELECTRICITY:
                printf("----------获取电量----------\n");
                get_elec(index,ch,data,len);    //调用获取电量函数
                break;

            case CMD_KEY_SWITCH:
                printf("----------按键修改开关----------\n");
                set_key(index,ch,data,len);
                break;

            case CMD_CALL_KEY_SWITCH:
                printf("----------通话按键修改开关----------\n");
                set_call_key(index,ch,data,len);
                break;

            case CMD_LISTENING_MODE:
                printf("----------聆听模式开关----------\n");
                listening_mode_setting(index,ch,data,len);
                break;

            case CMD_LOW_DELAY_MODE:
                printf("----------低延迟模式开关----------\n");
                low_delay_switch(index,ch,data,len);
                break;

            case CMD_BT_NAME_CHANGE:
                printf("----------蓝牙改名开关----------\n");
                bl_name(index,ch,data,len);
                break;

            case CMD_AUTO_SHUTDOWN:
                printf("----------自动关机开关----------\n");
                auto_down(index,ch,data,len);
                break;

            case CMD_DEVICE_OPERATION:
                printf("----------设备操作开关----------\n");
                operation_equipment(index,ch,data,len);
                break;

            default:
                spp_send_wrong_data(data[1],0x00,NULL,BT_ERROR_PARAMETER);
                return 0;
            }
        }
#if FOT_EN
        if(fot_app_connect_auth(data, len, FOTA_CON_SPP)){
            fot_recv_proc(data, len);
            return true;
        }
#endif
        if (app_test_cmd_process(data, len, 0)) {
            return true;
        }
        return app_ctrl_spp_rx_callback(index, data, len);
    } else if (ch == SPP_SERVICE_CH1){
        return app_ctrl_spp1_rx_callback(index, data, len);
    } else if (ch == SPP_SERVICE_CH2){
        return app_ctrl_spp2_rx_callback(index, data, len);
    }

    return true;
}
