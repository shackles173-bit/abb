#include "include.h"
#include "bsp_anc_alg_table.h"


#if ANC_ALG_EN


#define TRACE_EN                    0


#if TRACE_EN
#define TRACE(...)                  printf(__VA_ARGS__)
#else
#define TRACE(...)
#endif // TRACE_EN


enum {
#if ANC_ALG_WIND_NOISE_FF_TALK_EN || ANC_ALG_AI_WN_FF_EN || ANC_ALG_AI_WN_MINI_FF_EN
    ANC_ALG_ADJUST_FF_GAIN_WINDNOISE,
#endif
#if ANC_ALG_HOWLING_FF_EN
    ANC_ALG_ADJUST_FF_GAIN_HOWLING,
#endif // ANC_ALG_HOWLING_FF_EN
#if ANC_ALG_LIMITER_FF_EN
    ANC_ALG_ADJUST_FF_GAIN_LIMITER,
#endif // ANC_ALG_LIMITER_FF_EN
#if ANC_ALG_ASM_SIM_FF_EN || ANC_ALG_ASM_FF_EN
    ANC_ALG_ADJUST_FF_GAIN_ASM,
#endif
    ANC_ALG_ADJUST_FF_GAIN_MAX,
};


int anc_alg_init(anc_alg_param_cb* p);
int anc_alg_exit(anc_alg_param_cb* p);
unsigned int s_bcnt(unsigned int rs1);
void anc_alg_ancdma_process(u8* ptr, u32 samples, u32 pcm_mode);
void anc_alg_sdadc_process(u8* ptr, u32 samples, u32 pcm_mode);
bool alg_anc_windnoise_ff_talk_set(void* ptr, u16 size, u8 ch);
bool alg_anc_asm_simple_set(void* ptr, u16 size, u8 ch);
bool alg_anc_howling_ff_set(void* ptr, u16 size, u8 ch);
bool alg_anc_ai_wn_ff_set(void* ptr, u16 size, u8 ch);
bool alg_anc_asm_set(void* ptr, u16 size, u8 ch);
bool alg_anc_ai_wn_mini_ff_set(void* ptr, u16 size, u8 ch);

s16 anc_alg_wn_get_gain_by_level(u8 level);
void dyvol_set_enable(u8 en);

AT(.rodata.anc_alg)
static const u8 sdadc_mic_mapping_tbl[MIC_NUM_MAX] = {
    FF_MIC_SDADC_MAPPING, TALK_MIC_SDADC_MAPPING,
};

u32 anc_alg_todo_flag = 0;
anc_alg_param_cb ada_param_cb AT(.anc_data.ada_param_cb);
static anc_dma_cfg_cb anc_dma_cfg AT(.anc_data.comm_param);
static sdadc_cfg_t sdadc_cfg_3ch_talk AT(.anc_data.comm_param);
static u8 anc_alg_sdadc_ch[MIC_NUM_MAX] AT(.anc_data.comm_param);
static u8 alg_idx[4] AT(.anc_data.comm_param);
static u8 alg_nums AT(.anc_data.comm_param);
static u16 sdadc_samples AT(.anc_data.comm_param);

#define MAX_FRAME_LEN                   512
#define CIRCLE_BUFFER_LEN               (MAX_FRAME_LEN * 2)
#define CHANNEL_BUFFER_SIZE             (CIRCLE_BUFFER_LEN + MAX_FRAME_LEN) * sizeof(s16)
#define CHANNEL_NUMS                    (2 + ANC_DS_DMA_EN * 2)
u8 anc_alg_comm_buffer[CHANNEL_BUFFER_SIZE * CHANNEL_NUMS] AT(.anc_data.buffer);

#if ANC_ALG_WIND_NOISE_FF_TALK_EN
#define WIND_NOISE_FF_TALK_SIZE         404
static u8 wind_noise_ff_talk_buf[WIND_NOISE_FF_TALK_SIZE] AT(.anc_data.anc_windnoise_dm.data);
#endif // ANC_ALG_WIND_NOISE_FF_TALK_EN

#if ANC_ALG_ASM_SIM_FF_EN || ANC_ALG_ASM_FF_EN
#define ASM_SIM_FF_SIZE                 1096 * (1)
static u8 asm_sim_ff_buf[ASM_SIM_FF_SIZE] AT(.anc_data.anc_asm_simple.data);
#endif

#if ANC_ALG_HOWLING_FF_EN
#define HOWLING_FF_BUF_SIZE             4312 * (1)
static u8 howling_ff_buf[HOWLING_FF_BUF_SIZE] AT(.anc_data.anc_howling.data);
#endif // ANC_ALG_HOWLING_FF_EN

#if ANC_ALG_AI_WN_FF_EN
#define AI_WN_FF_BUG_SIZE               9068 * (1) + 23240
u8 ai_wn_ff_buf[AI_WN_FF_BUG_SIZE] AT(.anc_data.aiwn.data);
#endif // ANC_ALG_AI_WN_FF_EN

#if ANC_ALG_AI_WN_MINI_FF_EN
#define AI_WN_MINI_FF_BUG_SIZE          3964 * (1) + 9264
u8 ai_wn_mini_ff_buf[AI_WN_MINI_FF_BUG_SIZE] AT(.anc_data.aiwn_mini.data);
#endif // ANC_ALG_AI_WN_MINI_FF_EN

s16 anc_alg_adjust_ff_gain[ANC_ALG_ADJUST_FF_GAIN_MAX] = {
#if ANC_ALG_WIND_NOISE_FF_TALK_EN || ANC_ALG_AI_WN_FF_EN || ANC_ALG_AI_WN_MINI_FF_EN
    [ANC_ALG_ADJUST_FF_GAIN_WINDNOISE]  = 0x7FFF,
#endif
#if ANC_ALG_HOWLING_FF_EN
    [ANC_ALG_ADJUST_FF_GAIN_HOWLING]    = 0x7FFF,
#endif // ANC_ALG_HOWLING_FF_EN
#if ANC_ALG_LIMITER_FF_EN
    [ANC_ALG_ADJUST_FF_GAIN_LIMITER]    = 0x7FFF,
#endif // ANC_ALG_LIMITER_FF_EN
#if ANC_ALG_ASM_SIM_FF_EN || ANC_ALG_ASM_FF_EN
    [ANC_ALG_ADJUST_FF_GAIN_ASM]        = 0x7FFF,
#endif // ANC_ALG_ASM_SIM_FF_EN
};

#define wind_noise_adjust_gain      anc_alg_adjust_ff_gain[ANC_ALG_ADJUST_FF_GAIN_WINDNOISE]

#if ANC_ALG_HOWLING_FF_EN
#define howling_adjust_ff_gain      anc_alg_adjust_ff_gain[ANC_ALG_ADJUST_FF_GAIN_HOWLING]
#endif // ANC_ALG_HOWLING_FF_EN

#define limiter_adjust_gain         anc_alg_adjust_ff_gain[ANC_ALG_ADJUST_FF_GAIN_LIMITER]

#define asm_sim_adjust_ff_gain      anc_alg_adjust_ff_gain[ANC_ALG_ADJUST_FF_GAIN_ASM]

#if ANC_ALG_DYVOL_FF_EN
s8 dyvol_vol_change;
#endif // ANC_ALG_DYVOL_FF_EN



