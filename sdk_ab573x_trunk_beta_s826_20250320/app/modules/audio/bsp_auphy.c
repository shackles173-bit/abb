#include "include.h"

#if FPGA_EN

static u8 fuart_txbuf[48];
static const char str_phy_cmd_mic_ch[] = "#AUAMM\x00\x00*";
static const char str_phy_cmd_mic_gain[] = "#AUAMV\x00\x00\x00*";

AT(.text.fpga)
void fpga_uart_putchar(u8 auphy, char ch)
{
    if (auphy & BIT(0)) {
        while (!(FPGAUTCON & BIT(8)));
        FPGAUTDATA = ch;
    }
    if (auphy & BIT(1)) {
        while (!(FPGAUTCON2 & BIT(8)));
        FPGAUTDAT2 = ch;
    }
}

AT(.text.fpga)
void fpga_uart_putcs(u8 auphy, const void *buf, uint len)
{
    const char *txbuf = buf;
    while (len--) {
        fpga_uart_putchar(auphy, *txbuf++);
    }
}

////切换AUX, MIC功能
//AT(.text.fpga)
//void bsp_auphy_adc_mode(u8 auphy, u8 mode)
//{
//    fpga_uart_putchar(auphy, '#');
//    fpga_uart_putchar(auphy, 'A');
//    fpga_uart_putchar(auphy, 'U');
//    fpga_uart_putchar(auphy, 'M');
//    if (mode == 1) {
//        fpga_uart_putchar(auphy, 'A');
//    } else if (mode == 2) {
//        //左AUX单进双出
//        fpga_uart_putchar(auphy, 'B');
//    } else if (mode == 3) {
//        //右AUX单进双出
//        fpga_uart_putchar(auphy, 'C');
//    } else if (mode == 4) {
//        //右MIC
//        fpga_uart_putchar(auphy, 'R');
//    } else if (mode == 5) {
//        //双MIC
//        fpga_uart_putchar(auphy, 'S');
//    } else {
//        //左MIC
//        fpga_uart_putchar(auphy, 'M');
//    }
//    fpga_uart_putchar(auphy, '*');
//}
//
////开启VCMBUF
//AT(.text.fpga)
//void bsp_auphy_vcmbuf_en(void)
//{
//    u8 auphy = 1;
//    fpga_uart_putchar(auphy, '#');
//    fpga_uart_putchar(auphy, 'A');
//    fpga_uart_putchar(auphy, 'U');
//    fpga_uart_putchar(auphy, 'D');
//    fpga_uart_putchar(auphy, 'V');
//    fpga_uart_putchar(auphy, '1');
//    fpga_uart_putchar(auphy, '*');
//}

//vol：0~16
void bsp_auphy_set_dac_volume(u8 vol)
{
    u8 auphy = 1;
    fpga_uart_putchar(auphy, '#');
    fpga_uart_putchar(auphy, 'A');
    fpga_uart_putchar(auphy, 'U');
    fpga_uart_putchar(auphy, 'V');
    fpga_uart_putchar(auphy, 'V');  //多空了1byte
    fpga_uart_putchar(auphy, 'V');
    fpga_uart_putchar(auphy, vol);
    fpga_uart_putchar(auphy, '*');
}

void bsp_auphy_set_mic_analog_gain(u16 channel, u8 gain)
{
    u16 phy_ch = 0;
    u16 phy_num = 0;
    u8 micn = channel & 0xf;
    u8 micm = (channel >> 8) & 0xf;

    phy_ch |= micn > 0? ((0x0c << ((micn - 1) % 2) * 4)) : 0;   //对应queen phy的mic channel
    phy_ch |= micm > 0? ((0x0c << ((micm - 1) % 2) * 4)) : 0;

    if (micn == MIC0 || micn == MIC1 || micn == MIC4 ||
        micm == MIC0 || micm == MIC1 || micm == MIC4) {
        phy_num |= BIT(0);
    }
    if (micn == MIC2 || micn == MIC3 ||
        micm == MIC2 || micm == MIC3) {
        phy_num |= BIT(1);
    }

    u8 cmd_len = sizeof(str_phy_cmd_mic_gain) - 1;
    memcpy(fuart_txbuf, str_phy_cmd_mic_gain, cmd_len);
    fuart_txbuf[6] = phy_ch >> 8;
    fuart_txbuf[7] = phy_ch >> 0;
    fuart_txbuf[8] = gain;
    fpga_uart_putcs(phy_num, fuart_txbuf, cmd_len);
}

void audio_fpag_setup(u16 channel)
{
//    printf("channel: %x\n", channel);
    u8 cmd_len = sizeof(str_phy_cmd_mic_ch) - 1;
    memcpy(fuart_txbuf, str_phy_cmd_mic_ch, cmd_len);
    fuart_txbuf[6] = 0x0c;
    fuart_txbuf[7] = 0xcc;

    fpga_uart_putcs(3, fuart_txbuf, cmd_len);
}

AT(.text.fpga)
void fpga_uart_init(void)
{
    u32 uart_baud = 0;
    u32 sys_clk = get_sysclk_nhz();
    uart_baud = (((sys_clk + (115200 / 2)) / 115200) - 1);
    //audio phy 1
    FPGAUTBAUD = (uart_baud << 16) | uart_baud;
    FPGAUTCON |= BIT(7) | BIT(0);

    //audio phy 2
    FPGAUTBAUD2 = (uart_baud << 16) | uart_baud;
    FPGAUTCON2 |= BIT(7) | BIT(0);

    //printf("FPGAUTBAUD = %x, FPGAUTBAUD2 = %x\n",FPGAUTBAUD, FPGAUTBAUD2);

    fpga_uart_putcs(3, "#RESET*", 7);
}
#endif
