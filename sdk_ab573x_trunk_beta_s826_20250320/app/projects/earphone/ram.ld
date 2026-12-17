//-----------------------------------------------------------------------------------
//  Created by zoro on 2024-5-22.
//
//  代码、常量、变量分段命名规则
//
//  格式: .seg.module.xxx
//      [seg    ] 声明段功能，例如.text, .bss, .data等
//      [module ] 声明所属模块，例如.text.dac, .text.adc等
//      [xxx    ] 声明模块功能，例如.text.dac.init, .text.dac.exit, .text.dac.proc.v1
//
//  [seg] 默认规则
//  .com_text.module.xxx        公共区代码段
//  .com_rodata.module.xxx      公共区常量
//  .text.module.xxx            flash代码段（默认放flash，也可以在ram.ld指定到RAM）
//  .rodata.module.xx           flash常量（默认放flash，也可以在ram.ld指定到RAM）
//  .data.module.xx             有初值的变量（公共区）
//  .bss.module.xx              无初值的变量（公共区）
//  .buf.module.xx              无初值的buffer（默认放公共区，也可以在ram.ld指定RAM空间）
//-----------------------------------------------------------------------------------

#include "config.h"

ENTRY(_start)

//Define the flash max size
__max_flash_size = FLASH_CODE_SIZE;

__base = 0x10000000;

// retention RAM
__cache_stack_vma   = 0x10600;  //for loader
__cache_stack_size  = 512;      //for loader
__stack_vma         = 0x10800;
__stack_ram_size    = 2k;
__comm_vma          = __stack_vma + __stack_ram_size;
__comm_ram_size     = 124k;


// non retention RAM
__cram_vma          = 0x30000;
__cram_size         = 112k;
__aram_vma          = 0x100000;
__aram_size         = 20k;

__dram_vma          = 0x108000;
__dram_size         = 0x4600;
__eram_vma          = 0x107000;
__eram_size         = 0xa00;
__nrram_vma         = 0x105000;
__nrram_size        = 2400;


//-----------------------------------------------------------------------------------
//cram复用段

//1.1 FM/AUX/SPEAKER
__func_overlap_vma      = __cram_vma;
__func_overlap_size     = __cram_size;


//1.2和1.3公共部分
__comm_overlap_vma      = __cram_vma;
__comm_overlap_size     = __cram_size;


//1.2 MUSIC_IO/MUSIC_A2DP公共部分

//1.2.1 MUSIC_IO(MP3/WMA/FLAC)
__msc_overlap_vma       = __comm_overlap_vma;
__msc_overlap_size      = 15k;
__msc_comm_vma          = __msc_overlap_vma + __msc_overlap_size;
__msc_comm_size         = __comm_overlap_size - __msc_overlap_size;

//1.2.2 MUSIC_A2DP(SBC/AAC/LHDC/LDAC)
__a2dp_overlap_vma      = __comm_overlap_vma;
__a2dp_overlap_size     = 38k;
__a2dp_comm_vma         = __a2dp_overlap_vma + __a2dp_overlap_size;
__a2dp_comm_size        = __comm_overlap_size - __a2dp_overlap_size;

//1.3 SCO
__sco_comm_vma          = __comm_overlap_vma;
__sco_comm_size         = __comm_overlap_size;


//1.4 USBDEV
__usbdev_overlap_vma    = __cram_vma;
__usbdev_overlap_size   = __cram_size;


