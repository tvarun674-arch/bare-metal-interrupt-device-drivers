typedef unsigned long u64;
typedef unsigned int u32;
#define MTIME (*(volatile u64*)0x0200bff8UL)
#define CMP (*(volatile u64*)0x02004000UL)
#define MSIP (*(volatile u32*)0x02000000UL)
static volatile unsigned char *const uart=(void*)0x10000000UL;
static volatile u32 timer_count,soft_count,order_count,order[4];
static void puts_uart(const char*s){while(*s){while(!(uart[5]&32)){}uart[0]=*s++;}}
static void finish(int ok){puts_uart(ok?"PASS: all interrupt checks\n":"FAIL\n");*(volatile u32*)0x100000=ok?0x5555:0x13333;for(;;){}}
static void check(int ok,const char*s){if(!ok)finish(0);puts_uart(s);}
static void global_on(void){asm volatile("csrsi mstatus,8":::"memory");}
static void global_off(void){asm volatile("csrci mstatus,8":::"memory");}
static void mask(u64 bits){asm volatile("csrw mie,%0"::"r"(bits):"memory");}
static void wait_ticks(u64 n){u64 end=MTIME+n;while(MTIME<end){}}
void isr(void){u64 cause;asm volatile("csrr %0,mcause":"=r"(cause));if(cause==(1UL<<63|7)){CMP=~0UL;timer_count++;if(order_count<4)order[order_count++]=7;}else if(cause==(1UL<<63|3)){MSIP=0;soft_count++;if(order_count<4)order[order_count++]=3;}else finish(0);}
void boot(void){
 global_off();mask(0);CMP=~0UL;MSIP=0;timer_count=soft_count=order_count=0;
 puts_uart("PASS: UART transmit\n");
 mask(1UL<<7);CMP=MTIME+10000;wait_ticks(30000);check(timer_count==0,"PASS: global masking\n");
 global_on();wait_ticks(30000);check(timer_count==1,"PASS: timer ISR\n");
 mask(0);CMP=MTIME+10000;wait_ticks(30000);check(timer_count==1,"PASS: source masking\n");
 mask(1UL<<7);wait_ticks(30000);check(timer_count==2,"PASS: pending timer delivery\n");
 global_off();order_count=0;mask((1UL<<7)|(1UL<<3));CMP=MTIME+10000;MSIP=1;wait_ticks(30000);
 global_on();wait_ticks(30000);global_off();
 check(soft_count==1&&timer_count==3&&order_count==2&&order[0]==3&&order[1]==7,"PASS: software before timer priority\n");
 finish(1);
}
