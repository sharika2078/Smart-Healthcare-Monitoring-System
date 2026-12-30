#include<lpc21xx.h>
#include"headerp.h"
void delay_ms(unsigned int data)
{
T0PR=15000-1;
T0TC=0;
T0PC=0;
T0TCR=1;
while(T0TC<=data);
T0TCR=0;
}
