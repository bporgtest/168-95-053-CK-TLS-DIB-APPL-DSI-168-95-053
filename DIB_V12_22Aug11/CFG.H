/*
|========================================================
|  SIB_CFG.H   -   Configuration Parameter Defines
|========================================================
*/


// *** Global Values ***
// Values defined here are owned by CFG.C module and
// are "extern" to other modules.
//
#ifdef  CFG_C
  #define   _EXTRN_          // inside CFG.C
#else
  #define   _EXTRN_  extern
// all other modules
#endif

//  config[] array holds parameter values which are
//  accessed by various program routines at run time.
//  They are initialized to the values stored in FLASH and
//  can be updated using enter_config() routines.
//
#define  CONFIG_SIZE    128         /* smallest FLASH sector is 512 bytes, be don't need that much */
_EXTRN_  int xdata config[CONFIG_SIZE];
// Define locations of CONFIG[] array



// ID Configuration Block
#define   CFG_ID_BLOCK              0   // Start of ID Block
#define   CFG_DEV_ID                0   // Device ID
#define   CFG_CAPABILITIES          1   // E-Stop Capabilites
  // LSB - E-Stop Capabilities:
  #define  ESCAP_GEN_1         0x01    // Device generates Local ES #1
  #define  ESCAP_GEN_2         0x02    // Device generates Local ES #2
  #define  ESCAP_GEN_3         0x04    // Device generates Local ES #3
  #define  ESCAP_GEN_4         0x08    // Device generates Local ES #4
  #define  ESCAP_REQUIRED      0x10    // Device requires System E-Stop
  #define  ESCAP_STAT_AVAIL    0x20    // Device provides System E-Stop status
  #define  ESCAP_RST_TO_CLR    0x40    // Device requires reset to clear Local E-stop
  #define  ESCAP_RSV_7         0x80    // Reserved

  // MSB - Lock Capabilities:
  #define  LKCAP_GEN           0x01    // Device can generate Local Lock
  #define  LKCAP_REQUIRED      0x02    // Device requires System Lock
  #define  LKCAP_STAT_AVAIL    0x04    // Device provides System Lock status
  #define  LKCAP_RST_TO_CLR    0x08    // Device requires reset to clear Local Lock
  #define  LKCAP_RSV_4         0x10    // Reserved
  #define  LKCAP_RSV_5         0x20    // Reserved
  #define  LKCAP_RSV_6         0x40    // Reserved
  #define  LKCAP_RSV_7         0x80    // Reserved


#define   CFG_ID_RESV1              2   // Spare ID
#define   CFG_ID_RESV2              3   // Spare ID
#define   CFG_DEV_NAM               4   // Device Name String [0][1]
#define   CFG_DEV_NAM_2             5   // [2][3]
#define   CFG_DEV_NAM_4             6   // [4][5]
#define   CFG_DEV_NAM_6             7   // [6][7]
#define   CFG_DEV_NAM_8             8   // [8][9]
#define   CFG_DEV_NAM_10            9   // [10][11]
#define   CFG_DEV_NAM_12           10   // [12][13]
#define   CFG_DEV_NAM_14           11   // [14][15]
#define   CFG_DEV_NAM_16           12   // [16][17]
#define   CFG_DEV_NAM_18           13   // [18][19]
#define   CFG_ID_CRC               14   // CRC for ID Block

#define   CFG_COMM_TMOUT           15   // Run mode Comm Timeout (msec)
#define   CFG_STBY_TMOUT           16   // Standby Comm Timeout (msec)
#define   CFG_STAT_DLY             17   // Delay for status check (msec)
#define   CFG_ERR_ENB              18   // Error mask
   #define   ERR_CFG_ENB    0x01    // 1=enable: DIB_CFG_CRC_ERR, DIB_CFG_DEF_ERR
   #define   ERR_COMM_ENB   0x02    // 1=enable: DIB_BADCRC_ERR, DIB_BADCMD_ERR, DIB_BADLEN_ERR,DIB_FIFO_ERR
   #define   ERR_TMOUT_ENB  0x04    // 1=enable: DIB_TMOUT_ERR, DIB_NRDY_ERR
   #define   ERR_CAB_ENB    0x08    // 1=enable: DIB_ESCAB_ERR, DIB_LKCAB_ERR
   #define   ERR_STAT_ENB   0x10    // 1=enable: DIB_ESSTAT_ERR, DIB_LKSTAT_ERR
   #define   ERR_CAN_ENB    0x20    // 1=enable: DIB_CANOVR_ERR

