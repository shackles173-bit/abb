/*
 *  bt_app.h
 *
 *  Created by shenpei on 2021-3-21.
 */
#ifndef __APP_H
#define __APP_H


//手机APP 控制协议相关接口
#if AB_MATE_APP_EN
#include "ab_mate/ab_mate_app.h"
    #define app_ctrl_gatt_init()                         ab_mate_gatt_app_init()
    #define app_ctrl_ble_disconnect_callback()           ab_mate_ble_disconnect_callback()
    #define app_ctrl_ble_connect_callback()              ab_mate_ble_connect_callback()
    #define app_ctrl_process()                           ab_mate_process()
    #define app_ctrl_var_init()                          ab_mate_var_init()
    #define app_ctrl_init_do()                           ab_mate_init_do()
    #define app_ctrl_eq_set()                            ab_mate_eq_set_do()
    #define app_ctrl_enter_sleep()                       ab_mate_enter_sleep()
    #define app_ctrl_exit_sleep()                        ab_mate_exit_sleep()
    #define app_ctrl_need_wakeup()                       ab_mate_system_need_wakeup()
    #define app_ctrl_bt_evt_notice(a,b)                  ab_mate_bt_evt_notice(a,b)
    #define app_ctrl_ble_role_switch_get_data(a)         ab_mate_ble_role_switch_get_data(a)
    #define app_ctrl_ble_role_switch_set_data(a,b)       ab_mate_ble_role_switch_set_data(a,b)
    #define app_ctrl_sleep_mode_process()
    #define app_ctrl_tws_user_key_process(a)
    #define app_ctrl_id3_tag_process(a,b,c)
#elif LE_AB_LINK_APP_EN
#include "ab_link/ab_link.h"
    #define app_ctrl_gatt_init()                        ab_link_gatt_app_init()
    #define app_ctrl_ble_disconnect_callback()
    #define app_ctrl_ble_connect_callback()
    #define app_ctrl_process()                          ab_link_app_process()
    #define app_ctrl_var_init()
    #define app_ctrl_init_do()
    #define app_ctrl_eq_set()                            0
    #define app_ctrl_enter_sleep()
    #define app_ctrl_exit_sleep()
    #define app_ctrl_need_wakeup()                       ab_link_need_wakeup()
    #define app_ctrl_bt_evt_notice(a,b)
    #define app_ctrl_ble_role_switch_get_data(a)         0
    #define app_ctrl_ble_role_switch_set_data(a,b)       0
    #define app_ctrl_sleep_mode_process()
    #define app_ctrl_tws_user_key_process(a)
    #define app_ctrl_id3_tag_process(a,b,c)
#else
    #define app_ctrl_gatt_init()
    #define app_ctrl_ble_disconnect_callback()
    #define app_ctrl_ble_connect_callback()
    #define app_ctrl_process()
    #define app_ctrl_var_init()
    #define app_ctrl_init_do()
    #define app_ctrl_eq_set()                            0
    #define app_ctrl_enter_sleep()
    #define app_ctrl_exit_sleep()
    #define app_ctrl_need_wakeup()                       0
    #define app_ctrl_bt_evt_notice(a,b)
    #define app_ctrl_ble_role_switch_get_data(a)         0
    #define app_ctrl_ble_role_switch_set_data(a,b)       0
    #define app_ctrl_sleep_mode_process()
    #define app_ctrl_tws_user_key_process(a)
    #define app_ctrl_id3_tag_process(a,b,c)
#endif


#if AB_MATE_APP_EN
#include "ab_mate/ab_mate_app.h"
#ifdef AB_MATE_SPP_UUID
    #define app_ctrl_spp_disconnect_callback(a)
    #define app_ctrl_spp_connect_callback(a)
    #define app_ctrl_spp_rx_callback(a,b,c)              0

    #define app_ctrl_spp2_disconnect_callback(a)         ab_mate_spp_disconnect_callback(a)
    #define app_ctrl_spp2_connect_callback()             ab_mate_spp_connect_callback(a)
    #define app_ctrl_spp2_rx_callback(a,b,c)             ab_mate_receive_proc(a,AB_MATE_CON_SPP,b,c)
#else
    #define app_ctrl_spp_disconnect_callback(a)          ab_mate_spp_disconnect_callback(a)
    #define app_ctrl_spp_connect_callback(a)             ab_mate_spp_connect_callback(a)
    #define app_ctrl_spp_rx_callback(a,b,c)              ab_mate_receive_proc(a,AB_MATE_CON_SPP,b,c)

    #define app_ctrl_spp2_disconnect_callback(a)
    #define app_ctrl_spp2_connect_callback(a)
    #define app_ctrl_spp2_rx_callback(a,b,c)             0
