#include "include.h"
#include "func.h"
#include "func_usbdev.h"

#if FUNC_USBDEV_EN

f_ude_t f_ude;

uint8_t usb_det_ver_sel     = USB_DET_VER_SEL;

uint8_t uac_ver_sel         = UAC_VER_SEL;
uint8_t cfg_desc_cfg_type   = CFG_DESC_CFG_TYPE;
uint8_t cfg_usb_maxpower    = CFG_USB_MAXPOWER;
uint8_t cfg_get_conf_len    = CFG_GET_CONF_LEN;
uint8_t usb_driver_max_en   = USB_DRIVER_MAX_EN;
uint8_t udm_vol_default_sel = UDM_VOL_DEFAULT_SEL;
uint8_t uda_balance_vol_en  = UDA_BALANCE_VOL_EN;

uint8_t usb_spk_spl_en      = USB_SPK_SPL_EN;
uint8_t usb_spk_bits_en     = USB_SPK_BITS_EN;
uint8_t usb_spk_sync_mode_en= USB_SPK_SYNC_MODE_EN;

uint8_t usb_mic_dch_en      = USB_MIC_DCH_EN;
uint8_t usb_mic_spl_en      = USB_MIC_SPL_EN;

#if UDE_MIC_EN
uint8_t usb_mic_bits_en     = USB_MIC_BITS_EN;
#endif

AT(.text.func.usbdev)
void ude_mic_start(uint mic_bits)
{
    audio_path_init(AUDIO_PATH_USBMIC);
    audio_path_start(AUDIO_PATH_USBMIC);
}

AT(.text.func.usbdev)
void ude_mic_stop(void)
{
    audio_path_exit(AUDIO_PATH_USBMIC);
}

u8 ude_get_sys_volume(void)
{
    return f_ude.db_level;
}

u8 ude_get_sys_vol_max(void)
{
    return VOL_MAX;
}

AT(.usbdev.com)
void ude_set_sys_volume(u8 level)
{
    if (f_ude.db_level != level) {
        f_ude.db_level = level;
        msg_enqueue(EVT_UDE_SET_VOL);
    }
}

//系统音量mute与usb mute同步
AT(.usbdev.com)
void ude_set_sys_mute(u8 sys_mute)
{
    if (sys_cb.mute != sys_mute) {
        msg_enqueue(EVT_UDE_SET_MUTE);
    }
}

//usb左右声道均衡
AT(.usbdev.com)
void uda_set_balance_vol(u8 db_level_l, u8 db_level_r)
{
#if UDA_BALANCE_VOL_EN
    if (f_ude.db_level_l != db_level_l || f_ude.db_level_r != db_level_r) {
        f_ude.db_level_l = db_level_l;
        f_ude.db_level_r = db_level_r;
        msg_enqueue(EVT_UDE_SET_VOL_L_R);
    }
#endif
}

#if UDE_STORAGE_EN
AT(.text.func.usbdev)
void ude_sdcard_switch(u8 dev)
{
//    printf("%s, %d, %d\n", __func__, f_ude.cur_dev, dev);
    if (f_ude.cur_dev != dev) {
        ude_sd_remove();
        f_ude.cur_dev = dev;
        fsdisk_callback_init(f_ude.cur_dev);
        f_ude.dev_change = 1;
    } else {
        sd0_init();
    }
}

AT(.text.func.usbdev)
void ude_sdcard_change_process(void)
{
    static u8 cnt_s = 0;
    if (f_ude.dev_change) {
        cnt_s++;
        if (cnt_s >= 5) {
            f_ude.dev_change = 0;
            sd0_init();
        }
    } else {
        cnt_s = 0;
    }
}
#endif // UDE_STORAGE_EN

void func_usbdev_insert(u8 func_sta)
{
    func_cb.sta = FUNC_USBDEV;
}

void func_usbdev_remove(u8 func_sta)
{
    if(func_cb.curr == FUNC_USBDEV) {
        func_cb.sta = func_cb.last;
    }
}

AT(.text.func.usbdev)
void func_usbdev_process(void)
{
    func_process();
    usb_device_process();
    f_ude.rw_sta = sd0_get_rw_sta();
}

static void func_usbdev_enter(void)
{
    memset(&f_ude, 0, sizeof(f_ude));
    f_ude.db_level = bsp_volume_vol2lev(sys_cb.vol);
    f_ude.vol = sys_cb.vol;         //restore system volume
    if (!dev_is_online(DEV_USBPC)) {
        func_cb.sta = FUNC_NULL;
        return;
    }

    f_ude.cur_dev = DEV_SDCARD;
    f_ude.dev_change = 0;
    func_usbdev_enter_display();
    led_idle();

    ude_info_init();
    cfg_get_conf_len = CFG_GET_CONF_LEN;
    udm_vol_default_sel = UDM_VOL_DEFAULT_SEL & 0x3;

#if WARNING_FUNC_USBDEV
    bsp_res_play(RES_IDX_PC_MODE);
#endif // WARNING_FUNC_USBDEV

#if UDE_SPEAKER_EN
    adpll_spr_set(DAC_OUT_96K);
    dac_spr_set(DAC_OUT_96K);     	//samplerate 96K
    DACDIGCON0 |= BIT(6);           //Src0 Sample Rate Synchronization Enable
    dac_fade_in();
    aubuf0_dma_init();
#endif // UDE_SPEAKER_EN

#if UDE_STORAGE_EN
    if (dev_is_online(DEV_SDCARD) || dev_is_online(DEV_SDCARD1)) {
        if (dev_is_online(DEV_SDCARD)) {
            f_ude.cur_dev = DEV_SDCARD;
        } else if (dev_is_online(DEV_SDCARD1)) {
            f_ude.cur_dev = DEV_SDCARD1;
        }
        fsdisk_callback_init(f_ude.cur_dev);
        fs_mount();
    }
#endif // UDE_STORAGE_EN
    usb_device_enter(UDE_ENUM_TYPE);
    sys_cb.ude_flag = true;
}

static void func_usbdev_exit(void)
{
    sys_cb.ude_flag = false;
    usb_device_exit();
    func_usbdev_exit_display();
#if UDE_SPEAKER_EN
    DACDIGCON0 &= ~BIT(6);
    adpll_spr_set(DAC_OUT_SPR);
    sys_cb.vol = f_ude.vol;         //recover system volume
    bsp_change_volume(sys_cb.vol);
    dac_fade_out();
#endif // UDE_SPEAKER_EN
#if UDE_STORAGE_EN
    if (dev_is_online(DEV_SDCARD) || dev_is_online(DEV_SDCARD1)) {
        sd0_stop(1);
    #if I2C_MUX_SD_EN
        sd0_go_idle_state();
    #endif
    }
#endif // UDE_STORAGE_EN
    func_cb.last = FUNC_USBDEV;
}

AT(.text.func.usbdev)
void func_usbdev(void)
{
    printf("%s\n", __func__);

    func_usbdev_enter();

    while (func_cb.sta == FUNC_USBDEV) {
        func_usbdev_process();
        func_usbdev_message(msg_dequeue());
        func_usbdev_display();
    }

    func_usbdev_exit();
}
#else
AT(.text.func.usbdev)
void ude_mic_start(uint mic_bits){}
AT(.text.func.usbdev)
void ude_mic_stop(void){}
AT(.usbdev.com)
u8 ude_get_sys_volume(void){return 0;}
AT(.usbdev.com)
u8 ude_get_sys_vol_level(void){return 0;}
AT(.usbdev.com)
void ude_set_sys_volume(u8 vol){}
#endif // FUNC_USBDEV_EN
