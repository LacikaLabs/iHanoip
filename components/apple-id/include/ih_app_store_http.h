#ifndef IH_APP_STORE_HTTP_H
#define IH_APP_STORE_HTTP_H

#import <Foundation/Foundation.h>

/*
 * Completion runs on NSURLSession's callback queue, not necessarily the main
 * queue. Results contain normalized public catalog metadata only.
 */
typedef void (^IHAppStoreSearchCompletion)(
    NSArray<NSDictionary<NSString *, id> *> * _Nullable apps,
    NSError * _Nullable error);

FOUNDATION_EXPORT void IHAppStoreSearch(
    NSString * _Nullable term,
    NSString * _Nullable countryCode,
    IHAppStoreSearchCompletion _Nullable completion);

#endif
