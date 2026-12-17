#ifndef __BSP_ANC_ALG_TABLE_H__
#define __BSP_ANC_ALG_TABLE_H__


#define MIC_CFG_IDX_FF              0
#define MIC_CFG_IDX_TALK            1

#define ANCDMA_CFG_IDX_SPK          0
#define ANCDMA_CFG_IDX_ANCOUT       1

#define SDADC_GET_CH0(x)            (u8)(((x) >> 0) & 0x0F)
#define SDADC_GET_CH1(x)            (u8)(((x) >> 4) & 0x0F)
#define SDADC_GET_CH2(x)            (u8)(((x) >> 8) & 0x0F)

//sdadc_ch，比 MIC_CFG_IDX 加一
#define ANC_ALG_MIC_NONE            0x0
#define ANC_ALG_MIC_FF              0x1
#define ANC_ALG_MIC_TALK            0x2


///MIC map配置
#define FF_MIC_SDADC_MAPPING                (0)
#define TALK_MIC_SDADC_MAPPING              (1)                         //TALK MIC会优先使用xcfg的配置
#define MIC_NUM_MAX                         (2)
///ANC GAIN table配置
#define ANC_GAIN_TBL_EXT_EN                 0                           //是否拓展ANC GAIN table的范围支持到-48dB
#define ANC_GAIN_TBL_MAX_IDX                (ANC_GAIN_TBL_EXT_EN ? 482 : 242)
#define ANC_GAIN_TBL_MUTE_IDX               (ANC_GAIN_TBL_EXT_EN ? 481 : 241)
#define ANC_GAIN_MIN_DB                     (ANC_GAIN_TBL_EXT_EN ? (-48) : (-24))
///风噪检测算法FF GAIN调节的配置
#if ANC_ALG_WIND_NOISE_FF_TALK_EN || ANC_ALG_AI_WN_FF_EN || ANC_ALG_AI_WN_MINI_FF_EN
#define WIND_LEVEL_1_GAIN                   (-6)                        //一档风调节的FF GAIN，单位：dB。若要mute FF要填 ANC_GAIN_TBL_MUTE_IDX
#define WIND_LEVEL_2_GAIN                   (-12)                       //二档风调节的FF GAIN，单位：dB。若要mute FF要填 ANC_GAIN_TBL_MUTE_IDX
#if (WIND_LEVEL_1_GAIN != ANC_GAIN_TBL_MUTE_IDX) && (WIND_LEVEL_1_GAIN < ANC_GAIN_MIN_DB || WIND_LEVEL_1_GAIN > 0)
#error "WIND_LEVEL_1_GAIN overflow"
#endif
#if (WIND_LEVEL_2_GAIN != ANC_GAIN_TBL_MUTE_IDX) && (WIND_LEVEL_2_GAIN < ANC_GAIN_MIN_DB || WIND_LEVEL_2_GAIN > 0)
#error "WIND_LEVEL_2_GAIN overflow"
#endif
#endif
///自研防啸叫(FF)算法配置
#if ANC_ALG_HOWLING_FF_EN
#define HOWLING_LEN             64                                      //只能为64，128，256。越大越省算力，但啸叫检测的时间会越长
#define HOWLING_SPEED           3
#endif // ANC_ALG_HOWLING_FF_EN

//算法公共参数
typedef struct {
    u8 type;
    u8 mic_ch_cfg;
    u8 pcm_interleave;
    u16 alg_samples;
    u8 anc_dma;
    u16 sdadc_ch;
    u16 sdadc_samples;
    void* alg_param;
} anc_alg_comm_param_cb;

//自研双MIC(FF+TALK)传统特征风噪和能量检测算法参数
typedef struct {
    u8 db_en;
    u8 filt_use;
    u8 power_use_ff;
    s32 danger_thr;
    u8  distance;
    u8  degree;
	u8  wind_range;
	s32 corr_thr;
	u32 wind_enk1_thr;
	u32 wind_enk2_thr;
	u16 wind_Gcoh_sum_thr;
	u32 ene_th1;
	u32 ene_th2;
	u8  energy_en;
	u16 time_up;
	u16 time_down;
	u16 pen_frame;
	s32 wind_vaild_len;
	s32 wind_vaild_end;
} dewind_dm_cb_t;

//自研单MIC(FF)环境自适应ANC算法参数
typedef struct {
	u8  db_en;
	s32 thresholds_1;
	s32 thresholds_2;
	s32 power_thr;
	s32 out_thr_1;
	s32 out_thr_2;
	s32 out_thr_3;
	s32 out_thr_4;
	s32 left_alp;
	s32 right_alp;
	u16 double_thr_en;
	u16 time_up;
	u16 time_down;
	s16 bit_tun;
	u16 pen_frame;
	s16 ff_gain_buffer[3];
	s16 fb_gain_buffer[3];
} asm_simple_cb_t;

//自研防啸叫(FB/FF)ANC算法参数
typedef struct {
    u16 frame_len;
    u8 mic_ancout_exchange; // speed = 3 检测单个分支时,哪个分支输出幅度大就用哪个检测，0是ancout，1是mic
	u8 gainback;            //回Gain速度
	u16 gainhold;           //保持帧数，0表示触发下Gain以后无需保持 OWS修改成1000
	u8 framestart;          //起始检测频点 = framestart*31.25
	u8 twsmodel;
	u8 speed;               //1、2、3检测速度依次递增
	s16 ptprthrmic;         //输入需要检测的起始阈值，可以用Audition查看音频并输入对应的512点fft对应幅度谱的dbfs,推荐范围 -20 ~ -10 过高漏检，过低误检
	s16 ptprthrancout;
	s8 gainlight;
	s8 gainmedium;
	s8 gaindeep;
	u8 wndetect;            //白噪检测开启，仅在OWS开启
	u8 numratio;            //白噪检测时域特征
	u8 paprnewpercent;      //paprnew 基波特征占比
	u8 paprnewharpercent;   //paprnew 基波+谐波特征占比
} howling_config_info_t;

//自研单MIC(FF)AI风噪检测算法参数
typedef struct {
    u8  aiwn_mode;
    u16 time_down;
    u16 time_up;
	u16 pen_frame;
	u8  enr_en;
	u32 ene_th1;
	u32 ene_th2;
	s32 wind_vaild_len;
	s32 wind_vaild_end;
} ai_wn_init_t;

//自研单MIC(FF)瞬态噪声检测算法参数
typedef struct {
	u16 enable;
	u8  gainback;
    u8  ratio2to0;
    u8  ratio2to1;
    u32 ancoutmaxvalue;
    u32 ancoutmeanvalue;
    u8  lowfreqratio;
    s32 flatness;
    s8  gain1;
    s8  gain2;
    s8  gain3;
} limiter_config_info_t;

//自研单MIC(FF)动态音量算法参数
typedef struct {
	s32 bit_tun;
	s32 init_thr;
	s16 enable;
	s32 low_thr;
	s32 high_thr;
	s32 max_adjust_vol;
	s32 min_adjust_vol;
	s32 alp;
	s32 up_thr;
	s32 down_thr;
	s32 delat_tun;
	s32 speed_up;
	s32 speed_down;
} Dyvol_cb_t;


extern const anc_alg_comm_param_cb anc_alg_comm_param_tbl[];
extern const s16 dvol_tbl_Q15_step0P1db[ANC_GAIN_TBL_MAX_IDX];


s8 bsp_anc_alg_get_param_idx_by_type(u8 type);


#endif // __BSP_ANC_ALG_TABLE_H__
