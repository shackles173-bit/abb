#include "include.h"
#include "func.h"
#include "func_bt_hid.h"

AT(.text.bthid)
bool is_bthid_mode(void)
{
#if BT_HID_EN
    if ((sys_cb.bthid_mode) && (xcfg_cb.func_bthid_en)) {
        return true;
    }
#endif
    return false;
}

#if FUNC_BTHID_EN

void func_bt_hid_warning(void)
{
    if(func_bt_chkclr_warning(BT_WARN_DISCON)) {
#if WARNING_BT_DISCONNECT
        uint idx = WARNING_BTHID_CONN? RES_IDX_DISCON_HID : RES_IDX_DISCONNECT;
        bsp_res_play(idx);
#endif // WARNING_BT_DISCONNECT
    }

	if(func_bt_chkclr_warning(BT_WARN_CON)) {
#if WARNING_BT_CONNECT
        uint idx = WARNING_BTHID_CONN? RES_IDX_CONN_HID : RES_IDX_CONNECTED;
        bsp_res_play(idx);
#endif
    }
}

AT(.text.func.bt)
static void func_bthid_process(void)
{
    func_process();
    func_bt_status();

    if(sleep_process(bt_is_sleep)) {
        f_bt.disp_status = 0xff;
    }
}

AT(.text.func.bt)
static void func_bthid_enter(void)
{
    sys_cb.bthid_mode = 1;
    dis_auto_pwroff();
    led_bt_init();
    func_bt_enter_display();

#if BT_BACKSTAGE_EN
    if (f_bt.disp_status >= BT_STA_CONNECTED) {
        bt_release(1);
        bt_off();
    }
#endif

#if WARNING_FUNC_BT
    bsp_res_play(RES_IDX_CAMERA_MODE);
#endif // WARNING_FUNC_BT

#if !BT_BACKSTAGE_EN
    bsp_bt_init();
#endif
    f_bt.disp_status = 0xff;

#if BT_PWRKEY_5S_DISCOVER_EN
    if(bsp_bt_pwrkey5s_check()) {
        func_bt_disp_status();
        bsp_res_play(RES_IDX_PAIRING);
    } else {
        func_bt_disp_status();
#if WARNING_BT_PAIR
        if (xcfg_cb.warning_bt_pair) {
            bsp_res_play(RES_IDX_PAIRING);
        }
#endif // WARNING_BT_PAIR
    }
#endif
}

AT(.text.func.bt)
static void func_bthid_exit(void)
{
    dac_fade_out();
    func_bt_exit_display();
    bt_release(1);
    bt_off();
    func_cb.last = FUNC_BTHID;
    sys_cb.bthid_mode = 0;
#if BT_BACKSTAGE_EN
    bsp_bt_init();
#endif
}

AT(.text.func.bt)
void func_bthid(void)
{
    if (!xcfg_cb.func_bthid_en) {
        func_cb.sta = FUNC_NULL;
        func_cb.last = FUNC_BTHID;
        return;
    }

    printf("%s\n", __func__);

    func_bthid_enter();

    while (func_cb.sta == FUNC_BTHID) {
        func_bthid_process();
        func_bthid_message(msg_dequeue());
        func_bt_display();
    }

    func_bthid_exit();
}

#endif //FUNC_BTHID_EN
