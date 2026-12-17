/*
 * 文件名称: toolkit_effect.c
 * 功能描述: toolkit工具在线调试音效
 ****************************************************************************************
 */

#include "include.h"
#include "toolkit.h"


#define XTP_EFFECT_FRAME_HEAD_TAG           12

#define TRACE_EN                0

#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#define TRACE_R(...)            print_r(__VA_ARGS__)
#else
#define TRACE(...)
#define TRACE_R(...)
#endif // TRACE_EN

#if EFFECT_DBG_ADJUST_IN_UART
extern u8 eq_rx_buf[EQ_BUFFER_LEN];
static u8 toolkit_tx_ack_buf[14] AT(.buf.toolkit);

AT(.text.toolkit)
void effect_tool_ack_err(void)
{
    //ACK 上位机应答
    memset(toolkit_tx_ack_buf, 0, 14);
}

AT(.text.toolkit)
static u8 toolkit_calc_check_sum(u8 *buf, u16 size)
{
    u32 i, sum = 0;
    for (i = 0; i < size; i++) {
        sum += buf[i];
    }
    return (u8)(-sum);
}

//在线调试与上位机交互处理相关
AT(.text.toolkit) WEAK
void toolkit_process(void)
{
//    print_r(eq_rx_buf, EQ_BUFFER_LEN);
    u8 tool_ack = 0;
    u16 size = little_endian_read_16(eq_rx_buf, 12);
    u32 cal_crc = calc_crc(eq_rx_buf, size+XTP_EFFECT_FRAME_HEAD_TAG, 0xffff);
    u32 res_crc = little_endian_read_16(eq_rx_buf, size+XTP_EFFECT_FRAME_HEAD_TAG);

    //ACK 上位机应答
    memset(toolkit_tx_ack_buf, 0, 14);
    memcpy(toolkit_tx_ack_buf, eq_rx_buf, 12);

    do {
        if (cal_crc != res_crc) {
            printf("-->CRC_ERROR %x %x\n", res_crc, cal_crc);
            tool_ack = 1;           //crc校验错误
            break;
        }

        if (0 == memcmp((char *)&eq_rx_buf[0], "CFG_########", 12)) {       //全部发送，检查链路是否一致
            if ((u32)little_endian_read_16(eq_rx_buf, 14) != ALL_MODE_NAME_SUM) {
                tool_ack = 1;       //与上位机链路不匹配
            }
            break;
        }

        //遍历所有模块并调用callback更新制定模块
        for(int i = 1; i < CFG_MAX; i++){
            if (0 == memcmp((char *)&eq_rx_buf[0],effect_info[i].effect_cfg_name, 12)) {
                while(music_effect_is_done()) {
                }

                printf("%s Online\n",effect_info[i].effect_cfg_name);
                if(effect_update_callback_tbl[i].effect_update_callback) {
                    effect_update_callback_tbl[i].effect_update_callback(eq_rx_buf,little_endian_read_16(eq_rx_buf, 12)+14,1);
                } else {
                    TRACE("%s NO INIT CALLBACK\n",effect_info[i].effect_cfg_name);
                }
                break;
            }

            if (i == CFG_MAX-1) {
                tool_ack = 1;       //名称错误，没有对应模块
            }
        }

    } while(0);


    toolkit_tx_ack_buf[12] = tool_ack;
    toolkit_tx_ack_buf[13] = toolkit_calc_check_sum(toolkit_tx_ack_buf, 13);

    tx_ack(toolkit_tx_ack_buf, 14);

    memset(eq_rx_buf, 0, EQ_BUFFER_LEN);
}

AT(.text.effect_adjust_by_tool_init)WEAK
void toolkit_init(void)
{
}

AT(.text.effect_adjust_by_tool_exit)WEAK
void toolkit_exit(void)
{

}
#endif
