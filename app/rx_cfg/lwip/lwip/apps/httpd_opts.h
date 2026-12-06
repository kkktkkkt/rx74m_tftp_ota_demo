/* generated configuration header file - do not edit */
#ifndef HTTPD_OPTS_H_
#define HTTPD_OPTS_H_
#ifdef __cplusplus
extern "C" {
#endif

#define LWIP_HTTPD_CGI                                  (0)

#define LWIP_HTTPD_CGI_SSI                              (0)

#define LWIP_HTTPD_SSI                                  (0)

#define LWIP_HTTPD_SSI_RAW                              (0)

#define LWIP_HTTPD_SSI_BY_FILE_EXTENSION                (1)

#define LWIP_HTTPD_SSI_EXTENSIONS                       ".shtml", ".shtm", ".ssi", ".xml", ".json"

#define LWIP_HTTPD_SUPPORT_POST                         (1)

#define LWIP_HTTPD_MAX_CGI_PARAMETERS                   (16)

#define LWIP_HTTPD_SSI_MULTIPART                        (0)

#define LWIP_HTTPD_MAX_TAG_NAME_LEN                     (8)

#define LWIP_HTTPD_MAX_TAG_INSERT_LEN                   (192)

#define LWIP_HTTPD_POST_MANUAL_WND                      (0)

#define HTTPD_SERVER_AGENT                              "lwIP/" LWIP_VERSION_STRING " (http://savannah.nongnu.org/projects/lwip)"

#define LWIP_HTTPD_DYNAMIC_HEADERS                      (1)

#define HTTPD_DEBUG                                     (LWIP_DBG_OFF)

#define HTTPD_USE_MEM_POOL                              (0)

#define HTTPD_SERVER_PORT                               (80)

#define HTTPD_SERVER_PORT_HTTPS                         (443)

#define HTTPD_ENABLE_HTTPS                              (0)

#define HTTPD_MAX_RETRIES                               (4)

#define HTTPD_POLL_INTERVAL                             (4)

#define HTTPD_TCP_PRIO                                  (1)

#define LWIP_HTTPD_TIMING                               (0)

#define HTTPD_DEBUG_TIMING                              (LWIP_DBG_OFF)

#define LWIP_HTTPD_SUPPORT_EXTSTATUS                    (0)

#define LWIP_HTTPD_SUPPORT_V09                          (1)

#define LWIP_HTTPD_SUPPORT_11_KEEPALIVE                 (0)

#define LWIP_HTTPD_SUPPORT_REQUESTLIST                  (1)

#if LWIP_HTTPD_SUPPORT_REQUESTLIST
 #define LWIP_HTTPD_REQ_QUEUELEN                         (5)

 #define LWIP_HTTPD_REQ_BUFSIZE                          (LWIP_HTTPD_MAX_REQ_LENGTH)

 #define LWIP_HTTPD_MAX_REQ_LENGTH                       (LWIP_MIN(1023, (LWIP_HTTPD_REQ_QUEUELEN * PBUF_POOL_BUFSIZE)))
#endif

#define LWIP_HTTPD_MAX_REQUEST_URI_LEN                  (63)

#define LWIP_HTTPD_POST_MAX_RESPONSE_URI_LEN            (63)

#define LWIP_HTTPD_SSI_INCLUDE_TAG                      (1)

#define LWIP_HTTPD_ABORT_ON_CLOSE_MEM_ERROR             (0)

#define LWIP_HTTPD_KILL_OLD_ON_CONNECTIONS_EXCEEDED     (0)

#define LWIP_HTTPD_OMIT_HEADER_FOR_EXTENSIONLESS_URI    (0)

#define HTTP_IS_TAG_VOLATILE(ptr)                       (TCP_WRITE_FLAG_COPY)

#define HTTPD_LIMIT_SENDING_TO_2MSS                     (1)

#if HTTPD_LIMIT_SENDING_TO_2MSS
#define HTTPD_MAX_WRITE_LEN(pcb)                        ((u16_t)(2 * altcp_mss(pcb)))
#endif

#define LWIP_HTTPD_CUSTOM_FILES                         (1)

#define LWIP_HTTPD_DYNAMIC_FILE_READ                    (0)

#define LWIP_HTTPD_FILE_STATE                           (0)

#define LWIP_HTTPD_FILE_EXTENSION                       (0)

#define HTTPD_PRECALCULATED_CHECKSUM                    (0)

#define LWIP_HTTPD_FS_ASYNC_READ                        (0)

#if ((1))
#define HTTPD_FSDATA_FILE                               "fsdata_sample.c"
#else
#define HTTPD_FSDATA_FILE                               "fsdata_sample.c"
#endif

#define HTTP_IS_DATA_VOLATILE(hs)                        (TCP_WRITE_FLAG_COPY)

#ifdef __cplusplus
}
#endif
#endif /* HTTPD_OPTS_H_ */
