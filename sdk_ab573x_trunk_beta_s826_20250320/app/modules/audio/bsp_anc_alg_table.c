#include "include.h"
#include "bsp_anc_alg_table.h"


#define QCONST32(x, bits)               ((s32)(.5+(x)*(((s32)1)<<(bits))))
#define CAL_FIX(x)                      ((int)(x * (1 << 27)))


///自研双MIC(FF+TALK)传统特征风噪检测
#if ANC_ALG_WIND_NOISE_FF_TALK_EN

#define SHIFT                       15

const dewind_dm_cb_t dewind_dm = {
    .db_en = 1,
    .filt_use = 1,
    .power_use_ff = 0,
    .danger_thr = QCONST32(-7.5,SHIFT),
	.distance = 20,
	.degree = 0,
	.wind_range = 20,
	.wind_Gcoh_sum_thr = 1200,
	.wind_enk1_thr = 170000,
	.wind_enk2_thr = QCONST32(-0.77, SHIFT),
	.ene_th1 = QCONST32(23.6, SHIFT),
	.ene_th2 = QCONST32(41.5, SHIFT),
	.energy_en = 1,
	.corr_thr = 16500,
	.time_down = 50,
	.time_up = 50,
	.pen_frame = 150,
	.wind_vaild_len = 43,
	.wind_vaild_end = 313,
};
#endif // ANC_ALG_WIND_NOISE_FF_TALK_EN

///自研单MIC(FF)降增噪
#if ANC_ALG_ASM_SIM_FF_EN
const asm_simple_cb_t asm_simple = {
    .bit_tun = 12,
    .time_up = 312*2,
    .time_down = 312,
    .power_thr = 100,
    .pen_frame = 100,
    .thresholds_1 = 480,
    .thresholds_2 = 15500,
    .left_alp = 29491,
    .right_alp = 36045,
    .double_thr_en = 1,
    .out_thr_1 = 480,
    .out_thr_2 = 4800,
    .out_thr_3 = 15500,
    .out_thr_4 = 15500,
    .db_en = 0,
    .ff_gain_buffer[0] = 0,
    .ff_gain_buffer[1] = 0,
    .ff_gain_buffer[2] = 0,
    .fb_gain_buffer[0] = 0,
    .fb_gain_buffer[1] = 0,
    .fb_gain_buffer[2] = 0,
};
#endif // ANC_ALG_ASM_SIM_FF_EN

///自研单MIC(FF)环境自适应ANC算法
#if ANC_ALG_ASM_FF_EN
const asm_simple_cb_t asm_cb = {
    .bit_tun = 12,
    .time_up = 312,
    .time_down = 312,
    .power_thr = 100,
    .pen_frame = 100,
    .thresholds_1 = 580,
    .thresholds_2 = 10200,
    .left_alp = 29491,
    .right_alp = 36045,
    .double_thr_en = 0,
    .out_thr_1 = 1500,
    .out_thr_2 = 7100,
    .out_thr_3 = 14200,
    .out_thr_4 = 80000,
    .db_en = 0,
    .ff_gain_buffer[0] = -20,
    .ff_gain_buffer[1] = -10,
    .ff_gain_buffer[2] = 0,
    .fb_gain_buffer[0] = -20,
    .fb_gain_buffer[1] = -10,
    .fb_gain_buffer[2] = 0,
};
#endif // ANC_ALG_ASM_FF_EN

///自研防啸叫(FF)
#if ANC_ALG_HOWLING_FF_EN
const howling_config_info_t howling_ff = {
    .frame_len = HOWLING_LEN,
    .mic_ancout_exchange = 1,
    .gainback = 20,
    .gainhold = 1000,
    .framestart = 20,
    .twsmodel = 0,
    .speed = HOWLING_SPEED,
    .ptprthrmic = -30,
    .ptprthrancout = -35,
    .gainlight = -10,
    .gainmedium = -15,
    .gaindeep = -24,
    .wndetect = 1,
    .numratio = 25,
    .paprnewpercent = 70,
    .paprnewharpercent = 80,
};
#endif // ANC_ALG_HOWLING_FF_EN

