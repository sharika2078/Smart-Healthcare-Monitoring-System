typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short int u16;
typedef short int s16;


#define max_write 0xAE
#define max_read 0xAF


extern void uart0_init(unsigned int baud);
extern void uart0_tx(unsigned char data);
extern	unsigned char uart0_rx(void);
extern	void uart0_tx_string(char *ptr);
extern	void uart0_rx_string(signed char *p,signed int max_size);
extern	void uart0_tx_integer(signed int num);

extern	void i2c_init(void);
extern	void i2c_send(u8 sa,u8 mr,u8 data);
extern	u8 i2c_receive(u8 sa, u8 mr);
extern void i2c_read_buf(u8 sa,u8 mr,u8 *buf,u8 len);

extern void delay_ms(unsigned int data);
extern void max_init(void);

extern void adc_init(void);
extern unsigned int adc_read(unsigned int ch_num);
extern void rtc_init(void);
extern void rtc_get_time(unsigned int *h,unsigned int *m,unsigned int * s);
extern void rtc_get_date(unsigned int * d,unsigned int * mon,unsigned int * y);
extern float read_temp(void);