///******************* 公共部分 *******************///
void anc_alg_adjust_ff_gain_set_vol(u8 step, u8 direct_set, u8 fade_step)
{
    u16 vol = 0x7FFF;
    for (int i = 0; i < ANC_ALG_ADJUST_FF_GAIN_MAX; i++) {
        if (anc_alg_adjust_ff_gain[i] < vol) {
            vol = anc_alg_adjust_ff_gain[i];
        }
    }
    anc_vol_set(0, vol, step, direct_set, fade_step);
    TRACE("anc_alg_adjust_ff_gain_set_vol %x\n", vol);
}

bool anc_alg_get_type_sta(u32 type, u8 alg_type)
{
    bool res = false;
    for (int i = 0; i < 4; i++) {
        if (((type >> (8 * i)) & 0xFF) == alg_type) {
            res = true;
        }
    }

    return res;
}

u32 bsp_anc_alg_get_type(void)
{
    if (sys_cb.anc_alg_en == 0) {
        return 0;
    }
    u32* tptr = (u32*)ada_param_cb.type;
    u32 type_all = *tptr;
    return type_all;
}

bool bsp_anc_alg_get_sta_by_type(u8 type)
{
    if (sys_cb.anc_alg_en == 0) {
        return false;
    }
    for (int i = 0; i < 4; i++) {
        if (ada_param_cb.type[i] == type) {
            return true;
        }
    }
    return false;
}

bool bsp_anc_alg_add_alg_to_type(u32* input_type, u8 type)
{
    u8 num = 0;
    u8 temp_type;

    if (type == 0) {
        return true;
    }

    for (int i = 0; i < 4; i++) {
        temp_type = (u8)((*input_type) >> (i * 8)) & 0xFF;
        if (temp_type) {
            num++;
            if (temp_type == type) {
                return true;        //已存在，直接返回
            }
        }
    }

    if (num >= 4) {
        return false;               //已满
    } else {
        (*input_type) |= (type << (8 * num));
        return true;
    }
}

bool bsp_anc_alg_remove_alg_from_type(u32* input_type, u8 type)
{
    u32 new_type = 0;
    u8 temp_type = 0;
    u8 new_alg_nums = 0;

    if (type == 0) {
        return true;
    }

    for (int i = 0; i < 4; i++) {
        temp_type = (u8)((*input_type) >> (i * 8)) & 0xFF;
        if ((temp_type != type) && (temp_type != 0)) {
            new_type |= (temp_type << (8 * new_alg_nums));
            new_alg_nums++;
        }
    }

    (*input_type) = new_type;

    return true;
}

static u8 sdadc_get_ch_by_mic_mapping(u8 mic_mapping)
{
    if (mic_mapping >= 2) {
        return 0;
    }

    //这里注意要和 bsp_audio.c 的代码同步
    u8 mic_mapping_tbl[2] = {CH_MIC0, CH_MIC1};

    return mic_mapping_tbl[mic_mapping];
}

static void anc_alg_sdadc_gain_set(sdadc_cfg_t* cfg)
{
    //数字增益
    if (xcfg_cb.anc_alg_dgain_en) {
        cfg->dig_gain = ((xcfg_cb.anc_mic0_dig_gain)      |
                         (xcfg_cb.anc_mic1_dig_gain<<6));
    } else {
        cfg->dig_gain = ((xcfg_cb.bt_mic0_dig_gain)       |
                         (xcfg_cb.bt_mic1_dig_gain<<6));
    }
}

static u8 anc_alg_sdadc_get_mic_mapping(u8 mic_idx)
{
    if (mic_idx == MIC_CFG_IDX_TALK) {
        if (xcfg_cb.bt_mmic_cfg != 5) {   //None: 5, MIC0: 0, MIC1: 1
            return xcfg_cb.bt_mmic_cfg;
        } else {
            return sdadc_mic_mapping_tbl[mic_idx];
        }
    }

    return sdadc_mic_mapping_tbl[mic_idx];
}

static void ada_param_cb_mic_cfg_set(anc_alg_param_cb* cb, u8 sdadc_ch, u8 alg_idx)
{
    if (sdadc_ch) {
        if ((cb->mic_cfg & BIT(sdadc_ch - 1)) == 0) {
            cb->mic_cfg |= BIT(sdadc_ch - 1);
        }
    }
}

static void anc_alg_start_set_sysclk(u32 type, u32 alg_nums)
{
    u8 sysclk_req = SYS_24M;
    if (alg_nums == 1) {
#if ANC_ALG_HOWLING_FF_EN && (HOWLING_LEN < 256)
        if (anc_alg_get_type_sta(type, ANC_ALG_HOWLING_FF)) {
            sysclk_req = SYS_60M;
        } else
#endif
        {
            sysclk_req = SYS_48M;
        }
    } else if (alg_nums == 2) {
        sysclk_req = SYS_60M;
    } else if (alg_nums >= 3) {
        sysclk_req = SYS_80M;
    }
    sys_clk_req(INDEX_ANC, sysclk_req);
    TRACE("ANC ALG sysclk: %d\n", sysclk_req);
}

