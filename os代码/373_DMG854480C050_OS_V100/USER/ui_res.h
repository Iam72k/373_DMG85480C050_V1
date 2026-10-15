#ifndef __UI_RES_H__
#define __UI_RES_H__

/*
 * ============================================================================
 * ui_res.h —— 界面资源编号（由 tools/html_export/gen_ui.mjs 自动生成，不要手改）
 * ============================================================================
 * PG_xxx   页号（中文）；每页组按 4 种语言预留，页号 = PG_xxx + 语言 × 本组页数 + 变体（ui.c 的 ui_page_no）
 * VP_xxx   图标区域的 VP（同一区域有多个元素时依次 +1），值 = IC_xxx + 状态序号。
 *          各语言写同一个值：英文页的图标控件把这个值映射到英文那套图（DGUS 的 V_Min / Icon_Min）
 * FD_xxx   字段：VP, 最多字符数, 对齐(0 左 1 右 2 居中), 字形起始序号 —— 交给 ui.c 的 fd_text / fd_num
 * KY_xxx   按键码（写入 VP_KEY），各语言相同
 * GS_xxx   字形套的起始序号，字符顺序见 GLYPHS（各语言共用）
 * 图标库：界面 45/23、机型 55/15（按语言分库，见 tools/html_export/libs.mjs）；已出图的语言 2 种（zh / en）
 * ============================================================================
 */

#define UI_GLYPHS  "0123456789-./ KSAVE°"
#define GS_E44  0
#define GS_DK46W  20
#define GS_DK46Y  40
#define GS_DK60  60
#define GS_PL34  80
#define GS_PL28  100
#define GS_HDRO  120
#define GS_HDRB  140
#define GS_PV86  160
#define GS_TK46  180
#define GS_TK46D  200
#define GS_PC94  220
#define GS_PCL  240
#define GS_PR31  260
#define GS_PS40  280
#define GS_SY40  300
#define GS_OR40  320
#define GS_MO65  340
#define GS_MO41  360
#define GS_VE30  380
#define GS_PD34  400
#define GS_PD31W  420
#define GS_PD31Y  440
#define GS_AN100  460
#define GS_ER115  480

/* 全局提示条（各语言各一套图，OS 写的值不分语言） */
#define VP_UI_TOAST  0x10F0
#define IC_UI_TOAST  997
#define TS_PIECE_READY  0   /* 请先准备再进入计件设置 */
#define TS_PARAM_UNREADY  1   /* 请先取消准备再进入参数设置 */
#define TS_TACKF_OFF  2   /* 请先开启前加固缝 */
#define TS_TACKB_OFF  3   /* 请先开启后加固缝 */
#define TS_SAVED  4   /* 已保存 */
#define TS_PATT_SAVED  5   /* 花样已保存 */
#define TS_RESET_DONE  6   /* 已恢复出厂 */
#define TS_TRIGGERED  7   /* 已触发 */
#define TS_DK  8   /* 压脚 / 对孔 */
#define TS_COMM_FAIL  9   /* 通讯故障需重新上电 */
#define TS_PC_DEC_ONLY  10   /* 当前设置只能减计件 */
#define TS_DBG_UNREADY  11   /* 请先取消准备再进入系统调试 */
#define TS_RESET_UNREADY  12   /* 请先取消准备再恢复出厂 */
#define TS_AGING_UNREADY  13   /* 请准备后再进行磨合 */
#define TS_AGING_BUSY  14   /* 磨合运行中，无效动作 */
#define TS_RUN_BUSY  15   /* 主控运行中，面板部分功能锁定 */
#define TS_HOME_FAIL  16   /* 机器未在初始位置，请重新上电 */

