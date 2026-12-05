#pragma once
#include <vitasdk.h>   // (host shim: everything lives in vitasdk.h)
int sceDmacMemcpy(void *dst, const void *src, SceSize size);