#endif

    #define app_ctrl_spp1_disconnect_callback(a)
    #define app_ctrl_spp1_connect_callback(a)
    #define app_ctrl_spp1_rx_callback(a,b,c)             0
#else
    #define app_ctrl_spp_disconnect_callback(a)
    #define app_ctrl_spp_connect_callback(a)
    #define app_ctrl_spp_rx_callback(a,b,c)              0

    #define app_ctrl_spp1_disconnect_callback(a)
    #define app_ctrl_spp1_connect_callback(a)
    #define app_ctrl_spp1_rx_callback(a,b,c)             0

    #define app_ctrl_spp2_disconnect_callback(a)
    #define app_ctrl_spp2_connect_callback(a)
    #define app_ctrl_spp2_rx_callback(a,b,c)             0
#endif
// 通信协议命令码宏定义
#define CMD_GET_ELECTRICITY     0x03    // 获取电量
#define CMD_KEY_SWITCH          0x04    // 按键修改开关
#define CMD_CALL_KEY_SWITCH     0x05    // 通话按键修改开关
#define CMD_LISTENING_MODE      0x06    // 聆听模式开关
#define CMD_LOW_DELAY_MODE      0x09    // 低延迟模式开关
#define CMD_BT_NAME_CHANGE      0x0A    // 蓝牙改名开关
#define CMD_AUTO_SHUTDOWN       0x0D    // 自动关机开关
#define CMD_DEVICE_OPERATION    0x10    // 设备操作开关

//蓝牙模块错误码定义 (BT->APP)

#define BT_SUCCESS             0x00    // 接收正确，设置正确，无错误
#define BT_ERROR_INVALID_CMD   0x01    // 无效指令
#define BT_ERROR_LENGTH        0x02    // 数据长度错误
#define BT_ERROR_CHECKSUM      0x03    // 校验码错误
#define BT_ERROR_PARAMETER     0x04    // 参数错误
#define BT_ERROR_ENVIRONMENT   0x05    // 环境不具备，不能执行

//此处为自定义按键
#define MY_CLICK            0x01        //单击
#define MY_DOUBLE           0x02        //双击
#define MY_TRIPLE           0x03        //三击
#define MY_LONG             0x04        //长按

//自定义功能
#define FUNC_NO             0x00        //无功能
#define FUNC_PLAY_PAUSE     0x01        //播放暂停
#define FUNC_LAST           0x02        //上一曲
#define FUNC_NEXT           0x03        //下一曲
#define FUNC_INCREASE       0x04        //音量加
#define FUNC_DECREASE       0x05        //音量减
#define FUNC_ASSISTANT      0x06        //语音助手
#define FUNC_MODE           0x07        //模式切换


// 定义结构体
typedef struct {
    uint8_t sk_bt;           // 按键类型
    uint8_t sk_act;          // 动作类型
    uint8_t sk_func;       // 功能定义
} ButtonConfig;

// 声明全局变量数组
extern ButtonConfig btconfigs[];

//此处为自定义按键
#define MY_CLICK2            0x01        //单击
#define MY_DOUBLE2           0x02        //双击
#define MY_TRIPLE2           0x03        //三击
#define MY_LONG2             0x04        //长按

//自定义通话按键
#define FUNC_ANSWER         0x01        //接听
#define FUNC_HANG_UP        0x02        //挂断
#define FUNC_ACCESS         0x03        //拒接
#define FUNC_NO2             0x00        //无功能
#define FUNC_DEFAULT       0x08        //默认

typedef struct {
    u8 call_bt;
    u8 call_act;
    u8 call_func;
}CallConfig;

extern CallConfig callconfigs[];

u16 get_spp_mtu_size(void);
bool app_test_cmd_process(u8 *ptr, u16 size, u8 type);
bool ble_fot_send_packet(u8 *buf, u8 len);

#include "app_fota/app_fota.h"

void app_ble_connect_callback(void);
void app_ble_disconnect_callback(void);
void app_process(void);
void app_var_init(void);
void app_gatt_init(void);
void app_init_do(void);
u8 app_eq_set(void);
void app_enter_sleep(void);
void app_exit_sleep(void);
bool app_need_wakeup(void);
void app_bt_evt_notice(uint evt, void *params);
uint16_t app_ble_role_switch_get_data(uint8_t *data_ptr);
uint16_t app_ble_role_switch_set_data(uint8_t *data_ptr, uint16_t len);
void app_sleep_mode_process(void);
void app_tws_user_key_process(uint32_t *opcode);
void app_tws_connect_callback(void);
void app_tws_disconnect_callback(void);
void app_spp_connect_callback(uint8_t index, uint8_t ch);
void app_spp_disconnect_callback(uint8_t index, uint8_t ch);
bool app_spp_rx_callback(uint8_t index, uint8_t ch, uint8_t *data, u16 len);
#endif // __APP_H