/* ---- 花样选择（choice）：中文页 36~36，语言 l 的页号 = PG_CHOICE + l × 1 + 变体 ---- */
#define PG_CHOICE  36
#define VP_CHOICE_ROW  0x1100   /* 图标区域 ×4 */
#define IC_CHOICE_ROW  500   /* 状态：0=普通 1=选中 2=空 */
#define VP_CHOICE_DISC  0x1104   /* 图标区域 ×4 */
#define IC_CHOICE_DISC  503   /* 状态：0=普通0 1=普通1 2=普通2 3=普通3 4=普通4 5=普通5 6=普通6 7=普通7 8=普通8 9=普通9 10=普通10 11=普通11 12=普通12 13=选中0 14=选中1 15=选中2 16=选中3 17=选中4 18=选中5 19=选中6 20=选中7 21=选中8 22=选中9 23=选中10 24=选中11 25=选中12 */
#define VP_CHOICE_NO  0x1108   /* 图标区域 ×4 */
#define IC_CHOICE_NO  529   /* 状态：0=P1 1=P2 2=P3 3=P4 4=P5 5=P6 6=P7 7=P8 8=P9 9=P10 10=P11 11=P12 12=P13 13=P14 14=P15 15=P16 16=P17 17=P18 18=P19 19=P20 20=P21 21=P22 22=P23 23=选中P1 24=选中P2 25=选中P3 26=选中P4 27=选中P5 28=选中P6 29=选中P7 30=选中P8 31=选中P9 32=选中P10 33=选中P11 34=选中P12 35=选中P13 36=选中P14 37=选中P15 38=选中P16 39=选中P17 40=选中P18 41=选中P19 42=选中P20 43=选中P21 44=选中P22 45=选中P23 */
#define VP_CHOICE_NAME  0x110C   /* 图标区域 ×4 */
#define IC_CHOICE_NAME  575   /* 各语言各一套图；状态：0=普通0 1=普通1 2=普通2 3=普通3 4=普通4 5=普通5 6=普通6 7=普通7 8=普通8 9=普通9 10=普通10 11=普通11 12=普通12 13=选中0 14=选中1 15=选中2 16=选中3 17=选中4 18=选中5 19=选中6 20=选中7 21=选中8 22=选中9 23=选中10 24=选中11 25=选中12 */
#define VP_CHOICE_PAGE  0x1110   /* 图标区域 ×1 */
#define IC_CHOICE_PAGE  601   /* 状态：0=1 1=2 2=3 3=4 4=5 5=6 */
#define KY_CHOICE_BACK  0x0201   /* back */
#define KY_CHOICE_CHOOSE_1  0x0202   /* choose:1 */
#define KY_CHOICE_CHOOSE_2  0x0203   /* choose:2 */
#define KY_CHOICE_CHOOSE_3  0x0204   /* choose:3 */
#define KY_CHOICE_CHOOSE_4  0x0205   /* choose:4 */
#define KY_CHOICE_CPAGE_M1  0x0206   /* cpage:-1 */
#define KY_CHOICE_CPAGE_1  0x0207   /* cpage:1 */
#define KY_CHOICE_USEEDIT  0x0208   /* useedit */
#define KY_CHOICE_USE  0x0209   /* use */

/* ---- 花样编辑（edit）：中文页 40~40，语言 l 的页号 = PG_EDIT + l × 1 + 变体 ---- */
#define PG_EDIT  40
#define VP_EDIT_BADGE  0x1200   /* 图标区域 ×1 */
#define IC_EDIT_BADGE  607   /* 状态：0=P1 1=P2 2=P3 3=P4 4=P5 5=P6 6=P7 7=P8 8=P9 9=P10 10=P11 11=P12 12=P13 13=P14 14=P15 15=P16 16=P17 17=P18 18=P19 19=P20 20=P21 21=P22 22=P23 */
#define VP_EDIT_ROW  0x1201   /* 图标区域 ×4 */
#define IC_EDIT_ROW  630   /* 状态：0=普通 1=选中 2=不可用 3=空 */
#define VP_EDIT_DISC  0x1205   /* 图标区域 ×4 */
#define IC_EDIT_DISC  634   /* 状态：0=普通0 1=普通1 2=普通2 3=普通3 4=普通4 5=普通5 6=普通6 7=普通7 8=普通8 9=普通9 10=普通10 11=普通11 12=普通12 13=选中0 14=选中1 15=选中2 16=选中3 17=选中4 18=选中5 19=选中6 20=选中7 21=选中8 22=选中9 23=选中10 24=选中11 25=选中12 26=不可用0 27=不可用1 28=不可用2 29=不可用3 30=不可用4 31=不可用5 32=不可用6 33=不可用7 34=不可用8 35=不可用9 36=不可用10 37=不可用11 38=不可用12 */
#define VP_EDIT_NAME  0x1209   /* 图标区域 ×4 */
#define IC_EDIT_NAME  673   /* 各语言各一套图；状态：0=普通0 1=普通1 2=普通2 3=普通3 4=普通4 5=普通5 6=普通6 7=普通7 8=普通8 9=普通9 10=普通10 11=普通11 12=普通12 13=选中0 14=选中1 15=选中2 16=选中3 17=选中4 18=选中5 19=选中6 20=选中7 21=选中8 22=选中9 23=选中10 24=选中11 25=选中12 26=不可用0 27=不可用1 28=不可用2 29=不可用3 30=不可用4 31=不可用5 32=不可用6 33=不可用7 34=不可用8 35=不可用9 36=不可用10 37=不可用11 38=不可用12 */
#define VP_EDIT_PAGE  0x120D   /* 图标区域 ×1 */
#define IC_EDIT_PAGE  712   /* 状态：0=1 1=2 2=3 3=4 */
#define FD_EDIT_SPD  0x120E, 4, 2, 0   /* 字段 ×1（每个 7 格，字体 e44） */
#define FD_EDIT_ST  0x1215, 2, 2, 0   /* 字段 ×1（每个 3 格，字体 e44） */
#define KY_EDIT_BACK  0x0301   /* back */
#define KY_EDIT_PSPD_M1  0x0302   /* pspd:-1 */
#define KY_EDIT_PSPD_1  0x0303   /* pspd:1 */
#define KY_EDIT_PST_M1  0x0304   /* pst:-1 */
#define KY_EDIT_PST_1  0x0305   /* pst:1 */
#define KY_EDIT_ESAVE  0x0306   /* esave */
#define KY_EDIT_SHAPE_0  0x0307   /* shape:0 */
#define KY_EDIT_SHAPE_1  0x0308   /* shape:1 */
#define KY_EDIT_SHAPE_2  0x0309   /* shape:2 */
#define KY_EDIT_SHAPE_3  0x030A   /* shape:3 */
#define KY_EDIT_EPAGE_M1  0x030B   /* epage:-1 */
#define KY_EDIT_EPAGE_1  0x030C   /* epage:1 */