//开启ANC算法
void bsp_anc_alg_start(u32 type)
{
#if BT_A2DP_LHDC_AUDIO_EN
    if (bt_decode_is_lhdc()) {
        return;
    }
#endif // BT_A2DP_LHDC_AUDIO_EN

#if BT_A2DP_LDAC_AUDIO_EN
    if (bt_decode_is_ldac()) {
        return;
    }
#endif // BT_A2DP_LDAC_AUDIO_EN

    if (type == 0) {
        return;
    }

    anc_alg_enter_critical();

    if (sys_cb.anc_alg_en == 1) {
        anc_alg_exit_critical();
        return;
    }

    if (bt_sco_is_connected()) {
        anc_alg_exit_critical();
        return;
    }

    memset(&ada_param_cb, 0, sizeof(anc_alg_param_cb));
    memset(alg_idx, 0, sizeof(alg_idx));

    //算法个数计算
    alg_nums = 0;
    for (int i = 0; i < 4; i++) {
        if ((type >> (8 * i)) & 0xFF) {
            ada_param_cb.type[alg_nums] = (u8)((type >> (8 * i)) & 0xFF);
            s8 res = bsp_anc_alg_get_param_idx_by_type(ada_param_cb.type[alg_nums]);
            if (res < 0) {
                printf("ANC ALG ERROR: %s: %d error!\n", __func__, __LINE__);
                anc_alg_exit_critical();
                return;
            }
            alg_idx[alg_nums] = (u8)res;
            alg_nums++;
        } else {
            break;
        }
    }
    TRACE("ANC ALG nums: %d\n", alg_nums);
    for (int i = 0; i < alg_nums; i++) {
        TRACE("alg_idx[%d]: %d\n", i, alg_idx[i]);
    }

    //算法公共参数初始化
    memset(anc_alg_sdadc_ch, 0, sizeof(anc_alg_sdadc_ch));
    sdadc_samples = anc_alg_comm_param_tbl[alg_idx[0]].sdadc_samples;
    for (int i = 0; i < alg_nums; i++) {
        ada_param_cb.alg_param[i] = anc_alg_comm_param_tbl[alg_idx[i]].alg_param;       //alg_param
        ada_param_cb.alg_samples[i] = anc_alg_comm_param_tbl[alg_idx[i]].alg_samples;   //alg_samples
        ada_param_cb_mic_cfg_set(&ada_param_cb, SDADC_GET_CH0(anc_alg_comm_param_tbl[alg_idx[i]].sdadc_ch), alg_idx[i]);
        ada_param_cb_mic_cfg_set(&ada_param_cb, SDADC_GET_CH1(anc_alg_comm_param_tbl[alg_idx[i]].sdadc_ch), alg_idx[i]);
        ada_param_cb_mic_cfg_set(&ada_param_cb, SDADC_GET_CH2(anc_alg_comm_param_tbl[alg_idx[i]].sdadc_ch), alg_idx[i]);
#if ANC_DS_DMA_EN
        if (anc_alg_comm_param_tbl[alg_idx[i]].anc_dma) {                               //anc_dma
            ada_param_cb.ancdma_cfg = BIT(ANCDMA_CFG_IDX_ANCOUT);                       //ancdma_cfg
        }
#endif // ANC_DS_DMA_EN
        if (sdadc_samples > anc_alg_comm_param_tbl[alg_idx[i]].sdadc_samples) {         //sdadc_samples取最小的那个
            sdadc_samples = anc_alg_comm_param_tbl[alg_idx[i]].sdadc_samples;
        }
        TRACE("ada_param_cb type[%d]: %x alg_param %08x alg_samples %d\n",
              i, ada_param_cb.type[i], ada_param_cb.alg_param[i], ada_param_cb.alg_samples[i]);
    }
    ada_param_cb.anc_dma_nch = s_bcnt(ada_param_cb.ancdma_cfg);                         //anc_dma_nch
    ada_param_cb.sdadc_nch = s_bcnt(ada_param_cb.mic_cfg);                              //sdadc_nch
#if ANC_ALG_DUMP_FOR_ANC_MODE
    ada_param_cb.mic_cfg = 0x3;
    ada_param_cb.sdadc_nch = 2;
#endif // ANC_ALG_DUMP_FOR_ANC_MODE
    for (int i = 0; i < MIC_NUM_MAX; i++) {
        if (ada_param_cb.mic_cfg & BIT(i)) {                                            //根据 mic_cfg 对应放置
            anc_alg_sdadc_ch[i] = sdadc_get_ch_by_mic_mapping(anc_alg_sdadc_get_mic_mapping(i));
        }
    }

    for (int i = 1; i < alg_nums; i++) {
        if (anc_alg_comm_param_tbl[alg_idx[i]].pcm_interleave != anc_alg_comm_param_tbl[alg_idx[i - 1]].pcm_interleave) {
            printf("ANC ALG ERROR: %s: %d error!\n", __func__, __LINE__);
            anc_alg_exit_critical();
            return;
        }
    }
    ada_param_cb.pcm_interleave = anc_alg_comm_param_tbl[alg_idx[0]].pcm_interleave;    //pcm_interleave参数由第一个type的确定

    memset(anc_alg_comm_buffer, 0, sizeof(anc_alg_comm_buffer));
    ada_param_cb.anc_alg_buf = anc_alg_comm_buffer;
    ada_param_cb.anc_alg_buf_size = (u32)sizeof(anc_alg_comm_buffer);

    ada_param_cb.start_delay = 0;                                                       //这些参数手动配置
#if ANC_ALG_DUMP_EN
    ada_param_cb.dump_en = ANC_ALG_DUMP_DATA_TYPE;
#else
    ada_param_cb.dump_en = 0;
#endif // ANC_ALG_DUMP_EN

    TRACE("anc_alg_sdadc_ch:   0x%x 0x%x\n", anc_alg_sdadc_ch[0], anc_alg_sdadc_ch[1]);
    TRACE("sdadc_samples:      %d\n", sdadc_samples);
    TRACE("mic_cfg:            0x%x\n", ada_param_cb.mic_cfg);
    TRACE("ancdma_cfg:         0x%x\n", ada_param_cb.ancdma_cfg);
    TRACE("pcm_interleave:     %d\n", ada_param_cb.pcm_interleave);
    TRACE("sdadc_nch:          %d\n", ada_param_cb.sdadc_nch);
    TRACE("anc_dma_nch:        %d\n", ada_param_cb.anc_dma_nch);
    TRACE("dump_en:            0x%x\n", ada_param_cb.dump_en);
    TRACE("start_delay:        %d\n", ada_param_cb.start_delay);
    TRACE("anc_alg_buf:        0x%08x\n", ada_param_cb.anc_alg_buf);
    TRACE("anc_alg_buf_size:   %d\n", ada_param_cb.anc_alg_buf_size);

    //算法初始化
    int res = anc_alg_init(&ada_param_cb);
    if (res < 0) {
        printf("ANC ALG ERROR: %s: %d error code: %d\n", __func__, __LINE__, res);
        anc_alg_exit_critical();
        return;
    }

    //调整主频
    anc_alg_start_set_sysclk(type, alg_nums);

    //SDADC初始化
    audio_path_init(AUDIO_PATH_ANC_ALG);
    audio_path_start(AUDIO_PATH_ANC_ALG);

    //ANC DMA初始化
#if ANC_DS_DMA_EN
    if (ada_param_cb.anc_dma_nch) {
        memset(&anc_dma_cfg, 0, sizeof(anc_dma_cfg_cb));
        anc_dma_cfg.bits_mode = 1;
        anc_dma_cfg.callback = anc_alg_ancdma_process;
        anc_dma_cfg.samples = sdadc_samples;
        anc_dma_cfg.sample_rate = SPR_16000;
        if (ada_param_cb.ancdma_cfg & BIT(ANCDMA_CFG_IDX_ANCOUT)) {
            anc_dma_cfg.channel = ANC_DS_DATA_ANC0_HYBRID_DOUT;
        } else if (ada_param_cb.ancdma_cfg & BIT(ANCDMA_CFG_IDX_SPK)) {
            anc_dma_cfg.channel = ANC_DS_DATA_DACL_SPK;
        }
        anc_dma_cfg.dig_gain = 0;
        anc_dma_cfg.resv = 0;
        anc_dma_start(&anc_dma_cfg, 0);
    }
#endif // ANC_DS_DMA_EN

    bool dma_enable_meanwhile = (bool)(ada_param_cb.anc_dma_nch || sdadc_cfg_3ch_talk.channel);

    if (dma_enable_meanwhile) {
        sdadc_channel_enable_meanwhile(anc_alg_sdadc_ch, anc_dma_cfg.channel);
    }

    sys_cb.anc_alg_en = 1;

    TRACE("ANC ALG: start\n");
    anc_alg_exit_critical();
}

//关闭ANC算法
void bsp_anc_alg_stop(void)
{
    anc_alg_enter_critical();

    if (sys_cb.anc_alg_en == 0) {
        anc_alg_exit_critical();
        return;
    }

    sys_cb.anc_alg_en = 0;

    //算法关闭
    anc_alg_exit(&ada_param_cb);

    //ANC DMA关闭
#if ANC_DS_DMA_EN
    if (ada_param_cb.anc_dma_nch) {
        anc_dma_exit();
    }
#endif // ANC_DS_DMA_EN

    //SDADC关闭
    audio_path_exit(AUDIO_PATH_ANC_ALG);
    if (sdadc_cfg_3ch_talk.channel) {
        sdadc_exit(sdadc_cfg_3ch_talk.channel);
        memset(&sdadc_cfg_3ch_talk, 0, sizeof(sdadc_cfg_t));
    }

    //调整主频
    sys_clk_free(INDEX_ANC);

    TRACE("ANC ALG: stop\n");
    anc_alg_exit_critical();
}