MEMORY
{
    init                : org = __base,                 len = 512
    flash(rx)           : org = __base + 512,           len = __max_flash_size
    comm(rx)            : org = __comm_vma,             len = __comm_ram_size
    stack               : org = __stack_vma,            len = __stack_ram_size
    boot                : org = __cache_stack_vma,      len = __cache_stack_size

    aram                : org = __aram_vma,             len = __aram_size
    dram                : org = __dram_vma,             len = __dram_size
    eram                : org = __eram_vma,             len = __eram_size
    nrram               : org = __nrram_vma,            len = __nrram_size

    //MUSIC
    msc_mp3_comm(rx)    : org = __msc_overlap_vma,      len = __msc_overlap_size
    msc_wma_comm(rx)    : org = __msc_overlap_vma,      len = __msc_overlap_size
    msc_aac_comm(rx)    : org = __msc_overlap_vma,      len = __msc_overlap_size
    msc_flac_comm(rx)   : org = __msc_overlap_vma,      len = __msc_overlap_size
    msc_wav_comm(rx)    : org = __msc_overlap_vma,      len = __msc_overlap_size
    msc_ape_comm(rx)    : org = __msc_overlap_vma,      len = __msc_overlap_size
    msc_comm            : org = __msc_comm_vma,         len = __msc_comm_size

    //A2DP
    a2dp_ldac_comm(rx)  : org = __a2dp_overlap_vma,     len = __a2dp_overlap_size
    a2dp_lhdc_comm(rx)  : org = __a2dp_overlap_vma,     len = __a2dp_overlap_size
    a2dp_aac_comm(rx)   : org = __a2dp_overlap_vma,     len = __a2dp_overlap_size
    a2dp_comm(rx)       : org = __a2dp_comm_vma,        len = __a2dp_comm_size

    //SCO
    sco_comm(rx)        : org = __sco_comm_vma,         len = __sco_comm_size

    //FM/AUX/SPEAKER/I2S/SPDIF
    func_comm(rx)       : org = __func_overlap_vma,     len = __func_overlap_size

    //USBDEV
    usbdev_comm(rx)     : org = __usbdev_overlap_vma,   len = __usbdev_overlap_size
}