/* ---- 对孔（dk）：中文页 44~45（0 默认、1 东昂），语言 l 的页号 = PG_DK + l × 2 + 变体 ---- */
#define PG_DK  44
#define PG_DK_N  2
#define VP_DK_BADGE  0x1300   /* 图标区域 ×1 */
#define IC_DK_BADGE  716   /* 状态：0=P1 1=P2 2=P3 3=P4 4=P5 5=P6 6=P7 7=P8 8=P9 9=P10 10=P11 11=P12 12=P13 13=P14 14=P15 15=P16 16=P17 17=P18 18=P19 19=P20 20=P21 21=P22 22=P23 */
#define VP_DK_CARD  0x1301   /* 图标区域 ×8 */
#define IC_DK_CARD  739   /* 各语言各一套图；状态：0=普通0 1=普通1 2=普通2 3=普通3 4=普通4 5=普通5 6=普通6 7=普通7 8=选中0 9=选中1 10=选中2 11=选中3 12=选中4 13=选中5 14=选中6 15=选中7 */
#define VP_DK_CARDPK  0x1309   /* 图标区域 ×8 */
#define IC_DK_CARDPK  755   /* 各语言各一套图；状态：0=普通0 1=普通1 2=普通2 3=普通3 4=选中0 5=选中1 6=选中2 7=选中3 */
#define VP_DK_ADJLAB  0x1311   /* 图标区域 ×1 */
#define IC_DK_ADJLAB  763   /* 各语言各一套图；状态：0=通用0 1=通用1 2=通用2 3=通用3 4=通用4 5=通用5 6=通用6 7=通用7 8=东昂0 9=东昂1 10=纽王0 11=纽王1 */
#define FD_DK_VAL  0x1312, 5, 0, 20   /* 字段 ×8（每个 5 格，字体 dk46w） */
#define FD_DK_ADJ  0x133A, 5, 2, 60   /* 字段 ×1（每个 9 格，字体 dk60） */
#define KY_DK_BACK  0x0401   /* back */
#define KY_DK_D0DK  0x0402   /* d0dk */
#define KY_DK_DKRESET  0x0403   /* dkreset */
#define KY_DK_DKSEL_0  0x0404   /* dksel:0 */
#define KY_DK_DKSEL_1  0x0405   /* dksel:1 */
#define KY_DK_DKSEL_2  0x0406   /* dksel:2 */
#define KY_DK_DKSEL_3  0x0407   /* dksel:3 */
#define KY_DK_DKSEL_4  0x0408   /* dksel:4 */
#define KY_DK_DKSEL_5  0x0409   /* dksel:5 */
#define KY_DK_DKSEL_6  0x040A   /* dksel:6 */
#define KY_DK_DKSEL_7  0x040B   /* dksel:7 */
#define KY_DK_DKADJ_M1  0x040C   /* dkadj:-1 */
#define KY_DK_DKADJ_1  0x040D   /* dkadj:1 */

/* ---- 功能菜单（menu）：中文页 52~53（0 橘、1 蓝），语言 l 的页号 = PG_MENU + l × 2 + 变体 ---- */
#define PG_MENU  52
#define PG_MENU_N  2
#define VP_MENU_BADGE  0x1400   /* 图标区域 ×1 */
#define IC_MENU_BADGE  775   /* 状态：0=橘P1 1=橘P2 2=橘P3 3=橘P4 4=橘P5 5=橘P6 6=橘P7 7=橘P8 8=橘P9 9=橘P10 10=橘P11 11=橘P12 12=橘P13 13=橘P14 14=橘P15 15=橘P16 16=橘P17 17=橘P18 18=橘P19 19=橘P20 20=橘P21 21=橘P22 22=橘P23 23=蓝P1 24=蓝P2 25=蓝P3 26=蓝P4 27=蓝P5 28=蓝P6 29=蓝P7 30=蓝P8 31=蓝P9 32=蓝P10 33=蓝P11 34=蓝P12 35=蓝P13 36=蓝P14 37=蓝P15 38=蓝P16 39=蓝P17 40=蓝P18 41=蓝P19 42=蓝P20 43=蓝P21 44=蓝P22 45=蓝P23 */
#define VP_MENU_TILE  0x1401   /* 图标区域 ×18 */
#define IC_MENU_TILE  821   /* 各语言各一套图；状态：0=橘空 1=橘p1 2=橘p2 3=橘p3 4=橘piece 5=橘tack 6=橘sys 7=橘e112 8=橘ver 9=橘dbg 10=橘reset 11=橘mon 12=蓝空 13=蓝p1 14=蓝p2 15=蓝p3 16=蓝piece 17=蓝tack 18=蓝sys 19=蓝e112 20=蓝ver 21=蓝dbg 22=蓝reset 23=蓝mon */
#define KY_MENU_BACK  0x0501   /* back */
#define KY_MENU_MSLOT_0  0x0502   /* mslot:0 */
#define KY_MENU_MSLOT_1  0x0503   /* mslot:1 */
#define KY_MENU_MSLOT_2  0x0504   /* mslot:2 */
#define KY_MENU_MSLOT_3  0x0505   /* mslot:3 */
#define KY_MENU_MSLOT_4  0x0506   /* mslot:4 */
#define KY_MENU_MSLOT_5  0x0507   /* mslot:5 */
#define KY_MENU_MSLOT_6  0x0508   /* mslot:6 */
#define KY_MENU_MSLOT_7  0x0509   /* mslot:7 */
#define KY_MENU_MSLOT_8  0x050A   /* mslot:8 */
#define KY_MENU_MSLOT_9  0x050B   /* mslot:9 */
#define KY_MENU_MSLOT_10  0x050C   /* mslot:10 */
#define KY_MENU_MSLOT_11  0x050D   /* mslot:11 */
#define KY_MENU_MSLOT_12  0x050E   /* mslot:12 */
#define KY_MENU_MSLOT_13  0x050F   /* mslot:13 */
#define KY_MENU_MSLOT_14  0x0510   /* mslot:14 */
#define KY_MENU_MSLOT_15  0x0511   /* mslot:15 */
#define KY_MENU_MSLOT_16  0x0512   /* mslot:16 */
#define KY_MENU_MSLOT_17  0x0513   /* mslot:17 */

