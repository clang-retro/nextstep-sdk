/* SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
/* Copyright (c) 2026 clang-retro contributors */
/*
 * Notifications. An object posts a notification to a notification
 * center. The center sends a message to each observer that registered
 * for the name and the object of the notification.
 */
#ifndef _FOUNDATION_NSNOTIFICATION_H_
#define _FOUNDATION_NSNOTIFICATION_H_

#import <foundation/NSDictionary.h>

@interface NSNotification : NSObject <NSCopying>
- (NSString *)notificationName;
- notificationObject;
+ allocWithZone:(NSZone *)zone;
+ (NSNotification *)notificationWithName:(NSString *)name object:object;
@end

@interface NSNotificationCenter : NSObject {
    id _lock;
    NSMutableDictionary *_registry;
    id _noNotificationNameRegistry;
}
+ (NSNotificationCenter *)defaultCenter;
- (void)postNotification:(NSNotification *)notification;
- (void)addObserver:observer
            selector:(SEL)selector
    notificationName:(NSString *)notificationName
              object:object;
- (void)removeObserver:observer notificationName:(NSString *)notificationName object:object;
- (void)removeObserver:observer;
- (void)postNotificationName:(NSString *)notificationName object:object;
@end

#endif /* _FOUNDATION_NSNOTIFICATION_H_ */