///自研单MIC(FF)AI风噪检测
#if ANC_ALG_AI_WN_FF_EN
const ai_wn_init_t ai_wn_ff = {
    .aiwn_mode      = 0,
    .time_down      = 150,
    .time_up        = 50,
    .pen_frame      = 1,
    .enr_en         = 1,
    .ene_th1        = 100000,
    .ene_th2        = 400000,
    .wind_vaild_len = 50,
    .wind_vaild_end = 200,
};
#endif // ANC_ALG_AI_WN_FF_EN

///自研单MIC(FF)瞬态噪声检测
#if ANC_ALG_LIMITER_FF_EN

#define LIMITER_FF_SHIFT                    15

const limiter_config_info_t limiter_ff = {
    .enable = 1,
	.gainback = 9,
	.ratio2to0 = 5,
	.ratio2to1 = 32,
	.ancoutmaxvalue = 32768,
	.ancoutmeanvalue = 256,
	.lowfreqratio = 95,
	.flatness = QCONST32(-4, LIMITER_FF_SHIFT),
	.gain1 = -5,
	.gain2 = -10,
	.gain3 = -20,
};
#endif // ANC_ALG_LIMITER_FF_EN

///自研单MIC(FF)动态音量算法
#if ANC_ALG_DYVOL_FF_EN

#define	DYVOL_FF_SHIFT					    15

const Dyvol_cb_t dyvol_ff = {
    .bit_tun = 5,
    .init_thr = 5,
    .enable = 1,
	.low_thr = QCONST32(-75, DYVOL_FF_SHIFT),
	.high_thr = QCONST32(-35, DYVOL_FF_SHIFT),
	.max_adjust_vol = QCONST32(40, DYVOL_FF_SHIFT),
	.min_adjust_vol = QCONST32(-40, DYVOL_FF_SHIFT),
	.alp = QCONST32(0.6, DYVOL_FF_SHIFT),
	.up_thr = 5,
	.down_thr = 5,
	.delat_tun = 10,
	.speed_up = 2,
	.speed_down = 2,
};
#endif // ANC_ALG_DYVOL_FF_EN

///自研单MIC(FF)AI风噪(小模型)检测
#if ANC_ALG_AI_WN_MINI_FF_EN
const ai_wn_init_t ai_wn_mini_ff = {
    .time_down      = 150,
    .time_up        = 50,
    .pen_frame      = 1,
    .enr_en         = 1,
    .ene_th1        = 100000,
    .ene_th2        = 400000,
    .wind_vaild_len = 50,
    .wind_vaild_end = 200,
};
#endif // ANC_ALG_AI_WN_MINI_FF_EN


