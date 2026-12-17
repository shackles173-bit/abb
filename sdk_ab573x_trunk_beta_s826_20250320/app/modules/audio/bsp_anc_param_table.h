#ifndef BSP_ANC_PARAM_TABLE_H
#define BSP_ANC_PARAM_TABLE_H

typedef struct {
    u32 *addr;
    u32 *len;
} anc_param;

typedef struct {
    u32 addr;
    u32 len;
} anc_exparam;

extern const anc_param anc_fffb_eq_tbl[8];
extern const anc_param anc_fffb_drc_tbl[4];
extern const anc_param anc_fffb_drc_eq_tbl[4];

extern const anc_exparam anc_fffb_eq_tbl2[8];
extern const anc_exparam anc_fffb_drc_tbl2[4];
extern const anc_exparam anc_fffb_drc_eq_tbl2[4];
#endif
