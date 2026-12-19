#pragma once
#include "plat.h"
typedef struct{ volatile u32 vbl; volatile u32 xkeys; volatile int tx,ty; volatile u32 pad[4]; volatile u32 sfxSeq,sfxId,music,ready; } Ipc;
#define IPC ((Ipc*)0x023FE000)
#define R16(a) (*(volatile u16*)(a))
#define R32(a) (*(volatile u32*)(a))
#define R8(a) (*(volatile u8*)(a))
