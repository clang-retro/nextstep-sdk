/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* msg_send, msg_receive and msg_rpc: the message traps, repeated when a
 * signal interrupts them. */
#include <mach/mach.h>

/* Send the message header. Repeat if a signal interrupts the send,
 * unless option has SEND_INTERRUPT. */
msg_return_t
msg_send(msg_header_t *header, msg_option_t option, msg_timeout_t timeout)
{
    msg_return_t r;

    do
        r = msg_send_trap(header, option, header->msg_size, timeout);
    while (r == SEND_INTERRUPTED && !(option & SEND_INTERRUPT));
    return r;
}

/* Receive a message into header, from header->msg_local_port. Repeat if
 * a signal interrupts the receive, unless option has RCV_INTERRUPT. */
msg_return_t
msg_receive(msg_header_t *header, msg_option_t option, msg_timeout_t timeout)
{
    msg_return_t r;

    do
        r = msg_receive_trap(header, option, header->msg_size, header->msg_local_port, timeout);
    while (r == RCV_INTERRUPTED && !(option & RCV_INTERRUPT));
    return r;
}

/* Send the message header and receive the reply into the same buffer, from
 * header->msg_local_port. If a signal interrupts the send, send again.
 * If a signal interrupts the receive, receive again. */
msg_return_t
msg_rpc(msg_header_t *header, msg_option_t option, msg_size_t rcv_size, msg_timeout_t send_timeout,
        msg_timeout_t rcv_timeout)
{
    port_t reply = header->msg_local_port;
    msg_return_t r;

    do
        r = msg_rpc_trap(header, option, header->msg_size, rcv_size, send_timeout, rcv_timeout);
    while (r == SEND_INTERRUPTED && !(option & SEND_INTERRUPT));
    while (r == RCV_INTERRUPTED && !(option & RCV_INTERRUPT))
        r = msg_receive_trap(header, option, rcv_size, reply, rcv_timeout);
    return r;
}

#define MACH_SEND_MSG         0x00000001
#define MACH_RCV_MSG          0x00000002
#define MACH_SEND_INTERRUPT   0x00000040
#define MACH_RCV_INTERRUPT    0x00000400
#define MACH_SEND_INTERRUPTED 0x10000007
#define MACH_RCV_INTERRUPTED  0x10004005

/* Send and/or receive a message in the Mach 3.0 format with
 * mach_msg_trap. Repeat the send or the receive if a signal interrupts
 * it, unless option has MACH_SEND_INTERRUPT or MACH_RCV_INTERRUPT. */
int
mach_msg(void *msg, int option, unsigned int send_size, unsigned int rcv_size, port_t rcv_name,
         unsigned int timeout, port_t notify)
{
    int r = mach_msg_trap(msg, option, send_size, rcv_size, rcv_name, timeout, notify);

    if ((option & MACH_SEND_MSG) && !(option & MACH_SEND_INTERRUPT))
        while (r == MACH_SEND_INTERRUPTED)
            r = mach_msg_trap(msg, option, send_size, rcv_size, rcv_name, timeout, notify);
    if ((option & MACH_RCV_MSG) && !(option & MACH_RCV_INTERRUPT))
        while (r == MACH_RCV_INTERRUPTED)
            r = mach_msg_trap(msg, option & ~MACH_SEND_MSG, 0, rcv_size, rcv_name, timeout,
                              notify);
    return r;
}