SECTIONS
{
    .init : {
        *(.reset)
    } > init

    .data_cpu (NOLOAD) : {
        *(.buf.cpu_regs)
    } > boot

    .code_comm : {
        __vertor_vma = .;
        *(.vector)
        *(.com_text*)
        *(.piano_com*)
        *debug.o(.rodata*)
        *(.com_rodata*)
        *(.data*)
        *(.sdata*)
        *(.plt)
        . = ALIGN(512);
    } > comm AT > flash

//-----------------------------------------------------------------------------------
//EFFECT

//-----------------------------------------------------------------------------------
//A2DP和SCO公共部分
    .dram_sbc __dram_vma (NOLOAD) : {
        *(.sbc_decram_buf)
        . = 0xe00;
        *(.sbcbuf*)

        *(.tsco_cache)
        *(.sco_cache*)
        *(.sco_data*)
        *(.sco_hci)
        *(.plc_buf)
        *(.plc_data)
        *(.sbcenc.buf)
        *(.sco_dump*)
    } > dram

//-----------------------------------------------------------------------------------
//A2DP
    __effect_comm_vma = __a2dp_comm_vma;
    .code_effect : {
        *(.effect_rodata*)
        *(.effect_text*)
        . = ALIGN(4);
    } > a2dp_comm AT > flash

    __anc_comm_vma = __effect_comm_vma + SIZEOF(.code_effect);
    .code_anc : {
        *(.anc_rodata*)
        *(.anc_text*)
        *(.sndp_sae_rodata*)
        *(.sndp_sae_text*)
        . = ALIGN(4);
    } > a2dp_comm AT > flash

    .data_anc (NOLOAD) : {
        __buf_anc_start = .;
        *(.anc_data*)
        *(.anc_buff*)
        *(.sndp_sae_buf*)
        __buf_anc_end = .;
    } > a2dp_comm
    __buf_anc_size = __buf_anc_end - __buf_anc_start;

    .data_ttp (NOLOAD) : {
        __buf_ttp_start = .;
        *(.ttp_data*)
        __buf_ttp_end = .;
    } > a2dp_comm
    __buf_ttp_size = __buf_ttp_end - __buf_ttp_start;

    .data_a2dp (NOLOAD) : {
        *(.a2dp_play)
        *(.a2dp_cache1)
        *(.codecs_buf.*)

        *(.anc_dbg_buf)
        *(.effect_buf*)
        *(.effect_exbuf*)
        *(.vad*)
    } > a2dp_comm

    .data_a2dp1 __aram_vma (NOLOAD) : {
        *(.a2dp_cache)
        *(.a2dp_play.bb.acl)
    } > aram

//AAC
//    .code_a2dp_aac : {
//        __code_start_aacdec = .;
//        *(.aacdec*)
//        __code_end_aacdec = .;
//    } > a2dp_aac_comm AT > flash

    .data_a2dp_aac (NOLOAD) : {
        *(.aac_buf*)
    } > a2dp_aac_comm

    .dram_aac __dram_vma (NOLOAD) : {
        *(.aac_decram_buf)
        *(.aac_cache*)
    } > dram

//LDAC
    .code_a2dp_ldac : {
        *(.text.ldac.dec.*)
        *(.rodata.ldac.dec.*)
        . = ALIGN(4);
    } > a2dp_ldac_comm AT > flash

    .dram_ldac __dram_vma (NOLOAD) : {
        *(.ldac_buf.out)
    } > dram



//-----------------------------------------------------------------------------------
//SCO
    .data_sco_alg (NOLOAD) : {
        *(.nr_buf*)
        *(.buf.aec.hnl)
        *(.agc_buf*)
        . = ALIGN(4);
        __sco_overlap_vma = .;      //overlap start addr
    } > sco_comm

    .code_sco_dnn __sco_overlap_vma : {
        *(.rodata.dnn.*)
        *(.text.dnn.*)
        . = ALIGN(4);
    } > sco_comm AT > flash

    .data_dnn (NOLOAD) : {
        *(.dnn_buf*)
    } > sco_comm


    .code_sco_ains __sco_overlap_vma : {
        *(.rodata.ains*)
        *(.text.ains*)
        . = ALIGN(4);
    } > sco_comm AT > flash

    .data_sco_ains (NOLOAD) : {
        *(.ains_buf*)
    } > sco_comm

    .code_sco_dmdnn __sco_overlap_vma : {
        *(.rodata.dmdnn.*)
        *(.text.dmdnn.*)
        . = ALIGN(4);
    } > sco_comm AT > flash

    .data_sco_dmdnn (NOLOAD) : {
        *(.dmdnn_data*)
    } > sco_comm

    .code_sco_aiaec __sco_overlap_vma : {
        *(.rodata.aiaec.*)
        *(.text.aiaec.*)
        . = ALIGN(4);
    } > sco_comm AT > flash

    .data_sco_aiaec (NOLOAD) : {
        *(.aiaec_buf*)
    } > sco_comm

    .data_aec __aram_vma (NOLOAD) : {
        *(.aec_buf)
    } > aram
//-----------------------------------------------------------------------------------
//MUSIC
    .data_music (NOLOAD) : {
        *(.avio_buf)
        *(.diskio_buf)
        *(.pff.buf)
        *(.fname.buf)
        *(.pff_buf*)
    } > msc_comm

    .data_mp3enc (NOLOAD) : {
        *(.mp3_enc_buf.pcm)
        *(.anc_res2_buf)
    } > msc_comm

    .aram_music __aram_vma (NOLOAD) : {
        *(.mp3buf.dec)
        . = 0x1000;
        *(.stm_buf)
        . = 0x2000;
        *(.udev_buf*)
        *(.usb_buf*)
        *(.mp3_id3_buf)
        *(.lrc_buf*)
        *(.fnav_buf)
        *(.pff.scan.tempbuf)
        . = 0x4800;
    } > aram

    .aram_flac __aram_vma (NOLOAD) : {
        . = 0x3800;
        *(.flac_decoded_buf)
        . = 0x5000;
    } > aram

    .aram_wma __aram_vma (NOLOAD) : {
        . = 0x3800;
        *(*wma_coefs_buf0)
        *(.wma_coefs_buf)
        *(.wma_ctx_buf)
        *(.wma_wincb_buf)
        *(.wma_id3_buf)
        . = 0x5000;
    } > aram

    .aram_sbcio __aram_vma (NOLOAD) : {
        . = 0x3800;
        *(.sbcio_buf*)
        . = 0x5000;
    } > aram

    .aram_aacio __aram_vma (NOLOAD) : {
        . = 0x3800;
        *(.aacio_buf*)
        *(.m4a_buf*)
        . = 0x5000;
    } > aram

    .dram_mp3 __dram_vma (NOLOAD) : {
        . = 0x1000;
        *(.mp3_decram_buf)
        . = 0x4500;
    } > dram

    .dram_ape __dram_vma (NOLOAD) : {
        *(.apebuf.cb)
        *(.apebuf.filter)
        *(.apebuf.decode)
        *(.apebuf.seektbl)
        . = 0x3000;
    } > dram

    .dram_wma __dram_vma (NOLOAD) : {
        *(.wmabuf*)
        . = 0x3000;
    } > dram

    .dram_flac __dram_vma (NOLOAD) : {
        *(.flacbuf*)
        . = 0x3000;
    } > dram

    .dram_wav __dram_vma (NOLOAD) : {
        *(.wavbuf.dec)
        . = 0x3000;
    } > dram

    .dram_rec __dram_vma (NOLOAD) : {
        *(.karaok.rec)
        . = 0xD38;
    } > dram

//-----------------------------------------------------------------------------------
//USBDEV
    .dram_usb __dram_vma (NOLOAD) : {
        *(.usb.device.desc.buf)
        *(.ude.aubuf)
        . = 0x3000;
    } > dram

//-----------------------------------------------------------------------------------
//TEST
    .dram_upd __dram_vma (NOLOAD) : {
        . = 0x3800;
        *(.upd_ota*)
        *(.upd_buf*)
        . = 0x4500;
    } > dram

    .fcc_buf __aram_vma (NOLOAD) : {
        . = 0x1000;
        *(.fcc_buf.huart)
        . = 0x4c00;
        *(.test_buf)
    } > aram

    .eram_fot_qt __eram_vma (NOLOAD) : {
        *(.fot_data.buf)
        *(.qtest_buf)
        *(.epc.cb)
        . = 0xa00;
    } > eram

//-----------------------------------------------------------------------------------
//FM/AUX/SPEAKER/I2S/SPDIF
    .dram_spf __dram_vma (NOLOAD) : {
        *(.spf_buf*)
        . = 0x3000;
    } > dram

    .dram_i2s __dram_vma (NOLOAD) : {
        *(.i2s_buf*)
        . = 0x3000;
    } > dram

//-----------------------------------------------------------------------------------
    .flash : {
        __code_start_stream = .;
        *(.com_stream.text*)
        . = ALIGN(512);
        __code_end_stream = .;

        __code_start_sniff = .;
        *(.sniff*)
        . = ALIGN(512);
        __code_end_sniff = .;

        __code_start_btdec_com = .;
        *(.rodata.btdec*)
        *(.btdec*)
        . = ALIGN(512);
        __code_end_btdec_com = .;

        __code_start_mp3dec = .;
        *(.mp3dec*)
        . = ALIGN(512);
        __code_end_mp3dec = .;

        __code_start_sbcdec = .;
        *(.sbcdec*)
        *(.sbc_com*)
        . = ALIGN(512);
        __code_end_sbcdec = .;

        __code_start_aacdec = .;
        *(.aacdec*)
        . = ALIGN(512);
        __code_end_aacdec = .;

        __code_start_wsbcdec = .;
        *(.text.wsbc.asm)
        *(.text.wsbc.*)
        . = ALIGN(512);
        __code_end_wsbcdec = .;

        __code_start_wavdec = .;
        *(.wavdec*)
        . = ALIGN(512);
        __code_end_wavdec = .;

        __code_start_wmadec = .;
        *(.wmadec*)
        . = ALIGN(512);
        __code_end_wmadec = .;

        __code_start_apedec = .;
        *(.apedec*)
        . = ALIGN(512);
        __code_end_apedec = .;

        __code_start_flacdec = .;
        *(.flacdec*)
        . = ALIGN(512);
        __code_end_flacdec = .;

        __code_start_usbdev = .;
        *(.usbdev*)
        . = ALIGN(512);
        __code_end_usbdev = .;

        __code_start_wma_rlc44q = .;
        *(.wma_huff_rlc44q_table)
        . = ALIGN(512);
        __code_end_wma_rlc44q = .;

        __code_start_wma_rlc44o = .;
        *(.wma_huff_rlc44o_table)
        . = ALIGN(512);
        __code_end_wma_rlc44o = .;

        __code_start_wma_rlc16 = .;
        *(.wma_huff_rlc16_table)
        . = ALIGN(512);
        __code_end_wma_rlc16 = .;

        __code_start_sleep = .;
        *(.saradc_text*)
        *(.sleep_text*)
        . = ALIGN(512);
        __code_end_sleep = .;

        __code_start_charge = .;
        *(.text.charge*)
        *(.text.charge_box)
        *(.text.bsp.tkey)
        . = ALIGN(512);
        __code_end_charge = .;

        __code_start_bt_voice = .;
        *(.bt_voice*)
        *(.sco_mic_dnr*)
        . = ALIGN(512);
        __code_end_bt_voice = .;

        __code_start_pwrsave = .;
        *(.text.pwroff*)
        . = ALIGN(512);
        __code_end_pwrsave = .;

        __code_start_bb_test = .;
        *(.bb_test*)
        *(.bb_test_rodata*)
        . = ALIGN(512);
        __code_end_bb_test = .;

        __code_start_record = .;
        *(.com_rec*)
        . = ALIGN(512);
        __code_end_record = .;

        __code_start_mav = .;
        *(.text.mav*)
        *(.rodata.mav*)
        *(.text.pitch_shift*)
        *(.rodata.pitch_shift*)
        . = ALIGN(512);
        __code_end_mav = .;

        __code_start_update = .;
        *(.text.update*)
        . = ALIGN(512);
        __code_end_update = .;

        __code_start_huart = .;
        *(.com_huart*)
        . = ALIGN(512);
        __code_end_huart = .;

        __code_start_spdif = .;
        *(.spdif_text*)
        . = ALIGN(512);
        __code_end_spdif = .;

        __code_start_fota = .;
        *(.text.fot.cache*)
        . = ALIGN(512);
        __code_end_fota = .;

        __code_start_spiflash_id = .;
        *(.text.spiflash.*)
        . = ALIGN(512);
        __code_end_spiflash_id = .;

        __code_start_opus = .;
        *(.text.opus.asm)
        *(.text.opus.proc)
        *(.text.opus.ec_tell)
        *(.text.opus.entenc)
        *(.text.opus.mathops)
        *(.rodata.opus*)
        . = ALIGN(512);
        __code_end_opus = .;

        __code_start_vad = .;
        *(.vad_text*)
        . = ALIGN(512);
        __code_end_vad = .;

        __code_start_bts = .;
        *(.text.stk.tws.txreq*)
        *(.text.stk.l2cap.txreq*)
        . = ALIGN(512);
        *(.text.stk.tws.send*)
        . = ALIGN(512);
        *(.text.stk.tws.recv*)
        . = ALIGN(512);
        *(.text.stk.hci.tx*)
        . = ALIGN(512);
        *(.text.bts.hci.rx*)
        . = ALIGN(512);
        *(.text.stk.bt.acl.tx*)
        . = ALIGN(512);
        __code_end_bts = .;

        *(.irq_init.aligned)
        *(.text.qtest.process)
        *(.text.func.process)
        *(.text.charge_box.process)
        *(.text.ab_mate.process)
        *(.text.func.bt.process)
        *(.text.warning.proc*)
        . = ALIGN(512);
        *(.text.ble.chmap*)
        . = ALIGN(512);

        *(.text*)
        *(.rodata*)
        *(.srodata*)
        *(.rela*)
        LONG(0)
        . = ALIGN(512);

    } > flash

    .data_comm (NOLOAD) : {
        . = ALIGN(4);
        __heap_start = .;
        *(.mem_heap)
        __heap_end = .;

        __bss_start = .;
        *(COMMON)
        *(.bss*)
        *(.sbss*)
        *(.buf*)

        *(.dac_obuf*)
        *(.adc_buf*)
        *(.tkey_buf.debug)
        *(.wav_res_buf)
        *(.au0out_buf*)
        *(.sco_enc.obuf)
        __bss_end = .;

        ///bram
        __btmem_start = .;
        *(.btmem.bthw)
        *(.btmem*)
        *(.btmem.stack.sdp)
        *(.btmem.stack.spp)
        *(.btmem.stack.l2cap)
        *(.btmem.stack.hid*)

        *(.ble_cache*)
        *(.ble_buf*)
        *(.gfps*)
        *(.app.buf*)
        *(.fot_data.com*)
        __btmem_end = .;
    } > comm
    __btmem_size = __btmem_end - __btmem_start;
    __bss_size  = __bss_end - __bss_start;
    __heap_size = __heap_end - __heap_start;

//-----------------------------------------------------------------------------------
//待整理
    .dram_opus __dram_vma (NOLOAD) : {
        *(.opus_buf*)
        //. = 0x4500;
    } > dram

    //若是叠加播放，需要独立的ram
    .dram_tone __dram_vma (NOLOAD) : {
        *(.wsbc_buf*)
        *(.tone_buf*)
    } > dram

    .dram_eq_rec __dram_vma (NOLOAD) : {
        *(.eq_rec_buf)
        . = 0x1000;
    }  > dram

    .nrram_peri_nr __nrram_vma (NOLOAD) : {
        *(.peri_nr*)
    } > nrram

    .eram_mp3enc __eram_vma (NOLOAD) : {
        *(.mp3_enc_hwbuf)
        . = 0xa00;
    } > eram

    .eram_mp2enc __eram_vma (NOLOAD) : {
        *(.l2enc_buf.cb)
        . = 0xa00;
    } > eram
}