/* ---- 参数列表（plist）：中文页 60~60，语言 l 的页号 = PG_PLIST + l × 1 + 变体 ---- */
#define PG_PLIST  60
#define VP_PLIST_TITLE  0x1500   /* 图标区域 ×1 */
#define IC_PLIST_TITLE  845   /* 各语言各一套图；状态：0=一级参数 1=二级参数 2=三级参数 3=压脚参数 */
#define VP_PLIST_ROW  0x1501   /* 图标区域 ×7 */
#define IC_PLIST_ROW  0   /* 机型图标库 55/15；各语言各一套图；状态：0=K1 1=K2 2=K3 3=K4 4=K5 5=K6 6=K7 7=K8 8=K9 9=K10 10=K11 11=K12 12=K13 13=K14 14=K15 15=K16 16=K17 17=K18 18=K19 19=K20 20=K21 21=K22 22=K23 23=K24 24=K25 25=K26 26=K27 27=K28 28=K29 29=K30 30=K31 31=K32 32=K33 33=K34 34=K35 35=K36 36=K37 37=K38 38=K39 39=K40 40=K41 41=K42 42=K43 43=K44 44=K45 45=K46 46=K47 47=K48 48=K49 49=K50 50=K51 51=K52 52=K53 53=K54 54=K55 55=K56 56=K57 57=K58 58=K59 59=K60 60=K61 61=K62 62=K63 63=K64 64=K65 65=K66 66=K67 67=K68 68=K69 69=K70 70=K71 71=K72 72=K73 73=K74 74=K75 75=K76 76=K77 77=K78 78=K79 79=K80 80=K81 81=K82 82=K83 83=K84 84=K85 85=K86 86=K87 87=K88 88=K89 89=K90 90=K91 91=K92 92=K93 93=K94 94=K95 95=K96 96=K97 97=K98 98=K99 99=K100 100=K101 101=K102 102=K103 103=K104 104=K105 105=K106 106=K107 107=K108 108=K109 109=K110 110=K111 111=K112 112=K113 113=K114 114=K115 115=K116 116=K117 117=K118 118=K119 119=K120 120=K121 121=K122 122=K123 123=K124 124=K125 125=K126 126=K127 127=K128 128=K129 129=K130 130=K131 131=K132 132=K133 133=K134 134=K135 135=K136 136=K137 137=K138 138=K139 139=K140 140=K141 141=K142 142=K143 143=K144 144=K145 145=K146 146=K147 147=K148 148=K149 149=K150 150=K151 151=K152 152=K153 153=K154 154=K155 155=K156 156=K157 157=K158 158=K159 159=K160 160=K161 161=K162 162=K163 163=K164 164=K165 165=K166 166=K167 167=K168 168=K169 169=K170 170=K171 171=K172 172=K173 173=K174 174=K175 175=K176 176=K177 177=K178 178=K179 179=K180 180=K181 181=K182 182=K183 183=K184 184=K185 185=K186 186=K187 187=K188 188=K189 189=K190 190=K191 191=K192 192=K193 193=K194 194=K195 195=K196 196=K197 197=K198 198=K199 199=K200 200=K201 201=K202 202=K203 203=K204 204=K205 205=K206 206=K207 207=K208 208=K209 209=K210 210=K211 211=K212 212=K213 213=K214 214=K215 215=K216 216=K217 217=K218 218=K219 219=K220 220=K221 221=K222 222=K223 223=K224 224=K225 225=K226 226=K227 227=K228 228=K229 229=K230 230=K231 231=K232 232=K233 233=K234 234=K235 235=K236 236=K237 237=K238 238=K239 239=K240 240=K241 241=K242 242=K243 243=K244 244=K245 245=K246 246=K247 247=K248 248=K249 249=K250 250=K251 251=K252 252=K253 253=K254 254=K255 255=K256 256=K257 257=K258 258=K259 259=K260 260=K261 261=K262 262=K263 263=K264 264=K265 265=K266 266=K267 267=K268 268=K269 269=K270 270=空 */
#define FD_PLIST_VAL  0x1508, 5, 1, 80   /* 字段 ×7（每个 5 格，字体 pl34） */
#define FD_PLIST_PAGE  0x152B, 7, 2, 100   /* 字段 ×1（每个 13 格，字体 pl28） */
#define KY_PLIST_BACK  0x0601   /* back */
#define KY_PLIST_PEDIT_0  0x0602   /* pedit:0 */
#define KY_PLIST_PEDIT_1  0x0603   /* pedit:1 */
#define KY_PLIST_PEDIT_2  0x0604   /* pedit:2 */
#define KY_PLIST_PEDIT_3  0x0605   /* pedit:3 */
#define KY_PLIST_PEDIT_4  0x0606   /* pedit:4 */
#define KY_PLIST_PEDIT_5  0x0607   /* pedit:5 */
#define KY_PLIST_PEDIT_6  0x0608   /* pedit:6 */
#define KY_PLIST_LPAGE_M1  0x0609   /* lpage:-1 */
#define KY_PLIST_LPAGE_1  0x060A   /* lpage:1 */