//ANC算法主线程process
NO_INLINE void anc_alg_process_do(void)
{
    //FF防啸叫
#if ANC_ALG_HOWLING_FF_EN
    if (anc_alg_todo_flag & BIT(ANC_ALG_TODO_HOWLING_FF_SET0)) {
        anc_alg_todo_flag &= ~BIT(ANC_ALG_TODO_HOWLING_FF_SET0);
        anc_alg_adjust_ff_gain_set_vol(0, 0, 12);               //回gain fade
        TRACE("howling_adjust_gain: 0x%x 0\n", howling_adjust_ff_gain);
    }
    if (anc_alg_todo_flag & BIT(ANC_ALG_TODO_HOWLING_FF_SET1)) {
        anc_alg_todo_flag &= ~BIT(ANC_ALG_TODO_HOWLING_FF_SET1);
        anc_alg_adjust_ff_gain_set_vol(14, 0, 0);               //啸叫时direct set
        TRACE("howling_adjust_gain: 0x%x 1\n", howling_adjust_ff_gain);
    }
#endif // ANC_ALG_HOWLING_FF_EN
    //FF瞬态噪声
#if ANC_ALG_LIMITER_FF_EN
    if (anc_alg_todo_flag & BIT(ANC_ALG_TODO_LIMITER_FF_SET0)) {
        anc_alg_todo_flag &= ~BIT(ANC_ALG_TODO_LIMITER_FF_SET0);
        anc_alg_adjust_ff_gain_set_vol(0, 0, 12);               //回gain fade
        TRACE("limiter_adjust_gain: 0x%x 0\n", limiter_adjust_gain);
    }
    if (anc_alg_todo_flag & BIT(ANC_ALG_TODO_LIMITER_FF_SET1)) {
        anc_alg_todo_flag &= ~BIT(ANC_ALG_TODO_LIMITER_FF_SET1);
        anc_alg_adjust_ff_gain_set_vol(14, 0, 0);               //direct set
        TRACE("limiter_adjust_gain: 0x%x 1\n", limiter_adjust_gain);
    }
#endif // ANC_ALG_LIMITER_FF_EN
    //风噪检测
#if ANC_ALG_WIND_NOISE_FF_TALK_EN || ANC_ALG_AI_WN_FF_EN || ANC_ALG_AI_WN_MINI_FF_EN
    if (anc_alg_todo_flag & BIT(ANC_ALG_TODO_WIND_LEVEL_0)) {   //无风
        anc_alg_todo_flag &= ~BIT(ANC_ALG_TODO_WIND_LEVEL_0);
        anc_alg_adjust_ff_gain_set_vol(0, 0, 12);
        TRACE("wind_level 0: 0x%x\n", wind_noise_adjust_gain);
    }
    if (anc_alg_todo_flag & BIT(ANC_ALG_TODO_WIND_LEVEL_1)) {   //一档风
        anc_alg_todo_flag &= ~BIT(ANC_ALG_TODO_WIND_LEVEL_1);
        anc_alg_adjust_ff_gain_set_vol(0, 0, 12);
        TRACE("wind_level 1: 0x%x\n", wind_noise_adjust_gain);
    }
    if (anc_alg_todo_flag & BIT(ANC_ALG_TODO_WIND_LEVEL_2)) {   //二档风
        anc_alg_todo_flag &= ~BIT(ANC_ALG_TODO_WIND_LEVEL_2);
        anc_alg_adjust_ff_gain_set_vol(0, 0, 12);
        TRACE("wind_level 2: 0x%x\n", wind_noise_adjust_gain);
    }
#endif
    //降增噪
#if ANC_ALG_ASM_SIM_FF_EN
    if (anc_alg_todo_flag & BIT(ANC_ALG_TODO_ASM_SIM_NORMAL)) {
        anc_alg_todo_flag &= ~BIT(ANC_ALG_TODO_ASM_SIM_NORMAL);
        anc_alg_adjust_ff_gain_set_vol(0, 0, 12);
        TRACE("asm sim level normal: 0x%x\n", asm_sim_adjust_ff_gain);
    }
    if (anc_alg_todo_flag & BIT(ANC_ALG_TODO_ASM_SIM_DEEP)) {
        anc_alg_todo_flag &= ~BIT(ANC_ALG_TODO_ASM_SIM_DEEP);
        anc_alg_adjust_ff_gain_set_vol(0, 0, 12);
        TRACE("asm sim level deep: 0x%x\n", asm_sim_adjust_ff_gain);
    }
#endif // ANC_ALG_ASM_SIM_FF_EN

#if ANC_ALG_DYVOL_FF_EN
    if (anc_alg_todo_flag & BIT(ANC_ALG_TODO_DYVOL_FF_SET)) {
        anc_alg_todo_flag &= ~BIT(ANC_ALG_TODO_DYVOL_FF_SET);
        sys_cb.dyvol_local += dyvol_vol_change;
#if BT_TWS_EN
        bt_tws_sync_setting();
        if (!bt_tws_is_slave())
#endif // BT_TWS_EN
        {
            bsp_anc_alg_dyvol_set_vol();
        }
        TRACE("dyvol change: %d %d %d %d\n", sys_cb.a2dp_vol, sys_cb.dyvol_overlap, dyvol_vol_change, sys_cb.dyvol_local);
    }
#endif // ANC_ALG_DYVOL_FF_EN

    //环境自适应
#if ANC_ALG_ASM_FF_EN
    if (anc_alg_todo_flag & BIT(ANC_ALG_TODO_ASM_LIGHT)) {
        anc_alg_todo_flag &= ~BIT(ANC_ALG_TODO_ASM_LIGHT);
        anc_alg_adjust_ff_gain_set_vol(0, 0, 12);
        TRACE("asm level light\n");
    }
    if (anc_alg_todo_flag & BIT(ANC_ALG_TODO_ASM_NORMAL)) {
        anc_alg_todo_flag &= ~BIT(ANC_ALG_TODO_ASM_NORMAL);
        anc_alg_adjust_ff_gain_set_vol(0, 0, 12);
        TRACE("asm level normal\n");
    }
    if (anc_alg_todo_flag & BIT(ANC_ALG_TODO_ASM_DEEP)) {
        anc_alg_todo_flag &= ~BIT(ANC_ALG_TODO_ASM_DEEP);
        anc_alg_adjust_ff_gain_set_vol(0, 0, 12);
        TRACE("asm level deep\n");
    }
#endif // ANC_ALG_ASM_FF_EN
}

//ANC算法主线程process
AT(.com_text.anc.alg_process)
void anc_alg_process(void)
{
    if (sys_cb.anc_alg_en && anc_alg_todo_flag) {
        anc_alg_process_do();
    }
}

