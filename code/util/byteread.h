#ifndef BYTEREAD_H_INCLUDED
#define BYTEREAD_H_INCLUDED

#define BR_STR4 0
#define BR_STR8 1
#define BR_U8 2
#define BR_U16 3
#define BR_U32 4

void byteread(int read, char* buf, void* out);

#endif
