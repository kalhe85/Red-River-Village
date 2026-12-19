/* hàm hỗ trợ tối thiểu cho trình biên dịch: chia số nguyên, chép bộ nhớ */
typedef unsigned int u32; typedef unsigned char u8; typedef unsigned long long u64;
u64 __aeabi_uidivmod(u32 n,u32 d){u32 q=0;if(!d)return n;
#if __ARM_ARCH>=5
  int s=__builtin_clz(d)-(n?__builtin_clz(n):32);if(s<0)return (u64)n<<32;
#else
  int s=0;while(s<31&&!(d>>(31-s)&1)&&(d<<(s+1))<=n)s++;
#endif
  for(;s>=0;s--)if((n>>s)>=d){n-=d<<s;q|=1u<<s;}
  return (u64)n<<32|q;}
u32 __aeabi_uidiv(u32 n,u32 d){return (u32)__aeabi_uidivmod(n,d);}
u64 __aeabi_idivmod(int n,int d){u32 a=n<0?-(u32)n:n,b=d<0?-(u32)d:d;u64 r=__aeabi_uidivmod(a,b);u32 q=(u32)r,m=r>>32;if((n^d)<0)q=-q;if(n<0)m=-m;return (u64)m<<32|q;}
int __aeabi_idiv(int n,int d){return (int)__aeabi_idivmod(n,d);}
void*memcpy(void*d,const void*s,u32 n){u8*a=d;const u8*b=s;if(!(((u32)a|(u32)b)&3)){for(;n>=4;n-=4,a+=4,b+=4)*(u32*)a=*(const u32*)b;}while(n--)*a++=*b++;return d;}
void*memset(void*d,int c,u32 n){u8*a=d;while(n&&((u32)a&3)){*a++=c;n--;}u32 w=(c&255)*0x01010101u;for(;n>=4;n-=4,a+=4)*(u32*)a=w;while(n--)*a++=c;return d;}
void __aeabi_memcpy(void*d,const void*s,u32 n){memcpy(d,s,n);}
void __aeabi_memcpy4(void*d,const void*s,u32 n){memcpy(d,s,n);}
void __aeabi_memcpy8(void*d,const void*s,u32 n){memcpy(d,s,n);}
void __aeabi_memset(void*d,u32 n,int c){memset(d,c,n);}
void __aeabi_memclr(void*d,u32 n){memset(d,0,n);}
void __aeabi_memclr4(void*d,u32 n){memset(d,0,n);}
void __aeabi_memclr8(void*d,u32 n){memset(d,0,n);}
