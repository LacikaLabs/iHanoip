#import <Foundation/Foundation.h>
#import "../include/ih_app_store_parser.h"

static int fail(NSString *message)
{
    NSLog(@"FAIL: %@", message);
    return 1;
}

int main(void)
{
    @autoreleasepool {
        NSString *json = @"{\"resultCount\":1,\"results\":[{"
            "\"trackId\":12345,\"trackName\":\"Example App\","
            "\"bundleId\":\"com.example.app\",\"sellerName\":\"Example Ltd\","
            "\"version\":\"2.4\","
            "\"artworkUrl100\":\"https://is1-ssl.mzstatic.com/image.png\","
            "\"trackViewUrl\":\"https://apps.apple.com/app/id12345\","
            "\"price\":0.0}]}";
        NSError *error = nil;
        NSArray *apps = IHAppStoreParseSearchResponse(
            [json dataUsingEncoding:NSUTF8StringEncoding], &error);
        if (apps == nil || apps.count != 1U) return fail(@"valid catalog JSON was rejected");
        NSDictionary *app = apps.firstObject;
        if (![app[@"trackName"] isEqual:@"Example App"] ||
            ![app[@"bundleId"] isEqual:@"com.example.app"] ||
            [app[@"trackId"] longLongValue] != 12345) {
            return fail(@"normalized metadata does not match the fixture");
        }
        if (IHAppStoreParseSearchResponse([@"[]" dataUsingEncoding:NSUTF8StringEncoding],
                                          &error) != nil || error == nil) {
            return fail(@"non-object JSON was not rejected");
        }
        if (IHAppStoreParseSearchResponse([NSData data], &error) != nil || error == nil) {
            return fail(@"empty response was not rejected");
        }
        NSLog(@"PASS: App Store catalog JSON parser");
    }
    return 0;
}