/* ---- 参数修改（pedit）：中文页 64~67（0 橘、1 蓝、2 橘只读、3 蓝只读），语言 l 的页号 = PG_PEDIT + l × 4 + 变体 ---- */
#define PG_PEDIT  64
#define PG_PEDIT_N  4
#define VP_PEDIT_BAD  0x1600   /* 图标区域 ×1 */
#define IC_PEDIT_BAD  849   /* 各语言各一套图；状态：0=橘无 1=橘超范围 2=蓝无 3=蓝超范围 */
#define FD_PEDIT_TITLE  0x1601, 4, 0, 120   /* 字段 ×1（每个 4 格，字体 hdrO） */
#define FD_PEDIT_VAL  0x1605, 6, 2, 160   /* 字段 ×1（每个 11 格，字体 pv86） */
#define KY_PEDIT_BACK  0x0701   /* back */
#define KY_PEDIT_PSTEP_M1  0x0702   /* pstep:-1 */
#define KY_PEDIT_PSTEP_1  0x0703   /* pstep:1 */
#define KY_PEDIT_KEY_1  0x0704   /* key:1 */
#define KY_PEDIT_KEY_2  0x0705   /* key:2 */
#define KY_PEDIT_KEY_3  0x0706   /* key:3 */
#define KY_PEDIT_KEY_4  0x0707   /* key:4 */
#define KY_PEDIT_KEY_5  0x0708   /* key:5 */
#define KY_PEDIT_KEY_6  0x0709   /* key:6 */
#define KY_PEDIT_KEY_7  0x070A   /* key:7 */
#define KY_PEDIT_KEY_8  0x070B   /* key:8 */
#define KY_PEDIT_KEY_9  0x070C   /* key:9 */
#define KY_PEDIT_KEY_PM  0x070D   /* key:± */
#define KY_PEDIT_KEY_0  0x070E   /* key:0 */
#define KY_PEDIT_KEY_BS  0x070F   /* key:退格 */
#define KY_PEDIT_PDEF  0x0710   /* pdef */
#define KY_PEDIT_PSAVE  0x0711   /* psave */

/* ---- 密码（pwd）：中文页 80~81（0 橘、1 蓝），语言 l 的页号 = PG_PWD + l × 2 + 变体 ---- */
#define PG_PWD  80
#define PG_PWD_N  2
#define VP_PWD_TITLE  0x1700   /* 图标区域 ×1 */
#define IC_PWD_TITLE  853   /* 各语言各一套图；状态：0=橘二级参数 1=橘三级参数 2=蓝二级参数 3=蓝三级参数 */
#define VP_PWD_DOTS  0x1701   /* 图标区域 ×1 */
#define IC_PWD_DOTS  857   /* 状态：0=橘0 1=橘1 2=橘2 3=橘3 4=橘4 5=蓝0 6=蓝1 7=蓝2 8=蓝3 9=蓝4 */
#define VP_PWD_ERR  0x1702   /* 图标区域 ×1 */
#define IC_PWD_ERR  867   /* 各语言各一套图；状态：0=橘无 1=橘错误 2=蓝无 3=蓝错误 */
#define KY_PWD_BACK  0x0801   /* back */
#define KY_PWD_KEY_1  0x0802   /* key:1 */
#define KY_PWD_KEY_2  0x0803   /* key:2 */
#define KY_PWD_KEY_3  0x0804   /* key:3 */
#define KY_PWD_KEY_4  0x0805   /* key:4 */
#define KY_PWD_KEY_5  0x0806   /* key:5 */
#define KY_PWD_KEY_6  0x0807   /* key:6 */
#define KY_PWD_KEY_7  0x0808   /* key:7 */
#define KY_PWD_KEY_8  0x0809   /* key:8 */
#define KY_PWD_KEY_9  0x080A   /* key:9 */
#define KY_PWD_KEY_PM  0x080B   /* key:± */
#define KY_PWD_KEY_0  0x080C   /* key:0 */
#define KY_PWD_KEY_BS  0x080D   /* key:退格 */
#define KY_PWD_PSWOK  0x080E   /* pswok */

