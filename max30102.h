#include"headerp.h"

 #define REG_FIFO_WR_PTR  0X04
 #define REG_OVF_COUNTER  0X05
 #define REG_FIFO_RD_PTR  0X06
 #define REG_FIFO_CONFIG  0X08
 #define REG_FIFO_DATA    0X07

 #define REG_MODE_CONFIG  0X09
 #define REG_SP02_CONFIG  0X0A

 #define REG_LED1_PA  0X0C
 #define REG_LED2_PA  0X0D

 #define REG_PART_ID  0XFF

 typedef struct
 {
 u32 red;
 u32 ir;
 
 }MAX_ST;

extern void max_init(void);
extern void max_reset(void);

extern void max_readfifo(MAX_ST *sample);

extern u8 max_getwrite_ptr(void);
extern u8 max_getread_ptr(void);

extern void max_dump_register(void);