//ANC算法初始化回调函数
bool anc_alg_init_callback(u8 type)
{
#if ANC_ALG_WIND_NOISE_FF_TALK_EN
    if (type == ANC_ALG_WIND_NOISE_FF_TALK) {
        u8 ch = 0;
        return alg_anc_windnoise_ff_talk_set(wind_noise_ff_talk_buf, sizeof(wind_noise_ff_talk_buf), ch);
    }
#endif // ANC_ALG_WIND_NOISE_FF_TALK_EN

#if ANC_ALG_ASM_SIM_FF_EN
    if (type == ANC_ALG_ASM_SIM_FF) {
        return alg_anc_asm_simple_set(asm_sim_ff_buf, sizeof(asm_sim_ff_buf), 1);
    }
#endif // ANC_ALG_ASM_SIM_FF_EN

#if ANC_ALG_HOWLING_FF_EN
    if (type == ANC_ALG_HOWLING_FF) {
        return alg_anc_howling_ff_set(howling_ff_buf, sizeof(howling_ff_buf), 1);
    }
#endif // ANC_ALG_HOWLING_FF_EN

#if ANC_ALG_AI_WN_FF_EN
    if (type == ANC_ALG_AI_WN_FF) {
        return alg_anc_ai_wn_ff_set(ai_wn_ff_buf, sizeof(ai_wn_ff_buf), 1);
    }
#endif // ANC_ALG_AI_WN_FF_EN

#if ANC_ALG_AI_WN_MINI_FF_EN
    if (type == ANC_ALG_AI_WN_MINI_FF) {
        return alg_anc_ai_wn_mini_ff_set(ai_wn_mini_ff_buf, sizeof(ai_wn_mini_ff_buf), 1);
    }
#endif // ANC_ALG_AI_WN_MINI_FF_EN

#if ANC_ALG_ASM_FF_EN
    if (type == ANC_ALG_ASM_FF) {
        return alg_anc_asm_set(asm_sim_ff_buf, sizeof(asm_sim_ff_buf), 1);
    }
#endif // ANC_ALG_ASM_FF_EN
    return true;
}

//ANC算法结果回调函数
AT(.anc_text.process.comm)
void alg_anc_process_callback(int* res, u32 len, u8 type)
{
//    //for debug
//    printf("type: %d res: ", type);
//    for (int i = 0; i < len; i++) {
//        printf("%d ", res[i]);
//    }
//    printf("\n");

#if ANC_ALG_HOWLING_FF_EN
    if (type == ANC_ALG_HOWLING_FF) {   //ff_gain  fb_gain  howling_reslut  level
//        printf("L ff_gain: %d fb_gain: %d howling_reslut: %d level: %d\n", res[0], res[1], res[2], res[3]);
        if ((res[0] <= 0) && (res[0] >= ANC_GAIN_MIN_DB)) {
            s16 new_ff_gain = dvol_tbl_Q15_step0P1db[res[0] * (-10)];
            if (new_ff_gain != howling_adjust_ff_gain) {
                howling_adjust_ff_gain = new_ff_gain;
                if (res[2]) {
                    anc_alg_todo_flag |= BIT(ANC_ALG_TODO_HOWLING_FF_SET1);
                } else {
                    anc_alg_todo_flag |= BIT(ANC_ALG_TODO_HOWLING_FF_SET0);
                }
            }
        }
    }
#endif // ANC_ALG_HOWLING_FF_EN

#if ANC_ALG_LIMITER_FF_EN
    if (type == ANC_ALG_LIMITER_FF) {   //ff_gain  limiter_result
//        printf("ff_gain: %d limiter_reslut: %d \n", res[0], res[1]);
        if ((res[0] <= 0) && (res[0] >= ANC_GAIN_MIN_DB)) {
            s16 new_ff_gain = dvol_tbl_Q15_step0P1db[res[0] * (-10)];
            if (new_ff_gain != limiter_adjust_gain) {
                limiter_adjust_gain = new_ff_gain;
                if (res[1]) {
                    anc_alg_todo_flag |= BIT(ANC_ALG_TODO_LIMITER_FF_SET1);
                } else {
                    anc_alg_todo_flag |= BIT(ANC_ALG_TODO_LIMITER_FF_SET0);
                }
            }
        }
    }
#endif // ANC_ALG_LIMITER_FF_EN

#if ANC_ALG_DYVOL_FF_EN
    if (type == ANC_ALG_DYVOL_FF) {   //scen_stage  vol_change  enable
//        printf("scen_stage: %d vol_change: %d enable : %d\n", res[0], res[1], res[2]);
        if (sys_cb.a2dp_vol == 0) {
            if (res[2]) {
                dyvol_set_enable(0);
                sys_cb.dyvol_local = 0;
                sys_cb.dyvol_overlap = 0;
                res[0] = 0;
            }
        } else if (!res[2]) {
            dyvol_set_enable(1);
        } else if (res[0]) {
            dyvol_vol_change = res[1];
            anc_alg_todo_flag |= BIT(ANC_ALG_TODO_DYVOL_FF_SET);
        }
    }
#endif // ANC_ALG_DYVOL_FF_EN

#if ANC_ALG_WIND_NOISE_FF_TALK_EN
    if (type == ANC_ALG_WIND_NOISE_FF_TALK) {   //wind_level ene_level
//        printf("wind_level: %d ene_level: %d\n", res[0], res[1]);
        s16 new_ff_gain = 0x7FFF;
        if (res[0]) {
            new_ff_gain = anc_alg_wn_get_gain_by_level(res[1]);
        }
        if (new_ff_gain != wind_noise_adjust_gain) {
            wind_noise_adjust_gain = new_ff_gain;
            if (res[1] == 2) {
                anc_alg_todo_flag |= BIT(ANC_ALG_TODO_WIND_LEVEL_2);
            } else if (res[1] == 1) {
                anc_alg_todo_flag |= BIT(ANC_ALG_TODO_WIND_LEVEL_1);
            } else {
                anc_alg_todo_flag |= BIT(ANC_ALG_TODO_WIND_LEVEL_0);
            }
        }
    }
#endif // ANC_ALG_WIND_NOISE_FF_TALK_EN

#if ANC_ALG_ASM_SIM_FF_EN
    if (type == ANC_ALG_ASM_SIM_FF) {    //scen_idx_out_num scen_stage asm_simple_ff_gain_out asm_simple_fb_gain_out
//        printf("scen_idx_out_num: %d scen_stage: %d ff: %d fb: %d\n", res[0], res[1], res[2], res[3]);
        if (res[1]) {
            asm_sim_adjust_ff_gain = dvol_tbl_Q15_step0P1db[-res[2]];
            if (res[0]) {
                anc_alg_todo_flag |= BIT(ANC_ALG_TODO_ASM_SIM_DEEP);
            } else {
                anc_alg_todo_flag |= BIT(ANC_ALG_TODO_ASM_SIM_NORMAL);
            }
        }
    }
#endif // ANC_ALG_ASM_SIM_FF_EN

#if ANC_ALG_AI_WN_FF_EN
    if (type == ANC_ALG_AI_WN_FF) {
//        printf("wind:%d prob:%d ene:%d ai_wind:%d\n", res[0], res[1], res[2], res[3]);
        s16 new_ff_gain = 0x7FFF;
        if (res[0] == 2) {
            new_ff_gain = dvol_tbl_Q15_step0P1db[WIND_LEVEL_2_GAIN * (-10)];
        } else if (res[0] == 1) {
            new_ff_gain = dvol_tbl_Q15_step0P1db[WIND_LEVEL_1_GAIN * (-10)];
        }
        if (new_ff_gain != wind_noise_adjust_gain) {
            wind_noise_adjust_gain = new_ff_gain;
            if (res[0]) {
                anc_alg_todo_flag |= BIT(ANC_ALG_TODO_WIND_LEVEL_1);
            } else {
                anc_alg_todo_flag |= BIT(ANC_ALG_TODO_WIND_LEVEL_0);
            }
        }
    }
#endif // ANC_ALG_AI_WN_FF_EN

#if ANC_ALG_ASM_FF_EN
    if (type == ANC_ALG_ASM_FF) {    //scen_idx_out_num scen_stage asm_simple_ff_gain_out asm_simple_fb_gain_out
//        printf("scen_idx_out_num : %d scen_stage: %d ff: %d fb: %d\n", res[0], res[1], res[2], res[3]);
        if (res[1]) {
            asm_sim_adjust_ff_gain = dvol_tbl_Q15_step0P1db[-res[2]];
            if (res[0] == 2) {
                anc_alg_todo_flag |= BIT(ANC_ALG_TODO_ASM_DEEP);
            } else if (res[0] == 1) {
                anc_alg_todo_flag |= BIT(ANC_ALG_TODO_ASM_NORMAL);
            } else if (res[0] == 0) {
                anc_alg_todo_flag |= BIT(ANC_ALG_TODO_ASM_LIGHT);
            }
        }
    }
#endif // ANC_ALG_ASM_FF_EN

#if ANC_ALG_AI_WN_MINI_FF_EN
    if (type == ANC_ALG_AI_WN_MINI_FF) {
//        printf("wind:%d prob:%d ene:%d ai_wind:%d\n", res[0], res[1], res[2], res[3]);
        s16 new_ff_gain = 0x7FFF;
        if (res[0] == 2) {
            new_ff_gain = dvol_tbl_Q15_step0P1db[WIND_LEVEL_2_GAIN * (-10)];
        } else if (res[0] == 1) {
            new_ff_gain = dvol_tbl_Q15_step0P1db[WIND_LEVEL_1_GAIN * (-10)];
        }
        if (new_ff_gain != wind_noise_adjust_gain) {
            wind_noise_adjust_gain = new_ff_gain;
            if (res[0]) {
                anc_alg_todo_flag |= BIT(ANC_ALG_TODO_WIND_LEVEL_1);
            } else {
                anc_alg_todo_flag |= BIT(ANC_ALG_TODO_WIND_LEVEL_0);
            }
        }
    }
#endif // ANC_ALG_AI_WN_MINI_FF_EN
}