/* ---- 加固缝（tack）：中文页 88~89（0 橘、1 蓝），语言 l 的页号 = PG_TACK + l × 2 + 变体 ---- */
#define PG_TACK  88
#define PG_TACK_N  2
#define VP_TACK_SW  0x1800   /* 图标区域 ×2 */
#define IC_TACK_SW  871   /* 状态：0=关 1=开 */
#define VP_TACK_CNT  0x1802   /* 图标区域 ×2 */
#define IC_TACK_CNT  271   /* 机型图标库 55/15；各语言各一套图；状态：0=橘关0 1=橘关1 2=橘开0 3=橘开1 4=蓝关0 5=蓝关1 6=蓝开0 7=蓝开1 */
#define VP_TACK_ROW  0x1804   /* 图标区域 ×4 */
#define IC_TACK_ROW  873   /* 各语言各一套图；状态：0=橘关0 1=橘关1 2=橘关2 3=橘关3 4=橘开0 5=橘开1 6=橘开2 7=橘开3 8=蓝关0 9=蓝关1 10=蓝关2 11=蓝关3 12=蓝开0 13=蓝开1 14=蓝开2 15=蓝开3 */
#define FD_TACK_VAL  0x1808, 4, 2, 180   /* 字段 ×6（每个 7 格，字体 tk46） */
#define KY_TACK_BACK  0x0901   /* back */
#define KY_TACK_TOG_TACKF  0x0902   /* tog:tackF */
#define KY_TACK_PAR_111_M1  0x0903   /* par:111:-1 */
#define KY_TACK_PAR_111_1  0x0904   /* par:111:1 */
#define KY_TACK_PAR_113_M1  0x0905   /* par:113:-1 */
#define KY_TACK_PAR_113_1  0x0906   /* par:113:1 */
#define KY_TACK_PAR_115_M1  0x0907   /* par:115:-1 */
#define KY_TACK_PAR_115_1  0x0908   /* par:115:1 */
#define KY_TACK_TOG_TACKB  0x0909   /* tog:tackB */
#define KY_TACK_PAR_112_M1  0x090A   /* par:112:-1 */
#define KY_TACK_PAR_112_1  0x090B   /* par:112:1 */
#define KY_TACK_PAR_114_M1  0x090C   /* par:114:-1 */
#define KY_TACK_PAR_114_1  0x090D   /* par:114:1 */
#define KY_TACK_PAR_116_M1  0x090E   /* par:116:-1 */
#define KY_TACK_PAR_116_1  0x090F   /* par:116:1 */

/* ---- 计件设置（piece）：中文页 96~97（0 橘、1 蓝），语言 l 的页号 = PG_PIECE + l × 2 + 变体 ---- */
#define PG_PIECE  96
#define PG_PIECE_N  2
#define VP_PIECE_PLUS  0x1900   /* 图标区域 ×1 */
#define IC_PIECE_PLUS  889   /* 各语言各一套图；状态：0=橘可用 1=橘只能减 2=蓝可用 3=蓝只能减 */
#define VP_PIECE_SEG  0x1901   /* 图标区域 ×1 */
#define IC_PIECE_SEG  893   /* 各语言各一套图；状态：0=橘0 1=橘1 2=橘2 3=蓝0 4=蓝1 5=蓝2 */
#define FD_PIECE_CNT  0x1902, 5, 2, 220   /* 字段 ×1（每个 9 格，字体 pc94） */
#define FD_PIECE_TGT  0x190B, 5, 0, 240   /* 字段 ×1（每个 5 格，字体 pcl） */
#define FD_PIECE_SET  0x1910, 5, 1, 260   /* 字段 ×1（每个 5 格，字体 pr31） */
#define FD_PIECE_VAL  0x1915, 2, 2, 280   /* 字段 ×2（每个 3 格，字体 ps40） */
#define KY_PIECE_BACK  0x0A01   /* back */
#define KY_PIECE_PMODE_0  0x0A02   /* pmode:0 */
#define KY_PIECE_PMODE_1  0x0A03   /* pmode:1 */
#define KY_PIECE_PMODE_2  0x0A04   /* pmode:2 */
#define KY_PIECE_PEDIT_27  0x0A05   /* pedit:27 */
#define KY_PIECE_PAR_29_M1  0x0A06   /* par:29:-1 */
#define KY_PIECE_PAR_29_1  0x0A07   /* par:29:1 */
#define KY_PIECE_PAR_19_M1  0x0A08   /* par:19:-1 */
#define KY_PIECE_PAR_19_1  0x0A09   /* par:19:1 */
#define KY_PIECE_PC_M1  0x0A0A   /* pc:-1 */
#define KY_PIECE_PC_0  0x0A0B   /* pc:0 */
#define KY_PIECE_PC_1  0x0A0C   /* pc:1 */

