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