void anc_alg_audio_path_cfg_set(sdadc_cfg_t* cfg)
{
    //通道和样点数
    u16 channel = 0;
    u8 nch = 0;
    for (int i = 0; i < 3; i++) {
        if (ada_param_cb.mic_cfg & BIT(i)) {
            channel |= (anc_alg_sdadc_ch[i] << (nch * 8));
            nch++;
            if (nch >= 2) {
                break;
            }
        }
    }
    cfg->channel = channel;
    cfg->samples = sdadc_samples;

    //增益设置
    anc_alg_sdadc_gain_set(cfg);

    //通路控制
    if ((ada_param_cb.anc_dma_nch) || (ada_param_cb.sdadc_nch > 2)) {
        cfg->out_ctrl = ADC_ALIGN_EN;       //DMA同步启动
    }

//    printf("cfg->channel %x\n", cfg->channel);
//    printf("cfg->samples %x\n", cfg->samples);
//    printf("cfg->anl_gain %x\n", cfg->anl_gain);
//    printf("cfg->dig_gain %x\n", cfg->dig_gain);
//    printf("cfg->out_ctrl %x\n", cfg->out_ctrl);
}


///******************* 风噪检测算法公共部分 *******************///
#if ANC_ALG_WIND_NOISE_FF_TALK_EN || ANC_ALG_AI_WN_FF_EN || ANC_ALG_AI_WN_MINI_FF_EN
AT(.anc_text.process.wn)
s16 anc_alg_wn_get_gain_by_level(u8 level)
{
    s16 gain = 0x7FFF;
    if (level == 2) {
#if WIND_LEVEL_2_GAIN == ANC_GAIN_TBL_MUTE_IDX
        gain = 0;
#else
        gain = dvol_tbl_Q15_step0P1db[WIND_LEVEL_2_GAIN * (-10)];
#endif // WIND_LEVEL_2_GAIN
    } else if (level == 1) {
#if WIND_LEVEL_1_GAIN == ANC_GAIN_TBL_MUTE_IDX
        gain = 0;
#else
        gain = dvol_tbl_Q15_step0P1db[WIND_LEVEL_1_GAIN * (-10)];
#endif // WIND_LEVEL_1_GAIN
    }
    return gain;
}
#endif


#define ANC_ALG_COMM_START_PROC(type)       {                                                                   \
                                                if (sys_cb.anc_alg_en) {                                        \
                                                    u32 now_type = bsp_anc_alg_get_type();                      \
                                                    u8 now_alg_nums = alg_nums;                                 \
                                                    bsp_anc_alg_stop();                                         \
                                                    now_type |= (type << (8 * now_alg_nums));                   \
                                                    bsp_anc_alg_start(now_type);                                \
                                                } else {                                                        \
                                                    bsp_anc_alg_start(type);                                    \
                                                }                                                               \
                                            }

#define ANC_ALG_COMM_STOP_PROC(type)        {                                                                   \
                                                if (alg_nums > 1) {                                             \
                                                    u32 now_type = bsp_anc_alg_get_type();                      \
                                                    u8 now_alg_nums = alg_nums;                                 \
                                                    u32 new_type = 0;                                           \
                                                    u8 new_alg_nums = 0;                                        \
                                                    u8 type_t = 0;                                              \
                                                    for (int i = 0; i < now_alg_nums; i++) {                    \
                                                        type_t = (u8)((now_type >> (8 * i)) & 0xFF);            \
                                                        if (type_t != type) {                                   \
                                                            new_type |= (type_t << (8 * new_alg_nums));         \
                                                            new_alg_nums++;                                     \
                                                        }                                                       \
                                                    }                                                           \
                                                    bsp_anc_alg_stop();                                         \
                                                    bsp_anc_alg_start(new_type);                                \
                                                } else if (alg_nums == 1) {                                     \
                                                    bsp_anc_alg_stop();                                         \
                                                }                                                               \
                                            }

#define ANC_ALG_COMM_START_CHECK()          (bt_decode_is_lhdc() || bt_decode_is_ldac() || bt_sco_is_connected())


///******************* 自研双MIC(FF+TALK)传统特征风噪检测算法 *******************///
#if ANC_ALG_WIND_NOISE_FF_TALK_EN
void bsp_anc_alg_wn_ff_talk_start(void)
{
    if (bsp_anc_alg_get_sta_by_type(ANC_ALG_WIND_NOISE_FF_TALK)) {
        return;
    }

    if (ANC_ALG_COMM_START_CHECK()) {
        return;
    }

    wind_noise_adjust_gain = 0x7FFF;
    anc_alg_adjust_ff_gain_set_vol(0, 0, 12);

    ANC_ALG_COMM_START_PROC(ANC_ALG_WIND_NOISE_FF_TALK);

    TRACE("%s\n", __func__);
}

void bsp_anc_alg_wn_ff_talk_stop(void)
{
    if (!bsp_anc_alg_get_sta_by_type(ANC_ALG_WIND_NOISE_FF_TALK)) {
        return;
    }

    ANC_ALG_COMM_STOP_PROC(ANC_ALG_WIND_NOISE_FF_TALK);

    wind_noise_adjust_gain = 0x7FFF;
    anc_alg_adjust_ff_gain_set_vol(0, 0, 12);

    TRACE("%s\n", __func__);
}
#endif // ANC_ALG_WIND_NOISE_FF_TALK_EN


///******************* 自研单MIC(FF)降增噪算法 *******************///
#if ANC_ALG_ASM_SIM_FF_EN
void bsp_anc_alg_asm_sim_ff_start(void)
{
    if (bsp_anc_alg_get_sta_by_type(ANC_ALG_ASM_SIM_FF)) {
        return;
    }

    if (ANC_ALG_COMM_START_CHECK()) {
        return;
    }

    asm_sim_adjust_ff_gain = 0x7FFF;
    anc_alg_adjust_ff_gain_set_vol(0, 0, 12);

    ANC_ALG_COMM_START_PROC(ANC_ALG_ASM_SIM_FF);

    TRACE("%s\n", __func__);
}