/* ---- 系统设置（sys）：中文页 104~105（0 橘、1 蓝），语言 l 的页号 = PG_SYS + l × 2 + 变体 ---- */
#define PG_SYS  104
#define PG_SYS_N  2
#define VP_SYS_LANG  0x1A00   /* 图标区域 ×1 */
#define IC_SYS_LANG  899   /* 各语言各一套图；状态：0=中文 1=英文 */
#define VP_SYS_SW  0x1A01   /* 图标区域 ×2 */
#define IC_SYS_SW  901   /* 状态：0=关 1=开 */
#define FD_SYS_VAL  0x1A03, 3, 2, 300   /* 字段 ×5（每个 5 格，字体 sy40） */
#define KY_SYS_BACK  0x0B01   /* back */
#define KY_SYS_PLANG_M1  0x0B02   /* plang:-1 */
#define KY_SYS_PLANG_1  0x0B03   /* plang:1 */
#define KY_SYS_PAR_21_M1  0x0B04   /* par:21:-1 */
#define KY_SYS_PAR_21_1  0x0B05   /* par:21:1 */
#define KY_SYS_PAR_24_M1  0x0B06   /* par:24:-1 */
#define KY_SYS_PAR_24_1  0x0B07   /* par:24:1 */
#define KY_SYS_PAR_23_M1  0x0B08   /* par:23:-1 */
#define KY_SYS_PAR_23_1  0x0B09   /* par:23:1 */
#define KY_SYS_TOG_SX  0x0B0A   /* tog:sx */
#define KY_SYS_AGING  0x0B0B   /* aging */
#define KY_SYS_PAR_26_M1  0x0B0C   /* par:26:-1 */
#define KY_SYS_PAR_26_1  0x0B0D   /* par:26:1 */

/* ---- 监控（mon）：中文页 112~113（0 橘、1 蓝），语言 l 的页号 = PG_MON + l × 2 + 变体 ---- */
#define PG_MON  112
#define PG_MON_N  2
#define VP_MON_ST  0x1B00   /* 图标区域 ×3 */
#define IC_MON_ST  903   /* 各语言各一套图；状态：0=0灭 1=0亮 2=1灭 3=1亮 4=2灭 5=2亮 */
#define FD_MON_SPD  0x1B03, 4, 2, 340   /* 字段 ×1（每个 7 格，字体 mo65） */
#define FD_MON_VAL  0x1B0A, 6, 0, 360   /* 字段 ×4（每个 6 格，字体 mo41） */
#define KY_MON_BACK  0x0C01   /* back */

/* ---- 版本信息（ver）：中文页 120~121（0 橘、1 蓝），语言 l 的页号 = PG_VER + l × 2 + 变体 ---- */
#define PG_VER  120
#define PG_VER_N  2
#define FD_VER_VAL  0x1C00, 11, 1, 380   /* 字段 ×4（每个 11 格，字体 ve30） */
#define KY_VER_BACK  0x0D01   /* back */

/* ---- 系统调试（dbg）：中文页 128~128，语言 l 的页号 = PG_DBG + l × 1 + 变体 ---- */
#define PG_DBG  128
#define KY_DBG_BACK  0x0E01   /* back */
#define KY_DBG_GO_PEDAL  0x0E02   /* go:pedal */
#define KY_DBG_GO_ANGLE  0x0E03   /* go:angle */
#define KY_DBG_GO_ACT_BX  0x0E04   /* go:act:bx */
#define KY_DBG_GO_ACT_JD  0x0E05   /* go:act:jd */
#define KY_DBG_GO_ORIGIN  0x0E06   /* go:origin */

/* ---- 踏板参数（pedal）：中文页 132~132，语言 l 的页号 = PG_PEDAL + l × 1 + 变体 ---- */
#define PG_PEDAL  132
#define VP_PEDAL_BAR  0x1E00   /* 图标区域 ×1 */
#define IC_PEDAL_BAR  909   /* 状态：0=0 1=1 2=2 3=3 4=4 5=5 6=6 7=7 8=8 9=9 10=10 11=11 12=12 13=13 14=14 15=15 16=16 17=17 18=18 19=19 20=20 21=21 22=22 23=23 24=24 25=25 26=26 27=27 28=28 29=29 30=30 31=31 32=32 33=33 34=34 35=35 36=36 37=37 38=38 39=39 40=40 */
#define VP_PEDAL_ROW  0x1E01   /* 图标区域 ×4 */
#define IC_PEDAL_ROW  950   /* 各语言各一套图；状态：0=普通0 1=普通1 2=普通2 3=普通3 4=选中0 5=选中1 6=选中2 7=选中3 */
#define FD_PEDAL_LIVE  0x1E05, 4, 1, 400   /* 字段 ×1（每个 4 格，字体 pd34） */
#define FD_PEDAL_VAL  0x1E09, 4, 1, 420   /* 字段 ×4（每个 4 格，字体 pd31w） */
#define KY_PEDAL_BACK  0x0F01   /* back */
#define KY_PEDAL_PSAMPLE_0  0x0F02   /* psample:0 */
#define KY_PEDAL_PSAMPLE_1  0x0F03   /* psample:1 */
#define KY_PEDAL_PSAMPLE_2  0x0F04   /* psample:2 */
#define KY_PEDAL_PSAMPLE_3  0x0F05   /* psample:3 */
#define KY_PEDAL_PSAVE2  0x0F06   /* psave2 */