//stack
__irq_stack_start = __stack_vma;
__irq_stack_end = __stack_vma + __stack_ram_size;
__irq_stack_size = __stack_ram_size;

//Calc the lma
__bank_size = SIZEOF(.flash);
__comm_lma  = LOADADDR(.code_comm);
__comm_size = SIZEOF(.code_comm);
__data_size = SIZEOF(.data_comm);

//MUSIC & A2DP
__code_ldac_dec_vma       = __a2dp_overlap_vma;
__code_ldac_dec_lma       = LOADADDR(.code_a2dp_ldac);
__code_ldac_dec_size      = SIZEOF(.code_a2dp_ldac);
__code_effect_comm_vma    = __effect_comm_vma;
__code_effect_comm_lma    = LOADADDR(.code_effect);
__code_effect_comm_size   = SIZEOF(.code_effect);
__code_anc_comm_vma       = __anc_comm_vma;
__code_anc_comm_lma       = LOADADDR(.code_anc);
__code_anc_comm_size      = SIZEOF(.code_anc);

//SCO
__code_sco_comm_vma     = __sco_comm_vma;
__code_sco_dnn_vma      = __sco_overlap_vma;
__code_sco_dnn_lma      = LOADADDR(.code_sco_dnn);
__code_sco_dnn_size     = SIZEOF(.code_sco_dnn);
__code_sco_ains_vma     = __sco_overlap_vma;
__code_sco_ains_lma     = LOADADDR(.code_sco_ains);
__code_sco_ains_size    = SIZEOF(.code_sco_ains);
__code_sco_dmdnn_vma    = __sco_overlap_vma;
__code_sco_dmdnn_lma    = LOADADDR(.code_sco_dmdnn);
__code_sco_dmdnn_size   = SIZEOF(.code_sco_dmdnn);
__code_sco_aiaec_vma   = __sco_overlap_vma;
__code_sco_aiaec_lma   = LOADADDR(.code_sco_aiaec);
__code_sco_aiaec_size  = SIZEOF(.code_sco_aiaec);