void bsp_anc_alg_asm_sim_ff_stop(void)
{
    if (!bsp_anc_alg_get_sta_by_type(ANC_ALG_ASM_SIM_FF)) {
        return;
    }

    ANC_ALG_COMM_STOP_PROC(ANC_ALG_ASM_SIM_FF);

    asm_sim_adjust_ff_gain = 0x7FFF;
    anc_alg_adjust_ff_gain_set_vol(0, 0, 12);

    TRACE("%s\n", __func__);
}
#endif // ANC_ALG_ASM_SIM_FF_EN


///******************* 自研防啸叫(FF) *******************///
#if ANC_ALG_HOWLING_FF_EN
void bsp_anc_alg_howling_ff_start(void)
{
    if (bsp_anc_alg_get_sta_by_type(ANC_ALG_HOWLING_FF)) {
        return;
    }

    if (ANC_ALG_COMM_START_CHECK()) {
        return;
    }

    howling_adjust_ff_gain = 0x7FFF;

    ANC_ALG_COMM_START_PROC(ANC_ALG_HOWLING_FF);

    TRACE("%s\n", __func__);
}

void bsp_anc_alg_howling_ff_stop(void)
{
    if (!bsp_anc_alg_get_sta_by_type(ANC_ALG_HOWLING_FF)) {
        return;
    }

    ANC_ALG_COMM_STOP_PROC(ANC_ALG_HOWLING_FF);

    howling_adjust_ff_gain = 0x7FFF;

    TRACE("%s\n", __func__);
}
#endif // ANC_ALG_HOWLING_FF_EN


///******************* 自研单MIC(FF)AI风噪检测 *******************///
#if ANC_ALG_AI_WN_FF_EN
void bsp_anc_alg_ai_wn_ff_start(void)
{
    if (bsp_anc_alg_get_sta_by_type(ANC_ALG_AI_WN_FF)) {
        return;
    }

    if (ANC_ALG_COMM_START_CHECK()) {
        return;
    }

    wind_noise_adjust_gain = 0x7FFF;
    anc_alg_adjust_ff_gain_set_vol(0, 0, 12);

    ANC_ALG_COMM_START_PROC(ANC_ALG_AI_WN_FF);

    TRACE("%s\n", __func__);
}

void bsp_anc_alg_ai_wn_ff_stop(void)
{
    if (!bsp_anc_alg_get_sta_by_type(ANC_ALG_AI_WN_FF)) {
        return;
    }

    ANC_ALG_COMM_STOP_PROC(ANC_ALG_AI_WN_FF);

    wind_noise_adjust_gain = 0x7FFF;
    anc_alg_adjust_ff_gain_set_vol(0, 0, 12);

    TRACE("%s\n", __func__);
}
#endif // ANC_ALG_AI_WN_FF_EN


///******************* 自研单MIC(FF)瞬态噪声检测 *******************///
#if ANC_ALG_LIMITER_FF_EN
void bsp_anc_alg_limiter_ff_start(void)
{
    if (bsp_anc_alg_get_sta_by_type(ANC_ALG_LIMITER_FF)) {
        return;
    }

    if (ANC_ALG_COMM_START_CHECK()) {
        return;
    }

    limiter_adjust_gain = 0x7FFF;
    anc_alg_adjust_ff_gain_set_vol(0, 0, 12);

    ANC_ALG_COMM_START_PROC(ANC_ALG_LIMITER_FF);

    TRACE("%s\n", __func__);
}

void bsp_anc_alg_limiter_ff_stop(void)
{
    if (!bsp_anc_alg_get_sta_by_type(ANC_ALG_LIMITER_FF)) {
        return;
    }

    ANC_ALG_COMM_STOP_PROC(ANC_ALG_LIMITER_FF);

    limiter_adjust_gain = 0x7FFF;
    anc_alg_adjust_ff_gain_set_vol(0, 0, 12);

    TRACE("%s\n", __func__);
}
#endif // ANC_ALG_LIMITER_FF_EN


///******************* 自研单MIC(FF)动态音量 *******************///
#if ANC_ALG_DYVOL_FF_EN
void bsp_anc_alg_dyvol_ff_start(void)
{
    if (bsp_anc_alg_get_sta_by_type(ANC_ALG_DYVOL_FF)) {
        return;
    }

    if (ANC_ALG_COMM_START_CHECK()) {
        return;
    }

    dyvol_vol_change = 0;
    sys_cb.dyvol_real = 0;
    sys_cb.dyvol_local = 0;
    sys_cb.dyvol_overlap = 0;

    ANC_ALG_COMM_START_PROC(ANC_ALG_DYVOL_FF);

    TRACE("%s\n", __func__);
}

void bsp_anc_alg_dyvol_ff_stop(void)
{
    if (!bsp_anc_alg_get_sta_by_type(ANC_ALG_DYVOL_FF)) {
        return;
    }

    ANC_ALG_COMM_STOP_PROC(ANC_ALG_DYVOL_FF);

    sys_cb.a2dp_vol -= (sys_cb.dyvol_real - sys_cb.dyvol_overlap);
    dyvol_vol_change = 0;
    sys_cb.dyvol_real = 0;
    sys_cb.dyvol_local = 0;
    sys_cb.dyvol_overlap = 0;
    bt_music_vol_change();

    TRACE("%s\n", __func__);
}

void bsp_anc_alg_dyvol_set_vol(void)
{
    s8 vol_change;
#if BT_TWS_EN
    if (bt_tws_is_connected()) {
        vol_change = max(sys_cb.dyvol_local, sys_cb.dyvol_remote) - sys_cb.dyvol_real;
    } else {
        vol_change = sys_cb.dyvol_local - sys_cb.dyvol_real;
    }
#else
    vol_change = sys_cb.dyvol_local - sys_cb.dyvol_real;
#endif // BT_TWS_EN
    sys_cb.dyvol_real += vol_change;
    if (vol_change > 0) {
        if ((sys_cb.a2dp_vol + vol_change) > VOL_MAX) {
            sys_cb.dyvol_overlap += (sys_cb.a2dp_vol + vol_change - VOL_MAX);
            sys_cb.a2dp_vol = VOL_MAX;
        } else {
            sys_cb.a2dp_vol += vol_change;
        }
        bt_music_vol_change();
    } else {
        if ((sys_cb.dyvol_overlap + vol_change) >= 0) {
            sys_cb.dyvol_overlap += vol_change;
        } else if ((sys_cb.dyvol_overlap > 0) && (sys_cb.a2dp_vol > 1)) {
            sys_cb.a2dp_vol += (sys_cb.dyvol_overlap + vol_change);
            sys_cb.dyvol_overlap = 0;
            bt_music_vol_change();
        } else if (sys_cb.a2dp_vol > 1) {
            sys_cb.a2dp_vol += vol_change;
            bt_music_vol_change();
        }
    }
#if BT_TWS_EN
    bt_tws_sync_setting();
#endif // BT_TWS_EN
}
#endif // ANC_ALG_DYVOL_FF_EN