/* ---- 角度测试（angle）：中文页 136~136，语言 l 的页号 = PG_ANGLE + l × 1 + 变体 ---- */
#define PG_ANGLE  136
#define VP_ANGLE_ST  0x1F00   /* 图标区域 ×1 */
#define IC_ANGLE_ST  958   /* 各语言各一套图；状态：0=待机 1=测试中 */
#define FD_ANGLE_VAL  0x1F01, 4, 2, 460   /* 字段 ×1（每个 7 格，字体 an100） */
#define KY_ANGLE_BACK  0x1001   /* back */
#define KY_ANGLE_ASTART  0x1002   /* astart */

/* ---- 动作测试（act）：中文页 140~140，语言 l 的页号 = PG_ACT + l × 1 + 变体 ---- */
#define PG_ACT  140
#define VP_ACT_CARD  0x2000   /* 图标区域 ×2 */
#define IC_ACT_CARD  960   /* 各语言各一套图；状态：0=0 1=0当前 2=1 3=1当前 */
#define KY_ACT_BACK  0x1101   /* back */
#define KY_ACT_TRIG_BX  0x1102   /* trig:bx */
#define KY_ACT_TRIG_JD  0x1103   /* trig:jd */

/* ---- 原点设置（origin）：中文页 144~144，语言 l 的页号 = PG_ORIGIN + l × 1 + 变体 ---- */
#define PG_ORIGIN  144
#define VP_ORIGIN_LAB  0x2100   /* 图标区域 ×4 */
#define IC_ORIGIN_LAB  279   /* 机型图标库 55/15；各语言各一套图；状态：0=P133 1=P134 2=P57 3=P130 */
#define FD_ORIGIN_VAL  0x2104, 4, 2, 320   /* 字段 ×4（每个 7 格，字体 or40） */
#define KY_ORIGIN_BACK  0x1201   /* back */
#define KY_ORIGIN_PAR_133_M1  0x1202   /* par:133:-1 */
#define KY_ORIGIN_PAR_133_1  0x1203   /* par:133:1 */
#define KY_ORIGIN_PAR_134_M1  0x1204   /* par:134:-1 */
#define KY_ORIGIN_PAR_134_1  0x1205   /* par:134:1 */
#define KY_ORIGIN_PAR_57_M1  0x1206   /* par:57:-1 */
#define KY_ORIGIN_PAR_57_1  0x1207   /* par:57:1 */
#define KY_ORIGIN_PAR_130_M1  0x1208   /* par:130:-1 */
#define KY_ORIGIN_PAR_130_1  0x1209   /* par:130:1 */

/* ---- 恢复出厂（reset）：中文页 148~148，语言 l 的页号 = PG_RESET + l × 1 + 变体 ---- */
#define PG_RESET  148
#define KY_RESET_BACK  0x1301   /* back */
#define KY_RESET_DORESET  0x1302   /* doreset */

/* ---- 故障（err）：中文页 152~153（0 默认、1 电源关闭），语言 l 的页号 = PG_ERR + l × 2 + 变体 ---- */
#define PG_ERR  152
#define PG_ERR_N  2
#define VP_ERR_MSG  0x2300   /* 图标区域 ×1 */
#define IC_ERR_MSG  964   /* 各语言各一套图；状态：0=E1 1=E2 2=E4 3=E5 4=E7 5=E12 6=E27 7=E35 8=E36 9=E37 10=E38 11=E39 12=E40 13=E41 14=E42 15=E43 16=E44 17=E45 18=E46 19=E47 20=E48 21=E49 22=E50 23=E51 24=E52 25=E53 26=E54 27=E55 28=E56 29=E57 30=未定义 */
#define VP_ERR_SUB  0x2301   /* 图标区域 ×1 */
#define IC_ERR_SUB  995   /* 各语言各一套图；状态：0=主控上报 1=通讯故障 */
#define FD_ERR_CODE  0x2302, 4, 2, 480   /* 字段 ×1（每个 7 格，字体 er115） */
#define KY_ERR_ERRCLR  0x1401   /* errclr */
#define KY_ERR_GO_MON  0x1402   /* go:mon */
#define KY_ERR_GO_P1  0x1403   /* go:p1 */
#define KY_ERR_GO_P2  0x1404   /* go:@p2 */

/* ---- 计件报警（alarm）：中文页 160~160，语言 l 的页号 = PG_ALARM + l × 1 + 变体 ---- */
#define PG_ALARM  160
#define KY_ALARM_ALARMOK  0x1501   /* alarmok */

#endif
