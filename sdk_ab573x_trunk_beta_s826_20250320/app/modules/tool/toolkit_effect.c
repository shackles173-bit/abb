#include "include.h"
#include "toolkit_effect.h"

/*
 * 文件名称: effect_adjust_by_res.c
 * 功能描述: 使用上位机修改音效相关处理
 ****************************************************************************************
    code : 待测
    buf  : 待测
    time : 待测
设计流程: 上位机工具会根据链路一键生成 effect_info[]
          根据收到的数据比对 effect_info[] 中的EFFECT_MODE_IDX，匹配则进入callback中进行相应的处理，否则返回

 */

#define TRACE_EN                0

#if TRACE_EN
#define TRACE(...)              printf(__VA_ARGS__)
#define TRACE_R(...)            print_r(__VA_ARGS__)
#define TRACE_R32(...)            print_r32(__VA_ARGS__)
#else
#define TRACE(...)
#define TRACE_R(...)
#define TRACE_R32(...)
#endif // TRACE_EN


#if EFFECT_RES_VERS > 0
int drc_res_get_param(drc_param_t *drc, u8 *ptr)
{
    //toolkit的.bts产生的bin文件
    tool_drc_coef_t *tool_drc_coef = (tool_drc_coef_t *)(ptr + 14);

    TRACE("channel %d\n",tool_drc_coef->channel);
    TRACE("enable %d\n",tool_drc_coef->enable);
    TRACE("delay %d\n",tool_drc_coef->delay);
    TRACE("sample_rate %d\n",tool_drc_coef->sample_rate);
    TRACE("coeff_cnt 0x%x\n",tool_drc_coef->coeff_cnt);
    TRACE("RSVD 0x%x\n",tool_drc_coef->RSVD);
    TRACE("in_attack_coeff 0x%x\n",tool_drc_coef->in_attack_coeff);
    TRACE("in_release_coeff 0x%x\n",tool_drc_coef->in_release_coeff);
    TRACE("out_attack_coeff 0x%x\n",tool_drc_coef->out_attack_coeff);
    TRACE("out_release_coeff 0x%x\n",tool_drc_coef->out_release_coeff);
    TRACE("tav_coeff 0x%x\n",tool_drc_coef->tav_coeff);
//    print_r32(&tool_drc_coef->drc_coef[0][0], 12);

    memset(drc, 0, sizeof(drc_param_t));
    drc->band_cnt = tool_drc_coef->coeff_cnt;
//    drc->version = DRC_VERSION;
    drc->sample_rate = tool_drc_coef->sample_rate;
    drc_param_format(drc, (u8 *)&tool_drc_coef->in_attack_coeff);

    if (drc->band_cnt == 0) {
        TRACE("drc_res_band_err: %x\n", drc->band_cnt);
        return -3;
    }
    return 0;
}

//初始化eq_param, 验证CRC、版本
int eq_res_get_param(eq_param_t *eq, u8 *ptr)
{
    //toolkit的.bts产生的bin文件
    tool_eq_coef_t *tool_eq = (tool_eq_coef_t *)(ptr + 14);
    u8 band = tool_eq->max_bandnum;

    TRACE("channel %d\n", tool_eq->channel);
    TRACE("enable %d\n", tool_eq->enable);
    TRACE("sample_rate %d\n", tool_eq->sample_rate);
    TRACE("max_bandnum %d\n", tool_eq->max_bandnum);
    TRACE("param_size %d\n", tool_eq->param_size);
    TRACE("param_cnt %d\n", tool_eq->param_cnt);
    TRACE("band_value_start %d\n", tool_eq->band_value_start);
    TRACE("band_value_cnt %d\n", tool_eq->band_value_cnt);
    TRACE("reverse %d\n", tool_eq->reverse);
    TRACE("RSVD %d\n", tool_eq->RSVD);
    TRACE("gain 0x%x\n", tool_eq->gain);
    for(uint i=0; i<tool_eq->max_bandnum; i++) {
//        print_r32(&tool_eq->coef[i][0], 5);
        TRACE("\n");
    }

    memset(eq, 0, sizeof(eq_param_t));
    eq->version     = ptr[2];
    eq->param       = (u32 *)&tool_eq->gain;
    eq->sample_rate = tool_eq->sample_rate;
    eq->band_cnt    = (band > EQ_MAX_BANK)? EQ_MAX_BANK : band;

    if (eq->band_cnt == 0) {
        TRACE("eq_res_band_err: %x\n", eq->band_cnt);
        return -3;
    }

    return 0;
}
#endif

#if EFFECT_DBG_ADJUST_EN

