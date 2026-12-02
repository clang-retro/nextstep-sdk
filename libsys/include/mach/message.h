/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Mach messages: the header, the type descriptors and the options (NeXTSTEP SDK). */
#ifndef _MACH_MESSAGE_H_
#define _MACH_MESSAGE_H_

#include <mach/boolean.h>
#include <mach/msg_type.h>
#include <mach/port.h>

/* The header of every message. */
typedef struct {
    unsigned int msg_unused : 24, msg_simple : 8;
    int msg_size;
    int msg_type;
    port_t msg_local_port;
    port_t msg_remote_port;
    int msg_id;
} msg_header_t;

/* The descriptor before each data item of a message. */
typedef struct {
    unsigned int msg_type_name : 8, msg_type_size : 8, msg_type_number : 12,
        msg_type_inline : 1, msg_type_longform : 1, msg_type_deallocate : 1,
        msg_type_unused : 1;
} msg_type_t;

/* The descriptor for a type name, size or number that is too large for
 * msg_type_t. msg_type_header.msg_type_longform is 1. */
typedef struct {
    msg_type_t msg_type_header;
    unsigned short msg_type_long_name;
    unsigned short msg_type_long_size;
    unsigned int msg_type_long_number;
} msg_type_long_t;

#define MSG_SIZE_MAX 8192

#define MSG_TYPE_NORMAL    0
#define MSG_TYPE_EMERGENCY 1
#define MSG_TYPE_CAMELOT   (1 << 6)
#define MSG_TYPE_ENCRYPTED (1 << 7)
#define MSG_TYPE_RPC       (1 << 8)

typedef int msg_option_t;
typedef int msg_size_t;
typedef int msg_timeout_t;
typedef int msg_return_t;

#define MSG_OPTION_NONE 0x0000
#define SEND_TIMEOUT    0x0001
#define SEND_NOTIFY     0x0002
#define SEND_INTERRUPT  0x0004
#define SEND_ALWAYS     0x0008
#define SEND_SWITCH     0x0020
#define SEND_USER       (SEND_TIMEOUT | SEND_NOTIFY | SEND_SWITCH)
#define RCV_TIMEOUT     0x0100
#define RCV_NO_SENDERS  0x0200
#define RCV_INTERRUPT   0x0400
#define RCV_LARGE       0x1000
#define RCV_USER        (RCV_TIMEOUT | RCV_NO_SENDERS | RCV_INTERRUPT | RCV_LARGE)

#define SEND_SUCCESS            0
#define SEND_ERRORS_START       (-100)
#define SEND_IN_PROGRESS        (-100)
#define SEND_INVALID_MEMORY     (-101)
#define SEND_INVALID_PORT       (-102)
#define SEND_TIMED_OUT          (-103)
#define SEND_WILL_NOTIFY        (-105)
#define SEND_NOTIFY_IN_PROGRESS (-106)
#define SEND_KERNEL_REFUSED     (-107)
#define SEND_INTERRUPTED        (-108)
#define SEND_MSG_TOO_LARGE      (-109)
#define SEND_MSG_TOO_SMALL      (-110)
#define SEND_ERRORS_END         (-111)

#define RCV_SUCCESS           0
#define RCV_ERRORS_START      (-200)
#define RCV_IN_PROGRESS       (-200)
#define RCV_INVALID_MEMORY    (-201)
#define RCV_INVALID_PORT      (-202)
#define RCV_TIMED_OUT         (-203)
#define RCV_TOO_LARGE         (-204)
#define RCV_NOT_ENOUGH_MEMORY (-205)
#define RCV_ONLY_SENDER       (-206)
#define RCV_INTERRUPTED       (-207)
#define RCV_PORT_CHANGE       (-208)
#define RCV_ERRORS_END        (-209)

#ifdef __cplusplus
extern "C" {
#endif
msg_return_t msg_send(msg_header_t *header, msg_option_t option, msg_timeout_t timeout);
msg_return_t msg_receive(msg_header_t *header, msg_option_t option, msg_timeout_t timeout);
msg_return_t msg_rpc(msg_header_t *header, msg_option_t option, msg_size_t rcv_size,
                     msg_timeout_t send_timeout, msg_timeout_t rcv_timeout);
#ifdef __cplusplus
}
#endif

#endif /* _MACH_MESSAGE_H_ */
