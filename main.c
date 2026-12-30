#include <LPC21xx.H>
#include <stdio.h>
#include "headerp.h"
#include "max.h"
#include "spo2.h"
#include "filter.h"
#include "heartrate.h"

#define led (1<<17)

#define IR_FINGER_MIN 50000UL
#define IR_SAT        250000UL

#define HR_LOW  60
#define HR_HIGH 120

MAX_ST sensor;

u8 spo2 = 0;
u8 ox = 0;

u16 hr = 0;
s16 ir_filtered;

unsigned int hh,mm,ss;
unsigned int day,month,year;
unsigned int hh12;

char a[100];
char *ampm;
char line[40];

float avg1;

int main(void)
{
    char data[100];

    u16 sensor_count = 0;
    u16 rtc_count = 0;

    /* UART */
    uart0_init(9600);

    /* I2C */
    i2c_init();

    /* Initialize filters */
    Filter_Init();

    /* Initialize Heart Rate */
    HeartRate_Init();

    /* MAX30102 */
    max_init();

    /* Initialize SpO2 */
    SpO2_Init();

    /* RTC */
    rtc_init();

    /* ADC */
    adc_init();

    read_temp();

    IODIR0 = led;
    IOSET0 = led;

    while(1)
    {
        /************ MAX30102 ************/

        max_readfifo(&sensor);

        /* FINGER PLACEMENT DETECTION */

        if(sensor.ir < IR_FINGER_MIN ||
           sensor.ir > IR_SAT)
        {
            hr = 0;
            spo2 = 0;
            ox = 0;

            HeartRate_Init();
            Filter_Init();
            SpO2_Init();
        }
        else
        {
            /************ HEART RATE ************/

            ir_filtered = DC_Remove(sensor.ir);

            ir_filtered = Moving_Average(ir_filtered);

            HeartRate_Process(ir_filtered);

            hr = Get_BPM();

            /************ SPO2 ************/

            SpO2_Process(sensor.red, sensor.ir);

            spo2 = Get_SpO2();

            ox = spo2;
        }

        sensor_count++;
        rtc_count++;

        /************ EVERY 1 SECOND ************/

        if(sensor_count >= 100)
        {
            sensor_count = 0;

            if(sensor.ir < IR_FINGER_MIN ||
               sensor.ir > IR_SAT)
            {
                uart0_tx_string("**********Finger not placed*********\r\n");
            }
            else
            {
                sprintf(data,
                        "SpO2:%d  Heart Rate:%d\r\n",
                        spo2,hr);

                uart0_tx_string(data);

                if(ox < 93)
                {
                    uart0_tx_string(
                    "WARNING: LOW SPO2\r\n");
                }
                else
                {
                    uart0_tx_string(
                    "SPO2 NORMAL\r\n");
                }
            }
        }

        /************ RTC CONDITION ************/

        if(rtc_count >= 200)
        {
            uart0_tx_string("RTC condition entered\r\n");

            rtc_count = 0;

            rtc_get_time(&hh,&mm,&ss);

            rtc_get_date(&day,&month,&year);

            ampm = (hh >= 12) ? "PM" : "AM";

            hh12 = hh % 12;

            if(hh12 == 0)
                hh12 = 12;

            sprintf(line,
                    "%02u:%02u:%02u %s %02u|%02u|%02u",
                    hh12,mm,ss,ampm,
                    day,month,year%100);

            uart0_tx_string(line);

            uart0_tx_string("\r\n");

            /************ TEMPERATURE ************/

            avg1 = read_temp();

            if(avg1 >= 45)
            {
                IOCLR0 = led;
                delay_ms(2);
            }
            else
            {
                IOSET0 = led;
                delay_ms(2);
            }

            sprintf(a,"temperature:%.2f\r\n",avg1);

            uart0_tx_string(a);
        }

        delay_ms(2);
    }
}
		