#if (USE_ADC)
#define   CFG_V24_OFFS             19   // V24 Monitor Offset (ADC)
#define   CFG_V24_SCALER           20   // V24 Monitor Scaler (V*10*4096/ADC)
#define   CFG_V24_LOLIM            21   // V24 Low Error Limit (0.1V)

#if (BOARD == AMM)
#define   CFG_VAMM_OFFS            22   // VAMM Monitor Offset (ADC)
#define   CFG_VAMM_SCALER          23   // VAMM Monitor Scaler (V*10*4096/ADC)
#define   CFG_VAMM_LOLIM           24   // VAMM Low Error Limit (0.1V)
#endif  // AMM

#endif // USE_ADC

#if (BOARD == SIB)
/* Simulator Values  */
#define   CFG_SIB_NODE             32   /* SIB Node #0-15 */
#define   CFG_CAN_SI20_TIM         33   /* How often to send SI20 (msec) */
#define   CFG_CAN_SI30_TIM         34   /* How often to send SI30 (msec) */
#define   CFG_CAN_NS2_RX_TMOUT     35   /* NS2 timeout (msec) */
#define   CFG_CAN_SI20_TXDLY       36   /* Min time between SI20 (msec) (255max) */
#define   CFG_CAN_SI30_TXDLY       37   /* Min time between SI30 (msec) (255max) */
#endif 

#define   CFG_BAUD_DIV             64   // Baud Divisor

#define   CFG_VERS                126   // CFG Default Version #
#define   CFG_SERNO               127   // Unit Serial Number




//
//  Define an array in CODE space, starting at loc. 0xF800.
//  This is the last available FLASH 512 byte block available,
//  which is used here for nv data.
//
//  Note: Last usable CODE memory is 0xF7FF.
//
//  It can then be read as a simple array:
//     val = cfg_dat_rd[i];
//  or written
//     cfg_dat_wr[i] = val;
//
//  Note special bits in PSCTL reg must be enabled for
//  access to be allowed.  When enabled, reads
//  are from CODE memory.  When enabled writes are to
//  XDATA memory.
//
//  Note: Page from 0xFA00-FBFF is reserved for the Security LOCK byte
//        and connot be used for normal data or code storage.
//
//  Values can be READ from this sector
#define  cfg_dat_rd ((int code *) 0xF800)
//  Values can be WRITTEN to this sector (PSWE=1) (one byte at a time!)
#define  cfg_dat_wr ((BYTE xdata *) 0xF800)


