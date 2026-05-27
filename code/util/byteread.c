#include <arpa/inet.h>
#include <string.h>

#include "byteread.h"

void byteread(int type, char* buf, void* out)
{
	switch (type)
	{
	case BR_STR4:
	{
		memcpy(out, buf, 4);
	} break;
	case BR_STR8:
	{
		memcpy(out, buf, 8);
	} break;
	case BR_U8:
	{
		memcpy(out, buf, 1);
	} break;
	case BR_U16:
	{
		uint16_t val = *((uint16_t*)buf);
		val = ntohs(val);
		memcpy(out, &val, 2);
	} break;
	case BR_U32:
	{
		uint32_t val = *((uint32_t*)buf);
		val = ntohl(val);
		memcpy(out, &val, 4);
	} break;
	} // end of switch statement
}