///******************* 自研单MIC(FF)环境自适应ANC算法 *******************///
#if ANC_ALG_ASM_FF_EN
void bsp_anc_alg_asm_ff_start(void)
{
    if (bsp_anc_alg_get_sta_by_type(ANC_ALG_ASM_FF)) {
        return;
    }

    if (ANC_ALG_COMM_START_CHECK()) {
        return;
    }

    asm_sim_adjust_ff_gain = 0x7FFF;
    anc_alg_adjust_ff_gain_set_vol(0, 0, 12);

    ANC_ALG_COMM_START_PROC(ANC_ALG_ASM_FF);

    TRACE("%s\n", __func__);
}

void bsp_anc_alg_asm_ff_stop(void)
{
    if (!bsp_anc_alg_get_sta_by_type(ANC_ALG_ASM_FF)) {
        return;
    }

    ANC_ALG_COMM_STOP_PROC(ANC_ALG_ASM_FF);

    asm_sim_adjust_ff_gain = 0x7FFF;
    anc_alg_adjust_ff_gain_set_vol(0, 0, 12);

    TRACE("%s\n", __func__);
}
#endif // ANC_ALG_ASM_FF_EN

///******************* 自研单MIC(FF)AI风噪(小模型)检测 *******************///
#if ANC_ALG_AI_WN_MINI_FF_EN
void bsp_anc_alg_ai_wn_mini_ff_start(void)
{
    if (bsp_anc_alg_get_sta_by_type(ANC_ALG_AI_WN_MINI_FF)) {
        return;
    }

    if (ANC_ALG_COMM_START_CHECK()) {
        return;
    }

    wind_noise_adjust_gain = 0x7FFF;
    anc_alg_adjust_ff_gain_set_vol(0, 0, 12);

    ANC_ALG_COMM_START_PROC(ANC_ALG_AI_WN_MINI_FF);

    TRACE("%s\n", __func__);
}

void bsp_anc_alg_ai_wn_mini_ff_stop(void)
{
    if (!bsp_anc_alg_get_sta_by_type(ANC_ALG_AI_WN_MINI_FF)) {
        return;
    }

    ANC_ALG_COMM_STOP_PROC(ANC_ALG_AI_WN_MINI_FF);

    wind_noise_adjust_gain = 0x7FFF;
    anc_alg_adjust_ff_gain_set_vol(0, 0, 12);

    TRACE("%s\n", __func__);
}
#endif // ANC_ALG_AI_WN_MINI_FF_EN


///******************* 用户自定义ANC算法 *******************///
#if ANC_ALG_USER_EN
AT(.anc_text.process.anc_alg_user)
void alg_anc_user_do_process(s16* ff, s16* talk, int* res, u32* res_len, int num)
{

}

void alg_anc_user_init(void* param)
{
    TRACE("%s\n", __func__);
}

void alg_anc_user_exit(void)
{
    TRACE("%s\n", __func__);
}

void bsp_anc_alg_user_start(void)
{
    if (bsp_anc_alg_get_sta_by_type(ANC_ALG_USER)) {
        return;
    }

    if (ANC_ALG_COMM_START_CHECK()) {
        return;
    }

    ANC_ALG_COMM_START_PROC(ANC_ALG_USER);

    TRACE("%s\n", __func__);
}

void bsp_anc_alg_user_stop(void)
{
    if (!bsp_anc_alg_get_sta_by_type(ANC_ALG_USER)) {
        return;
    }

    ANC_ALG_COMM_STOP_PROC(ANC_ALG_USER);

    TRACE("%s\n", __func__);
}
#endif // ANC_ALG_USER_EN


///******************* 在线调试 *******************///
#if ANC_ALG_DBG_EN

#define SAL_VERSION             '1'
#define ANC_ALG_CRC_SEED        0xFFFF

enum {
    ANC_ALG_DBG_ACK_OK = 0,
    ANC_ALG_DBG_ACK_DATA_CRC_ERR,
    ANC_ALG_DBG_ACK_DATA_LEN_ERR,
    ANC_ALG_DBG_ACK_ALG_TYPE_ERR,
    ANC_ALG_DBG_ACK_ALG_PARAM_ERR,
};

u8 anc_alg_dbg_buf[10];
u8 anc_alg_dbg_type;


static u8 check_sum(u8* buf, u16 size)
{
    u32 i, sum = 0;
    for (i = 0; i < size; i++) {
        sum += buf[i];
    }
    return (u8)(-sum);
}

static void tx_ack(u8* packet, u16 len)
{
    delay_5ms(1);   //延时一段时间再ack
    if (anc_alg_dbg_type == 0) {
#if HUART_EN
        huart_tx(packet, len);
#endif // HUART_EN
    } else if (anc_alg_dbg_type == 1) {
#if BT_SPP_EN
        if (bt_get_status() >= BT_STA_CONNECTED) {
//            printf("tx:\n");
//            print_r(packet, len);
            bt_spp_tx(SPP_SERVICE_CH0, packet, len);
        }
#endif // BT_SPP_EN
    }
}

AT(.com_text.anc_alg_dbg)
bool bsp_anc_alg_dbg_rx_done(u8* rx_buf, u8 type)
{
//    print_r(eq_rx_buf, EQ_BUFFER_LEN);
    if ((rx_buf[0] == 'S') && (rx_buf[1] == 'A') && (rx_buf[2] == 'L')) {
        anc_alg_dbg_type = type;
        if (type == 0) {    //HUART
            msg_enqueue(EVT_ONLINE_SET_ANC_ALG);
        }
        return true;
    }

    return false;
}

void bsp_anc_alg_dbg_tx_ack(u8 ack)
{
    anc_alg_dbg_buf[0] = 'S';
    anc_alg_dbg_buf[1] = 'A';
    anc_alg_dbg_buf[2] = 'L';
    anc_alg_dbg_buf[3] = SAL_VERSION;
    anc_alg_dbg_buf[4] = ack;
    anc_alg_dbg_buf[5] = check_sum(anc_alg_dbg_buf, 5);
    tx_ack(anc_alg_dbg_buf, 6);
}

void bsp_anc_alg_parse_cmd(void)
{
#if TRACE_EN
//    printf("EVT_ONLINE_SET_ANC_ALG:\n");
//    print_r(eq_rx_buf, EQ_BUFFER_LEN);
#endif // TRACE_EN

    if ((eq_rx_buf[0] != 'S') || (eq_rx_buf[1] != 'A') || (eq_rx_buf[2] != 'L')) {
        return;
    }

    u32 param_len = little_endian_read_32(eq_rx_buf, 16);
    if ((param_len + 22) > EQ_BUFFER_LEN) {
        bsp_anc_alg_dbg_tx_ack(ANC_ALG_DBG_ACK_DATA_LEN_ERR);
        return;
    }

    u16 crc_rx = little_endian_read_16(eq_rx_buf, 20 + param_len);
    u16 crc_cal = calc_crc(eq_rx_buf, 20 + param_len, ANC_ALG_CRC_SEED);
    if (crc_cal != crc_rx) {
        bsp_anc_alg_dbg_tx_ack(ANC_ALG_DBG_ACK_DATA_CRC_ERR);
        return;
    }

    bool alg_en = false;

    if (!alg_en) {
        bsp_anc_alg_dbg_tx_ack(ANC_ALG_DBG_ACK_ALG_TYPE_ERR);
    } else {
        bsp_anc_alg_dbg_tx_ack(ANC_ALG_DBG_ACK_OK);
    }

    memset(eq_rx_buf, 0, EQ_BUFFER_LEN);
}

#endif // ANC_ALG_DBG_EN

#endif // ANC_ALG_EN