/*
|   Array of default values for CONFIG[]
|
|   This values are to be loaded into the config[] array once
|   when system is first initialized.
|
|   Unused locations are 0xFFFF to avoid extra FLASH writes.
*/
_EXTRN_ const int code cfg_def[CONFIG_SIZE]
    #ifdef CFG_C
     = {

// Device ID Config
#if (BOARD == ESM)    // Table Module has specific values
/*  CFG_DEV_ID                0   */ 105,
/*  CFG_CAPABILITIES          1   */ 0x0633,
/*  CFG_ID_RESV1              2   */ 0x0,
/*  CFG_ID_RESV2              3   */ 0x0,
/*  CFG_DEV_NAM               4   */ 'S'+'t'*256,
/*  CFG_DEV_NAM_2             5   */ 'a'+'n'*256,
/*  CFG_DEV_NAM_4             6   */ 'd'+'a'*256,
/*  CFG_DEV_NAM_6             7   */ 'r'+'d'*256,
/*  CFG_DEV_NAM_8             8   */ 'C'+'o'*256,
/*  CFG_DEV_NAM_10            9   */ 'u'+'c'*256,

/*  CFG_DEV_NAM_12           10   */ 'h'+0*256,
/*  CFG_DEV_NAM_14           11   */   0,
/*  CFG_DEV_NAM_16           12   */   0,
/*  CFG_DEV_NAM_18           13   */   0,
#elif (BOARD == AMM)    // AMM has specific values
/*  CFG_DEV_ID                0   */ 101,
/*  CFG_CAPABILITIES          1   */ 0x0731,
/*  CFG_ID_RESV1              2   */ 0x0,
/*  CFG_ID_RESV2              3   */ 0x0,
/*  CFG_DEV_NAM               4   */ 'L'+'i'*256,
/*  CFG_DEV_NAM_2             5   */ 'n'+'a'*256,
/*  CFG_DEV_NAM_4             6   */ 'c'+ 0*256,
/*  CFG_DEV_NAM_6             7   */   0,
/*  CFG_DEV_NAM_8             8   */   0,
/*  CFG_DEV_NAM_10            9   */   0,
/*  CFG_DEV_NAM_12           10   */   0,
/*  CFG_DEV_NAM_14           11   */   0,
/*  CFG_DEV_NAM_16           12   */   0,
/*  CFG_DEV_NAM_18           13   */   0,
#elif (BOARD == TLS)    // TLS has specific values
/*  CFG_DEV_ID                0   */ 103,
/*  CFG_CAPABILITIES          1   */ 0x0630,
/*  CFG_ID_RESV1              2   */ 0x0,
/*  CFG_ID_RESV2              3   */ 0x0,
/*  CFG_DEV_NAM               4   */ 'I'+'m'*256,
/*  CFG_DEV_NAM_2             5   */ 'a'+'g'*256,
/*  CFG_DEV_NAM_4             6   */ 'i'+'n'*256,
/*  CFG_DEV_NAM_6             7   */ 'g'+'S'*256,
/*  CFG_DEV_NAM_8             8   */ 'y'+'s'*256,
/*  CFG_DEV_NAM_10            9   */ 't'+'e'*256,
/*  CFG_DEV_NAM_12           10   */ 'm'+0*256,
/*  CFG_DEV_NAM_14           11   */   0,
/*  CFG_DEV_NAM_16           12   */   0,
/*  CFG_DEV_NAM_18           13   */   0,
#elif (BOARD == CAS)    // CAS has specific values  CollisionAvoidance
/*  CFG_DEV_ID                0   */ 110,
/*  CFG_CAPABILITIES          1   */ 0x0100,   // LK: 00  ES: 01
/*  CFG_ID_RESV1              2   */ 0x0,
/*  CFG_ID_RESV2              3   */ 0x0,
/*  CFG_DEV_NAM               4   */ 'C'+'o'*256,
/*  CFG_DEV_NAM_2             5   */ 'l'+'l'*256,
/*  CFG_DEV_NAM_4             6   */ 'i'+'s'*256,
/*  CFG_DEV_NAM_6             7   */ 'i'+'o'*256,
/*  CFG_DEV_NAM_8             8   */ 'n'+'A'*256,
/*  CFG_DEV_NAM_10            9   */ 'v'+'o'*256,
/*  CFG_DEV_NAM_12           10   */ 'i'+'d'*256,
/*  CFG_DEV_NAM_14           11   */ 'a'+'n'*256,
/*  CFG_DEV_NAM_16           12   */ 'c'+'e'*256,
/*  CFG_DEV_NAM_18           13   */   0,
#elif (BOARD == SCS)    // SCS has specific values  Collimation
/*  CFG_DEV_ID                0   */ 102,
/*  CFG_CAPABILITIES          1   */ 0x0730,   // LK: 07  ES: 30
/*  CFG_ID_RESV1              2   */ 0x0,
/*  CFG_ID_RESV2              3   */ 0x0,
/*  CFG_DEV_NAM               4   */ 'C'+'o'*256,
/*  CFG_DEV_NAM_2             5   */ 'l'+'l'*256,
/*  CFG_DEV_NAM_4             6   */ 'i'+'m'*256,
/*  CFG_DEV_NAM_6             7   */ 'a'+'t'*256,
/*  CFG_DEV_NAM_8             8   */ 'i'+'o'*256,
/*  CFG_DEV_NAM_10            9   */ 'n'+ 0 *256,
/*  CFG_DEV_NAM_12           10   */   0,
/*  CFG_DEV_NAM_14           11   */   0,
/*  CFG_DEV_NAM_16           12   */   0,
/*  CFG_DEV_NAM_18           13   */   0,
#elif (BOARD == CIB)    // DIB has specific values:  Wall&DoorSwitch
/*  CFG_DEV_ID                0   */ 106,
/*  CFG_CAPABILITIES          1   */ 0x010F,   // LK: 01  ES: 0F
/*  CFG_ID_RESV1              2   */ 0x0,
/*  CFG_ID_RESV2              3   */ 0x0,
/*  CFG_DEV_NAM               4   */ 'W'+'a'*256,
/*  CFG_DEV_NAM_2             5   */ 'l'+'l'*256,
/*  CFG_DEV_NAM_4             6   */ '&'+'D'*256,
/*  CFG_DEV_NAM_6             7   */ 'o'+'o'*256,
/*  CFG_DEV_NAM_8             8   */ 'r'+'S'*256,
/*  CFG_DEV_NAM_10            9   */ 'w'+'i'*256,
/*  CFG_DEV_NAM_12           10   */ 't'+'c'*256,
/*  CFG_DEV_NAM_14           11   */ 'h'+ 0 *256,
/*  CFG_DEV_NAM_16           12   */   0,
/*  CFG_DEV_NAM_18           13   */   0,
#elif (BOARD == OPR)    // OPR has specific values:  OperatorPanel
/*  CFG_DEV_ID                0   */ 100,
/*  CFG_CAPABILITIES          1   */ 0x0001,   // LK: 00  ES: 01
/*  CFG_ID_RESV1              2   */ 0x0,
/*  CFG_ID_RESV2              3   */ 0x0,
/*  CFG_DEV_NAM               4   */ 'O'+'p'*256,
/*  CFG_DEV_NAM_2             5   */ 'e'+'r'*256,
/*  CFG_DEV_NAM_4             6   */ 'a'+'t'*256,
/*  CFG_DEV_NAM_6             7   */ 'o'+'r'*256,
/*  CFG_DEV_NAM_8             8   */ 'P'+'a'*256,
/*  CFG_DEV_NAM_10            9   */ 'n'+'e'*256,
/*  CFG_DEV_NAM_12           10   */ 'l'+ 0 *256,
/*  CFG_DEV_NAM_14           11   */   0,
/*  CFG_DEV_NAM_16           12   */   0,
/*  CFG_DEV_NAM_18           13   */   0,
#else
/*  CFG_DEV_ID                0   */ 4001,
/*  CFG_CAPABILITIES          1   */ 0x0731,
/*  CFG_ID_RESV1              2   */ 0x0,
/*  CFG_ID_RESV2              3   */ 0x0,
/*  CFG_DEV_NAM               4   */ 'G'+'e'*256,
/*  CFG_DEV_NAM_2             5   */ 'n'+'e'*256,
/*  CFG_DEV_NAM_4             6   */ 'r'+'i'*256,
/*  CFG_DEV_NAM_6             7   */ 'c'+' '*256,
/*  CFG_DEV_NAM_8             8   */ 'D'+'e'*256,
/*  CFG_DEV_NAM_10            9   */ 'v'+'i'*256,

/*  CFG_DEV_NAM_12           10   */ 'c'+'e'*256,
/*  CFG_DEV_NAM_14           11   */   0,
/*  CFG_DEV_NAM_16           12   */   0,
/*  CFG_DEV_NAM_18           13   */   0,
#endif
/*  CFG_ID_CRC               14   */ 0x0,


/*  CFG_COMM_TMOUT           15   */    50,   /* Run mode comm timeout (msec) */
/*  CFG_STBY_TMOUT           16   */   500,   /* Standby mode Comm Timeout (msec) */
/*  CFG_STAT_DLY             17   */   500,   /* Delay for status check (msec) */
/*  CFG_ERR_ENB              18   */  0xFF,   /* Error mask */

#if (BOARD == AMM)
/*  CFG_V24_OFFS             19   */     0,   /* V24 Monitor Offset (ADC) */
/*  CFG_V24_SCALER           20   */   270,   /* V24 Monitor Scaler (V*10*4096/ADC) */
/*  CFG_V24_LOLIM            21   */   200,   /* V24 Low Error Limit (0.1V) */
/*  CFG_VAMM_OFFS            22   */     0,   /* VAMM Monitor Offset (ADC) */
/*  CFG_VAMM_SCALER          23   */   346,   /* VAMM Monitor Scaler (V*10*4096/ADC) */
/*  CFG_VAMM_LOLIM           24   */   200,   /* VAMM Low Error Limit (0.1V) */
#elif (BOARD == TLS)
/*  CFG_V24_OFFS             19   */     0,   /* V24 Monitor Offset (ADC) */
/*  CFG_V24_SCALER           20   */   270,   /* V24 Monitor Scaler (V*10*4096/ADC) */
/*  CFG_V24_LOLIM            21   */   200,   /* V24 Low Error Limit (0.1V) */
/*                           22   */ 0x0,
/*                           23   */ 0x0,
/*                           24   */ 0x0,
#elif (BOARD == CAS)
/*  CFG_V24_OFFS             19   */     0,   /* V24 Monitor Offset (ADC) */
/*  CFG_V24_SCALER           20   */   270,   /* V24 Monitor Scaler (V*10*4096/ADC) */
/*  CFG_V24_LOLIM            21   */   200,   /* V24 Low Error Limit (0.1V) */
/*                           22   */ 0x0,
/*                           23   */ 0x0,
/*                           24   */ 0x0,
#elif (BOARD == SCS)
/*  CFG_V24_OFFS             19   */     0,   /* V24 Monitor Offset (ADC) */
/*  CFG_V24_SCALER           20   */   270,   /* V24 Monitor Scaler (V*10*4096/ADC) */
/*  CFG_V24_LOLIM            21   */   200,   /* V24 Low Error Limit (0.1V) */
/*                           22   */ 0x0,
/*                           23   */ 0x0,
/*                           24   */ 0x0,
#elif (BOARD == CIB)
/*  CFG_V24_OFFS             19   */     0,   /* V24 Monitor Offset (ADC) */
/*  CFG_V24_SCALER           20   */   270,   /* V24 Monitor Scaler (V*10*4096/ADC) */
/*  CFG_V24_LOLIM            21   */   200,   /* V24 Low Error Limit (0.1V) */
/*                           22   */ 0x0,
/*                           23   */ 0x0,
/*                           24   */ 0x0,
#elif (BOARD == OPR)
/*  CFG_V24_OFFS             19   */     0,   /* V24 Monitor Offset (ADC) */
/*  CFG_V24_SCALER           20   */   270,   /* V24 Monitor Scaler (V*10*4096/ADC) */
/*  CFG_V24_LOLIM            21   */   200,   /* V24 Low Error Limit (0.1V) */
/*                           22   */ 0x0,
/*                           23   */ 0x0,
/*                           24   */ 0x0,
#else
/*                           19   */ 0x0,
/*                           20   */ 0x0,
/*                           21   */ 0x0,
/*                           22   */ 0x0,
/*                           23   */ 0x0,
/*                           24   */ 0x0,
#endif  // AMM

/*                           25   */ 0x0,
/*                           26   */ 0x0,
/*                           27   */ 0x0,
/*                           28   */ 0x0,
/*                           29   */ 0x0,

/*                           30   */ 0x0,
/*                           31   */ 0x0,

#if (BOARD == SIB)
/*  CFG_SIB_NODE             32  */      0,     /* SIB Node #0-15 */
/*  CFG_CAN_SI20_TIM         33  */    250,     /* How often to send SI20 (msec) */
/*  CFG_CAN_SI30_TIM         34  */   1000,     /* How often to send SI30 (msec) */
/*  CFG_CAN_NS2_RX_TMOUT     35  */   2000,     /* NS2 timeout (msec) */

/*  CFG_CAN_SI20_TXDLY       36  */    100,     /* Min time between SI20 (msec)(255max) */
/*  CFG_CAN_SI30_TXDLY       37  */    100,     /* Min time between SI30 (msec)(255max) */
#else
/*                           32   */ 0x0,
/*                           33   */ 0x0,
/*                           34   */ 0x0,
/*                           35   */ 0x0,
/*                           36   */ 0x0,
/*                           37   */ 0x0,
#endif

/*                           38   */ 0x0,
/*                           39   */ 0x0,

/*                           40   */ 0x0,
/*                           41   */ 0x0,
/*                           42   */ 0x0,
/*                           43   */ 0x0,
/*                           44   */ 0x0,
/*                           45   */ 0x0,
/*                           46   */ 0x0,
/*                           47   */ 0x0,
/*                           48   */ 0x0,
/*                           49   */ 0x0,

/*                           50   */ 0x0,
/*                           51   */ 0x0,
/*                           52   */ 0x0,
/*                           53   */ 0x0,
/*                           54   */ 0x0,
/*                           55   */ 0x0,
/*                           56   */ 0x0,
/*                           57   */ 0x0,
/*                           58   */ 0x0,
/*                           59   */ 0x0,

/*                           60   */ 0x0,
/*                           61   */ 0x0,
/*                           62   */ 0x0,
/*                           63   */ 0x0,


/* CFG_BAUD_DIV              64   */  24,

/*                           65   */ 0x0,
/*                           66   */ 0x0,
/*                           67   */ 0x0,
/*                           68   */ 0x0,
/*                           69   */ 0x0,

/*                           70   */ 0x0,
/*                           71   */ 0x0,
/*                           72   */ 0x0,
/*                           73   */ 0x0,
/*                           74   */ 0x0,
/*                           75   */ 0x0,
/*                           76   */ 0x0,
/*                           77   */ 0x0,
/*                           78   */ 0x0,
/*                           79   */ 0x0,

/*                           80   */ 0x0,
/*                           81   */ 0x0,
/*                           82   */ 0x0,
/*                           83   */ 0x0,
/*                           84   */ 0x0,
/*                           85   */ 0x0,
/*                           86   */ 0x0,
/*                           87   */ 0x0,
/*                           88   */ 0x0,
/*                           89   */ 0x0,

/*                           90   */ 0x0,
/*                           91   */ 0x0,
/*                           92   */ 0x0,
/*                           93   */ 0x0,
/*                           94   */ 0x0,
/*                           95   */ 0x0,
/*                           96   */ 0x0,
/*                           97   */ 0x0,
/*                           98   */ 0x0,
/*                           99   */ 0x0,

/*                          100   */ 0x0,
/*                          101   */ 0x0,
/*                          102   */ 0x0,
/*                          103   */ 0x0,
/*                          104   */ 0x0,
/*                          105   */ 0x0,
/*                          106   */ 0x0,
/*                          107   */ 0x0,
/*                          108   */ 0x0,
/*                          109   */ 0x0,

/*                          110   */ 0x0,
/*                          111   */ 0x0,
/*                          112   */ 0x0,
/*                          113   */ 0x0,
/*                          114   */ 0x0,
/*                          115   */ 0x0,
/*                          116   */ 0x0,
/*                          117   */ 0x0,
/*                          118   */ 0x0,
/*                          119   */ 0x0,

/*                          120   */ 0x0,
/*                          121   */ 0x0,
/*                          122   */ 0x0,
/*                          123   */ 0x0,
/*                          124   */ 0x0,
/*                          125   */ 0x0,

/*   CFG_VERS                126   */ 2,        // CFG Default Version #
/*   CFG_SERNO               127   */ 0         // Unit Serial Number

}
#endif
;

// *** function prototypes ***
void cfg_save(void);
void cfg_init(void);
void cfg_load_def(void);
WORD cfg_calc_crc(BYTE start, BYTE end);


#undef  _EXTRN_

/* end CFG.H */