AT(.anc_rodata.res.dvol_tbl)
const s16 dvol_tbl_Q15_step0P1db[ANC_GAIN_TBL_MAX_IDX] = {   //Q15, step: 0.1dB
    0x7fff, 0x7e88, 0x7d15, 0x7ba7, 0x7a3c, 0x78d6, 0x7774, 0x7616,
    0x74bc, 0x7366, 0x7214, 0x70c5, 0x6f7b, 0x6e34, 0x6cf1, 0x6bb2,
    0x6a76, 0x693e, 0x680a, 0x66d9, 0x65ac, 0x6482, 0x635b, 0x6238,
    0x6118, 0x5ffc, 0x5ee3, 0x5dcc, 0x5cba, 0x5baa, 0x5a9d, 0x5994,
    0x588d, 0x578a, 0x5689, 0x558c, 0x5491, 0x5399, 0x52a4, 0x51b2,
    0x50c3, 0x4fd6, 0x4eec, 0x4e05, 0x4d20, 0x4c3e, 0x4b5f, 0x4a82,
    0x49a7, 0x48d0, 0x47fa, 0x4727, 0x4657, 0x4589, 0x44bd, 0x43f3,
    0x432c, 0x4268, 0x41a5, 0x40e5, 0x4026, 0x3f6a, 0x3eb1, 0x3df9,
    0x3d43, 0x3c90, 0x3bde, 0x3b2f, 0x3a81, 0x39d6, 0x392c, 0x3885,
    0x37df, 0x373c, 0x369a, 0x35fa, 0x355c, 0x34bf, 0x3425, 0x338c,
    0x32f5, 0x325f, 0x31cc, 0x313a, 0x30aa, 0x301b, 0x2f8e, 0x2f03,
    0x2e79, 0x2df1, 0x2d6a, 0x2ce5, 0x2c62, 0x2bdf, 0x2b5f, 0x2ae0,
    0x2a62, 0x29e6, 0x296b, 0x28f2, 0x287a, 0x2803, 0x278e, 0x271a,
    0x26a7, 0x2636, 0x25c6, 0x2558, 0x24ea, 0x247e, 0x2413, 0x23a9,
    0x2341, 0x22d9, 0x2273, 0x220e, 0x21ab, 0x2148, 0x20e6, 0x2086,
    0x2027, 0x1fc8, 0x1f6b, 0x1f0f, 0x1eb4, 0x1e5a, 0x1e01, 0x1da9,
    0x1d52, 0x1cfd, 0x1ca8, 0x1c54, 0x1c01, 0x1baf, 0x1b5d, 0x1b0d,
    0x1abe, 0x1a70, 0x1a22, 0x19d6, 0x198a, 0x193f, 0x18f5, 0x18ac,
    0x1864, 0x181c, 0x17d6, 0x1790, 0x174b, 0x1706, 0x16c3, 0x1680,
    0x163e, 0x15fd, 0x15bd, 0x157d, 0x153e, 0x1500, 0x14c2, 0x1485,
    0x1449, 0x140e, 0x13d3, 0x1399, 0x135f, 0x1327, 0x12ef, 0x12b7,
    0x1280, 0x124a, 0x1214, 0x11df, 0x11ab, 0x1177, 0x1144, 0x1112,
    0x10e0, 0x10ae, 0x107d, 0x104d, 0x101d, 0x0fee, 0x0fbf, 0x0f91,
    0x0f63, 0x0f36, 0x0f0a, 0x0ede, 0x0eb2, 0x0e87, 0x0e5d, 0x0e32,
    0x0e09, 0x0de0, 0x0db7, 0x0d8f, 0x0d67, 0x0d40, 0x0d19, 0x0cf3,
    0x0ccd, 0x0ca7, 0x0c82, 0x0c5d, 0x0c39, 0x0c15, 0x0bf2, 0x0bcf,
    0x0bac, 0x0b8a, 0x0b68, 0x0b47, 0x0b26, 0x0b05, 0x0ae5, 0x0ac5,
    0x0aa5, 0x0a86, 0x0a67, 0x0a49, 0x0a2b, 0x0a0d, 0x09f0, 0x09d2,
    0x09b6, 0x0999, 0x097d, 0x0961, 0x0946, 0x092b, 0x0910, 0x08f5,
    0x08db, 0x08c1, 0x08a7, 0x088e, 0x0875, 0x085c, 0x0844, 0x082b,
    0x0813,
#if ANC_GAIN_TBL_EXT_EN
            0x07fc, 0x07e4, 0x07cd, 0x07b6, 0x07a0, 0x0789, 0x0773,
    0x075e, 0x0748, 0x0733, 0x071e, 0x0709, 0x06f4, 0x06e0, 0x06cc,
    0x06b8, 0x06a4, 0x0690, 0x067d, 0x066a, 0x0657, 0x0645, 0x0632,
    0x0620, 0x060e, 0x05fd, 0x05eb, 0x05da, 0x05c9, 0x05b8, 0x05a7,
    0x0596, 0x0586, 0x0576, 0x0566, 0x0556, 0x0546, 0x0537, 0x0528,
    0x0518, 0x050a, 0x04fb, 0x04ec, 0x04de, 0x04d0, 0x04c1, 0x04b3,
    0x04a6, 0x0498, 0x048b, 0x047d, 0x0470, 0x0463, 0x0456, 0x044a,
    0x043d, 0x0431, 0x0424, 0x0418, 0x040c, 0x0400, 0x03f5, 0x03e9,
    0x03de, 0x03d2, 0x03c7, 0x03bc, 0x03b1, 0x03a6, 0x039b, 0x0391,
    0x0386, 0x037c, 0x0372, 0x0368, 0x035e, 0x0354, 0x034a, 0x0341,
    0x0337, 0x032e, 0x0324, 0x031b, 0x0312, 0x0309, 0x0300, 0x02f7,
    0x02ef, 0x02e6, 0x02de, 0x02d5, 0x02cd, 0x02c5, 0x02bd, 0x02b5,
    0x02ad, 0x02a5, 0x029d, 0x0295, 0x028e, 0x0286, 0x027f, 0x0278,
    0x0270, 0x0269, 0x0262, 0x025b, 0x0254, 0x024d, 0x0247, 0x0240,
    0x0239, 0x0233, 0x022c, 0x0226, 0x0220, 0x021a, 0x0213, 0x020d,
    0x0207, 0x0201, 0x01fc, 0x01f6, 0x01f0, 0x01ea, 0x01e5, 0x01df,
    0x01da, 0x01d4, 0x01cf, 0x01ca, 0x01c4, 0x01bf, 0x01ba, 0x01b5,
    0x01b0, 0x01ab, 0x01a6, 0x01a1, 0x019d, 0x0198, 0x0193, 0x018f,
    0x018a, 0x0185, 0x0181, 0x017d, 0x0178, 0x0174, 0x0170, 0x016b,
    0x0167, 0x0163, 0x015f, 0x015b, 0x0157, 0x0153, 0x014f, 0x014b,
    0x0148, 0x0144, 0x0140, 0x013d, 0x0139, 0x0135, 0x0132, 0x012e,
    0x012b, 0x0127, 0x0124, 0x0121, 0x011d, 0x011a, 0x0117, 0x0114,
    0x0111, 0x010d, 0x010a, 0x0107, 0x0104, 0x0101, 0x00fe, 0x00fb,
    0x00f9, 0x00f6, 0x00f3, 0x00f0, 0x00ed, 0x00eb, 0x00e8, 0x00e5,
    0x00e3, 0x00e0, 0x00de, 0x00db, 0x00d8, 0x00d6, 0x00d4, 0x00d1,
    0x00cf, 0x00cc, 0x00ca, 0x00c8, 0x00c5, 0x00c3, 0x00c1, 0x00bf,
    0x00bd, 0x00ba, 0x00b8, 0x00b6, 0x00b4, 0x00b2, 0x00b0, 0x00ae,
    0x00ac, 0x00aa, 0x00a8, 0x00a6, 0x00a4, 0x00a2, 0x00a0, 0x009f,
    0x009d, 0x009b, 0x0099, 0x0098, 0x0096, 0x0094, 0x0092, 0x0091,
    0x008f, 0x008d, 0x008c, 0x008a, 0x0089, 0x0087, 0x0085, 0x0084,
    0x0082,
#endif // ANC_GAIN_TBL_EXT_EN
    0x0000,
};


