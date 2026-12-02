/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/* Protocol: the class of the protocol objects (NeXTSTEP SDK). */
#ifndef _OBJC_PROTOCOL_H_
#define _OBJC_PROTOCOL_H_

#include <objc/Object.h>

/* The name and the types of one method of a protocol. */
struct objc_method_description {
    SEL name;
    char *types;
};
struct objc_method_description_list {
    int count;
    struct objc_method_description list[1];
};

@interface Protocol : Object
{
@private
    char *protocol_name;
    struct objc_protocol_list *protocol_list;
    struct objc_method_description_list *instance_methods, *class_methods;
}

- (const char *)name;
- (BOOL)conformsTo:(Protocol *)aProtocolObject;
- (struct objc_method_description *)descriptionForInstanceMethod:(SEL)aSel;
- (struct objc_method_description *)descriptionForClassMethod:(SEL)aSel;

@end

#endif /* _OBJC_PROTOCOL_H_ */
