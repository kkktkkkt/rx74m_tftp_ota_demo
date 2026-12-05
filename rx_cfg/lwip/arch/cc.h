/* generated configuration header file - do not edit */
#ifndef CC_H_
#define CC_H_
#include "bsp_api.h"

#define LWIP_PLATFORM_ASSERT(x)    do {FSP_LOG_PRINT(x); BSP_CFG_HANDLE_UNRECOVERABLE_ERROR(0);} while (0)
#define LWIP_RAND()                ((u32_t) rand())

#define BYTE_ORDER              (LITTLE_ENDIAN)

#if defined(__ICCRX__)
 #define PACK_STRUCT_BEGIN       __packed
#endif

#if defined(__CCRX__)
 #define PACK_STRUCT_BEGIN       _Pragma("pack")
 #define PACK_STRUCT_END         _Pragma("unpack")
#endif

#if defined(__GNUC__)
 #define SSIZE_MAX               INT_MAX
 #define LWIP_NO_UNISTD_H        1
 #define LWIP_TIMEVAL_PRIVATE    0
 #include <sys/time.h>
#endif

#if (NO_SYS == 0)
 #if defined(__CCRX__)
  #define    EWOULDBLOCK  EAGAIN
  #define    ENOBUFS 105
  #define    EHOSTUNREACH 113
  #define    EADDRINUSE 98
  #define    EISCONN 106
  #define    EALREADY 114
  #define    ENOTCONN 107
  #define    ECONNABORTED 103
  #define    ECONNRESET 104
  #define    EOPNOTSUPP 95
  #define    ENOPROTOOPT 92
  #define    EADDRNOTAVAIL 99
  #define    EAFNOSUPPORT 97
  #define    LWIP_ERRNO_STDINCLUDE 1
 #endif
#endif
#endif /* CC_H_ */