void music_dac_eq_effect_update_callback(u8 *buf, u32 len, u8 params)
{
    tool_eq_coef_t *tool_eq_coef = (tool_eq_coef_t *)(buf + 14);
    TRACE("%s\n", __func__);

    TRACE("channel %d\n",tool_eq_coef->channel);
    TRACE("enable %d\n",tool_eq_coef->enable);
    TRACE("sample_rate %d\n",tool_eq_coef->sample_rate);
    TRACE("max_bandnum %d\n",tool_eq_coef->max_bandnum);
    TRACE("param_size %d\n",tool_eq_coef->param_size);
    TRACE("param_cnt %d\n",tool_eq_coef->param_cnt);
    TRACE("band_value_start %d\n",tool_eq_coef->band_value_start);
    TRACE("band_value_cnt %d\n",tool_eq_coef->band_value_cnt);
    TRACE("reverse %d\n",tool_eq_coef->reverse);
    TRACE("RSVD %d\n",tool_eq_coef->RSVD);
    TRACE("gain 0x%x\n",tool_eq_coef->gain);
    for(uint i=0; i<tool_eq_coef->max_bandnum; i++) {
        TRACE_R32(&tool_eq_coef->coef[i][0], 5);
        TRACE("\n");
    }

    music_eq_set_by_param(tool_eq_coef->max_bandnum, (u32 *)&tool_eq_coef->gain);
}

void music_dac_drc_effect_update_callback(u8 *buf, u32 len, u8 params)
{
    TRACE("%s\n", __func__);
//    print_r(buf,len);
    tool_drc_coef_t *tool_drc_coef = (tool_drc_coef_t *)(buf + 14);

    TRACE("channel %d\n",tool_drc_coef->channel);
    TRACE("enable %d\n",tool_drc_coef->enable);
    TRACE("delay %d\n",tool_drc_coef->delay);
    TRACE("sample_rate %d\n",tool_drc_coef->sample_rate);
    TRACE("coeff_cnt 0x%x\n",tool_drc_coef->coeff_cnt);
    TRACE("RSVD 0x%x\n",tool_drc_coef->RSVD);
    TRACE("in_attack_coeff 0x%x\n",tool_drc_coef->in_attack_coeff);
    TRACE("in_release_coeff 0x%x\n",tool_drc_coef->in_release_coeff);
    TRACE("out_attack_coeff 0x%x\n",tool_drc_coef->out_attack_coeff);
    TRACE("out_release_coeff 0x%x\n",tool_drc_coef->out_release_coeff);
    TRACE("tav_coeff 0x%x\n",tool_drc_coef->tav_coeff);

    music_drc_set_by_param(tool_drc_coef->coeff_cnt,(u32 *)&tool_drc_coef->in_attack_coeff);
}

void music_pre_eq_effect_update_callback(u8 *buf, u32 len, u8 params)
{
//    tool_eq_coef_t *tool_eq_coef = (tool_eq_coef_t *)(buf + 14);
    music_pacc_set_pre_eq_param(buf + 14, len, params);
}

void music_dy_eq_effect_update_callback(u8 *buf, u32 len, u8 params)
{
//    tool_dyeq_coef_t *tool_dyeq_coef = (tool_dyeq_coef_t *)(buf + 14);
    music_pacc_set_dyeq_param(buf + 14, len, params);
}

void music_multi_drc_effect_update_callback(u8 *buf, u32 len, u8 params)
{
    music_pacc_set_multi_drc_param(buf, len, params);
}

void music_all_eq_effect_update_callback(u8 *buf, u32 len, u8 params)
{
//    tool_eq_coef_t *tool_eq_coef = (tool_eq_coef_t *)(buf + 14);
    music_pacc_set_all_eq_param(buf + 14, len, params);
}

void music_all_drc_effect_update_callback(u8 *buf, u32 len, u8 params)
{
//    tool_drc_coef_t *tool_drc_coef = (tool_drc_coef_t *)(buf + 14);
    music_pacc_set_all_drc_param(buf + 14, len, params);
}

void local_mic_eq_effect_update_callback(u8 *buf, u32 len, u8 params)
{
//#if KARAOK_LOCAL_MIC_EQ_DRC_EN
//    tool_eq_coef_t *tool_eq_coef = (tool_eq_coef_t *)(buf + 14);
//    if(params == 1){//update
////        printf("%s\n %d", __func__,tool_eq_coef->max_bandnum);
//        pacc_eq_set_by_param(tool_eq_coef->max_bandnum,(const u32 *)&tool_eq_coef->gain);
//    }
//#else
//    effect_tool_ack_err();
//#endif
}

void local_mic_drc_effect_update_callback(u8 *buf, u32 len, u8 params)
{
//#if KARAOK_LOCAL_MIC_EQ_DRC_EN
//    tool_drc_coef_t *tool_drc_coef = (tool_drc_coef_t *)(buf + 14);
//
//    if(params == 1){//update
////        printf("%s %d\n", __func__,tool_drc_coef->coeff_cnt);
//        pacc_drc_set_by_param(tool_drc_coef->coeff_cnt,(const u32 *)&tool_drc_coef->in_attack_coeff);
//    }
//#else
//    effect_tool_ack_err();
//#endif
}

#endif
