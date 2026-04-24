//final worked program 
#include"LPC21xx.H"
#include<stdio.h>
#include<string.h>
void uart0_config(void);
void uart1_config(void);
void uart0rx_irq(void) __irq;
void uart1rx_irq(void) __irq;
void uart0tx(char);
void uart1tx(char);
void uart0str(char*);
void uart1str(char*);

unsigned char esp01_buff[100];
unsigned char hypertrm_buff[100];
unsigned char etxbuff[100];
unsigned char htxbuff[100];
unsigned int hb = 0;
unsigned int eb = 0;
unsigned char hbuffullflag = 0;
unsigned char ebuffullflag = 0;
int main()
{
    VICIntSelect = 0;//all are IRQ
    uart0_config();//initate uart0
    uart1_config();//initate uart1
    VICVectCntl0 = 0x20|6;//uart0 for vic slot0
    VICVectCntl1 = 0x20|7;//uart1 for vic slot1
    VICVectAddr0 =(unsigned int)uart0rx_irq;//addr of isr
    VICVectAddr1 =(unsigned int)uart1rx_irq;//addr of isr
    U0IER = 1<<0;//enable uart0 recive interupt
    U1IER = 1<<0;//enable uart1 recive interupt
    VICIntEnable = (1<<6)|(1<<7);//enable the both interupt
	  uart1str("espo1 is here\r\n");
		uart0str("hyperterminal is here\r\n");
	  /*main line code*/
    while(1)
    {
        if(hbuffullflag)
        {
            memset(etxbuff,'\0',100);
            strcpy(etxbuff,hypertrm_buff);
            uart1str(etxbuff);
            hbuffullflag = 0;
        }
        if(ebuffullflag)
        {
           memset(htxbuff,'\0',100);
            strcpy(htxbuff,esp01_buff);
            uart0str(htxbuff);
            ebuffullflag = 0;
        }

    }
}
void uart0_config(void)
{
    PINSEL0 |= 0x05;//configure uart0 tx rx
    U0LCR = 0x83;// dlab free
    U0DLL = 97;//assign latch
    U0DLM = 0;//assign latch
    U0LCR = 0x3;//dlab lock
}
void uart1_config(void)
{
    PINSEL0 |= (0x01<<16)|(0x01<<18);//configure uart1 tx rx
    U1LCR = 0x83;// dlab free 
    U1DLL = 97;//assign latch
    U1DLM = 0;//assign latch
    U1LCR = 0x3;//dlab lock 
}
void uart0rx_irq(void) __irq
{
	  
    unsigned char iir;
    iir = U0IIR&0xe;
    if(iir== 0x4)//
    {
				hypertrm_buff[hb++] = U0RBR;
        if((hypertrm_buff[hb-1]=='\r')||(hypertrm_buff[hb-1]=='\n'))
        {
            hbuffullflag =1;//to indicate that the hypterbuff is full
						hypertrm_buff[hb++] = '\n';//new line 
            hypertrm_buff[hb] = '\0';//end the string
            hb = 0;
        }
    }
    VICVectAddr = 0;
}
void uart1rx_irq(void) __irq
{	
    unsigned char iir;
    iir = U1IIR&0xe;
    if(iir== 0x4)//
    {
        esp01_buff[eb++] = U1RBR;
        if(((esp01_buff[eb-1])=='>')||((esp01_buff[eb-1])=='\r')||((esp01_buff[eb-1])=='\n'))
        {
            ebuffullflag =1;//to indicate that the espbuff is full
            esp01_buff[eb++] = '\n';
						esp01_buff[eb] = '\0';
            eb = 0;
        }
    }
    VICVectAddr = 0;
}
void uart0tx(char tx)
{
    U0THR = tx;
    while(((U0LSR>>5)&1)==0);
}
void uart1tx(char tx)
{
    U1THR = tx;
    while(((U1LSR>>5)&1)==0);
}
void uart0str(char* s)
{
    while(*s)
    {
        uart0tx(*s++);
    }
}
void uart1str(char* s)
{
    while(*s)
    {
        uart1tx(*s++);
    }
}

