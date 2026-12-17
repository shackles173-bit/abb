#ifndef _EFFECT_H
#define _EFFECT_H


#define BUF_OFS_CFG_DAC_EQ 		(0x00000016)
#define BUF_LEN_OFS_CFG_DAC_EQ 		(0x00000012)

#define BUF_OFS_CFG_DAC_DRC 		(0x0000002A)
#define BUF_LEN_OFS_CFG_DAC_DRC 		(0x00000026)

#define BUF_OFS_CFG_PRE_EQ 		(0x0000003E)
#define BUF_LEN_OFS_CFG_PRE_EQ 		(0x0000003A)

#define BUF_OFS_CFG_DY_EQ 		(0x00000052)
#define BUF_LEN_OFS_CFG_DY_EQ 		(0x0000004E)

#define BUF_OFS_CFG_MULT_DRC 		(0x00000066)
#define BUF_LEN_OFS_CFG_MULT_DRC 		(0x00000062)

#define BUF_OFS_CFG_ALL_EQ 		(0x0000007A)
#define BUF_LEN_OFS_CFG_ALL_EQ 		(0x00000076)

#define BUF_OFS_CFG_ALL_DRC 		(0x0000008E)
#define BUF_LEN_OFS_CFG_ALL_DRC 		(0x0000008A)

#define BUF_OFS_CFG_MSBC_EQ 		(0x000000A2)
#define BUF_LEN_OFS_CFG_MSBC_EQ 		(0x0000009E)

#define BUF_OFS_CFG_MSBC_DRC 		(0x000000B6)
#define BUF_LEN_OFS_CFG_MSBC_DRC 		(0x000000B2)

#define BUF_OFS_CFG_CSVD_EQ 		(0x000000CA)
#define BUF_LEN_OFS_CFG_CSVD_EQ 		(0x000000C6)

#define BUF_OFS_CFG_CSVD_DRC 		(0x000000DE)
#define BUF_LEN_OFS_CFG_CSVD_DRC 		(0x000000DA)

#define BUF_OFS_CFG_COUNTEQ 		(0x000000F2)
#define BUF_LEN_OFS_CFG_COUNTEQ 		(0x000000EE)

#define BUF_OFS_CFG_CLAS_EQ 		(0x00000106)
#define BUF_LEN_OFS_CFG_CLAS_EQ 		(0x00000102)

#define BUF_OFS_CFG_POP_EQ 		(0x0000011A)
#define BUF_LEN_OFS_CFG_POP_EQ 		(0x00000116)

#define BUF_OFS_CFG_ROCK_EQ 		(0x0000012E)
#define BUF_LEN_OFS_CFG_ROCK_EQ 		(0x0000012A)

#define BUF_OFS_CFG_JAZZ_EQ 		(0x00000142)
#define BUF_LEN_OFS_CFG_JAZZ_EQ 		(0x0000013E)



//EFFECT_MODE_IDX
enum {
	CFG_DAC_EQ = 0,
	CFG_DAC_DRC,
	CFG_PRE_EQ,
	CFG_DY_EQ,
	CFG_MULT_DRC,
	CFG_ALL_EQ,
	CFG_ALL_DRC,
	CFG_MSBC_EQ,
	CFG_MSBC_DRC,
	CFG_CSVD_EQ,
	CFG_CSVD_DRC,
	CFG_COUNTEQ,
	CFG_CLAS_EQ,
	CFG_POP_EQ,
	CFG_ROCK_EQ,
	CFG_JAZZ_EQ,
	CFG_MAX,
};


typedef struct {
	char effect_cfg_name[12];
	u32  effect_res_offset;
	u32  effect_len_offset;
} effect_info_cfg_t;

extern const effect_info_cfg_t effect_info[CFG_MAX];

typedef struct {
	void (*effect_update_callback)(u8 *buf, u32 len, u8 params);//0:初始化 1:更新
} effect_update_callback_t;

extern const effect_update_callback_t effect_update_callback_tbl[CFG_MAX];

#endif