#define STEREO_MIC                  0

#define ANC_ALG_WIND_NOISE_DM_CH    (ANC_ALG_MIC_FF | ANC_ALG_MIC_TALK << 4)
#define ANC_ALG_ASM_SIM_FF_CH       (ANC_ALG_MIC_FF)
#define ANC_ALG_HOWLING_FF_CH       (ANC_ALG_MIC_FF)
#define ANC_ALG_AI_WN_FF_CH         (ANC_ALG_MIC_FF)
#define ANC_ALG_LIMITER_FF_CH       (ANC_ALG_MIC_FF)
#define ANC_ALG_DYVOL_FF_CH         (ANC_ALG_MIC_FF)
#define ANC_ALG_AI_WN_MINI_FF_CH    (ANC_ALG_MIC_FF)
#define ANC_ALG_USER_CH             (ANC_ALG_MIC_FF)

AT(.rodata.anc_alg)
const anc_alg_comm_param_cb anc_alg_comm_param_tbl[] = {
/*  type                        mic_ch_cfg  pcm_interleave  alg_samples anc_dma sdadc_ch                    sdadc_samples    alg_param*/
#if ANC_ALG_WIND_NOISE_FF_TALK_EN
    {ANC_ALG_WIND_NOISE_FF_TALK,0,          0,              512,        0,      ANC_ALG_WIND_NOISE_DM_CH,   256,             (void*)&dewind_dm},
#endif // ANC_ALG_WIND_NOISE_FF_TALK_EN
#if ANC_ALG_ASM_SIM_FF_EN
    {ANC_ALG_ASM_SIM_FF,        0,          0,              256,        0,      ANC_ALG_ASM_SIM_FF_CH,      256,             (void*)&asm_simple},
#endif // ANC_ALG_ASM_SIM_FF_EN
#if ANC_ALG_HOWLING_FF_EN
    {ANC_ALG_HOWLING_FF,        0,          0,              HOWLING_LEN,1,      ANC_ALG_HOWLING_FF_CH,      HOWLING_LEN,     (void*)&howling_ff},
#endif // ANC_ALG_HOWLING_FF_EN
#if ANC_ALG_AI_WN_FF_EN
    {ANC_ALG_AI_WN_FF,          0,          0,              512,        0,      ANC_ALG_AI_WN_FF_CH,        256,             (void*)&ai_wn_ff},
#endif // ANC_ALG_AI_WN_FF_EN
#if ANC_ALG_LIMITER_FF_EN
    {ANC_ALG_LIMITER_FF,        0,          0,              256,        1,      ANC_ALG_LIMITER_FF_CH,      256,             (void*)&limiter_ff},
#endif // ANC_ALG_LIMITER_FF_EN
#if ANC_ALG_DYVOL_FF_EN
    {ANC_ALG_DYVOL_FF,          0,          0,              512,        0,      ANC_ALG_DYVOL_FF_CH,        256,             (void*)&dyvol_ff},
#endif // ANC_ALG_DYVOL_FF_EN
#if ANC_ALG_ASM_FF_EN
    {ANC_ALG_ASM_FF,            0,          0,              256,        0,      ANC_ALG_ASM_SIM_FF_CH,      256,             (void*)&asm_cb},
#endif // ANC_ALG_ASM_FF_EN
#if ANC_ALG_AI_WN_MINI_FF_EN
    {ANC_ALG_AI_WN_MINI_FF,     0,          0,              256,        0,      ANC_ALG_AI_WN_MINI_FF_CH,   256,             (void*)&ai_wn_mini_ff},
#endif // ANC_ALG_AI_WN_MINI_FF_EN
#if ANC_ALG_DUMP_EN && ANC_ALG_DUMP_FOR_ANC_MODE
    {ANC_ALG_DUMP_TYPE,         0,          0,              256,        1,      0,                          256,             0},
#endif // ANC_ALG_DUMP_EN
#if ANC_ALG_USER_EN
    {ANC_ALG_USER,              0,          0,              256,        0,      ANC_ALG_USER_CH,            256,             0},
#endif // ANC_ALG_USER_EN
};


s8 bsp_anc_alg_get_param_idx_by_type(u8 type)
{
    int total = sizeof(anc_alg_comm_param_tbl) / sizeof(anc_alg_comm_param_cb);
//    printf("total %d %d %d\n", total, sizeof(anc_alg_comm_param_tbl), sizeof(anc_alg_comm_param_cb));
    for (int i = 0; i < total; i++) {
        if (type == anc_alg_comm_param_tbl[i].type) {
            return i;
        }
    }
    return -1;
}
