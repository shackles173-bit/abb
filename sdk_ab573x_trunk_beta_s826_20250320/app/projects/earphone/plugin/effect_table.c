#include "include.h"


const effect_update_callback_t effect_update_callback_tbl[CFG_MAX] = {

	[CFG_DAC_EQ]   = {music_dac_eq_effect_update_callback},
	[CFG_DAC_DRC]  = {music_dac_drc_effect_update_callback},
	[CFG_PRE_EQ]   = {music_pre_eq_effect_update_callback},
	[CFG_DY_EQ]    = {music_dy_eq_effect_update_callback},
	[CFG_MULT_DRC] = {music_multi_drc_effect_update_callback},
	[CFG_ALL_EQ]   = {music_all_eq_effect_update_callback},
	[CFG_ALL_DRC]  = {music_all_drc_effect_update_callback},
	[CFG_MSBC_EQ]  = {NULL},
	[CFG_MSBC_DRC] = {NULL},
	[CFG_CSVD_EQ]  = {NULL},
	[CFG_CSVD_DRC] = {NULL},
	[CFG_COUNTEQ]  = {music_dac_eq_effect_update_callback},
	[CFG_CLAS_EQ]  = {music_dac_eq_effect_update_callback},
	[CFG_POP_EQ]   = {music_dac_eq_effect_update_callback},
	[CFG_ROCK_EQ]  = {music_dac_eq_effect_update_callback},
	[CFG_JAZZ_EQ]  = {music_dac_eq_effect_update_callback},
};

const u8 effect_offset_tbl[EFFECT_IDX_MAX_NB] = {
	[EFFECT_IDX_LOC_MIC_EQ]     = CFG_MAX,
	[EFFECT_IDX_LOC_MIC_DRC]    = CFG_MAX,
	[EFFECT_IDX_LOC_MIC_MAGIC]  = CFG_MAX,
	[EFFECT_IDX_LOC_MIC_ECHO]   = CFG_MAX,
	[EFFECT_IDX_MIX_DRC]        = CFG_MAX,
	[EFFECT_IDX_MIX_EQ]         = CFG_MAX,
	[EFFECT_IDX_MIX_HOWL]       = CFG_MAX,

	[EFFECT_IDX_MSC_PRE_EQ]     = CFG_PRE_EQ,
	[EFFECT_IDX_MSC_DY_EQ]      = CFG_DY_EQ,
	[EFFECT_IDX_MSC_MULT_DRC]   = CFG_MULT_DRC,
	[EFFECT_IDX_MSC_ALL_EQ]     = CFG_ALL_EQ,
	[EFFECT_IDX_MSC_ALL_DRC]    = CFG_ALL_DRC,

	[EFFECT_IDX_MSC_NORMAL_EQ]  = CFG_DAC_EQ,
	[EFFECT_IDX_MSC_POP_EQ]     = CFG_POP_EQ,
	[EFFECT_IDX_MSC_ROCK_EQ]    = CFG_ROCK_EQ,
	[EFFECT_IDX_MSC_JAZZ_EQ]    = CFG_JAZZ_EQ,
	[EFFECT_IDX_MSC_CLASS_EQ]   = CFG_CLAS_EQ,
	[EFFECT_IDX_MSC_COUNTRY_EQ] = CFG_COUNTEQ,
	[EFFECT_IDX_MSC_DAC_DRC]    = CFG_DAC_DRC,

	[EFFECT_IDX_MSC_MSBC_EQ]    = CFG_MSBC_EQ,
	[EFFECT_IDX_MSC_MSBC_DRC]   = CFG_MSBC_DRC,
	[EFFECT_IDX_MSC_CSVD_EQ]    = CFG_CSVD_EQ,
	[EFFECT_IDX_MSC_CVSD_DRC]   = CFG_CSVD_DRC,
};

#if EQ_MODE_EN
const u8 eq_effect_idx_tbl[MUSIC_EQ_TBL_LEN] = {
	[0] = EFFECT_IDX_MSC_NORMAL_EQ,
	[1] = EFFECT_IDX_MSC_POP_EQ,
	[2] = EFFECT_IDX_MSC_ROCK_EQ,
	[3] = EFFECT_IDX_MSC_JAZZ_EQ,
	[4] = EFFECT_IDX_MSC_CLASS_EQ,
	[5] = EFFECT_IDX_MSC_COUNTRY_EQ,
};
#else
const u8 eq_effect_idx_tbl[MUSIC_EQ_TBL_LEN] = {
	[0] = EFFECT_IDX_MSC_NORMAL_EQ,
};
#endif

u8 effect_info_offset_get(uint effect_idx)
{
    if(effect_idx >= EFFECT_IDX_MAX_NB) {
        return CFG_MAX;
    }

    return effect_offset_tbl[effect_idx];
}

AT(.text.effect_res)
u8 *effect_res_addr_get(uint effect_idx)
{
    u8 res_offset;
    if(effect_idx >= EFFECT_IDX_MAX_NB) {
        return NULL;
    }

    res_offset = effect_offset_tbl[effect_idx];
    if(res_offset >= CFG_MAX) {
        return NULL;
    }

    u32 effect_res_offset = effect_info[res_offset].effect_res_offset;
    u32 *res_inbin_addr = (u32*)((u8*) (RES_BUF_EFFECT_EFFECT_BIN) + effect_res_offset);
    u8 *res_real_addr  = (u8*)RES_BUF_EFFECT_EFFECT_BIN + *res_inbin_addr;

    return res_real_addr;
}

AT(.text.effect_res)
u32 effect_res_len_get(uint effect_idx)
{
    u8 res_offset;
    if(effect_idx >= EFFECT_IDX_MAX_NB) {
        return 0;
    }

    res_offset = effect_offset_tbl[effect_idx];
    if(res_offset >= CFG_MAX) {
        return 0;
    }

    u32 effect_len_offset = effect_info[res_offset].effect_len_offset;
    u32  res_inbin_len  = *(u32*)((u8*) (RES_BUF_EFFECT_EFFECT_BIN) + effect_len_offset);

    return res_inbin_len;
}
