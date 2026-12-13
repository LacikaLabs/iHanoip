#import "../include/ih_app_store_http.h"
#import "../include/ih_app_store_catalog.h"
#import "../include/ih_storefront.h"
#import "../include/ih_app_store_parser.h"

static NSString * const IHAppStoreHTTPErrorDomain = @"org.ihanoip.app-store-http";

typedef NS_ENUM(NSInteger, IHAppStoreHTTPErrorCode) {
    IHAppStoreHTTPErrorInvalidRequest = 1,
    IHAppStoreHTTPErrorBadStatus,
    IHAppStoreHTTPErrorResponseTooLarge
};

static NSError *IHHTTPError(IHAppStoreHTTPErrorCode code, NSString *message)
{
    return [NSError errorWithDomain:IHAppStoreHTTPErrorDomain
                               code:code
                           userInfo:@{NSLocalizedDescriptionKey: message}];
}

void IHAppStoreSearch(NSString *term,
                      NSString *countryCode,
                      IHAppStoreSearchCompletion completion)
{
    if (completion == nil) return;
    if (![term isKindOfClass:[NSString class]] || term.length == 0U ||
        ![countryCode isKindOfClass:[NSString class]] ||
        countryCode.length != 2U) {
        completion(nil, IHHTTPError(IHAppStoreHTTPErrorInvalidRequest,
                                    @"A search term and two-letter storefront are required."));
        return;
    }

    const char *countryUTF8 = countryCode.UTF8String;
    const char *termUTF8 = term.UTF8String;
    if (countryUTF8 == NULL || termUTF8 == NULL) {
        completion(nil, IHHTTPError(IHAppStoreHTTPErrorInvalidRequest,
                                    @"The request contains invalid text."));
        return;
    }

    ih_storefront_t storefront;
    ih_storefront_init(&storefront);
    if (!ih_storefront_set_country_code(&storefront, countryUTF8)) {
        completion(nil, IHHTTPError(IHAppStoreHTTPErrorInvalidRequest,
                                    @"The storefront country code is invalid."));
        return;
    }

    char urlBuffer[IH_APP_STORE_CATALOG_URL_CAPACITY];
    if (ih_app_store_catalog_build_search_url(termUTF8, &storefront,
                                               urlBuffer, sizeof(urlBuffer)) !=
        IH_CATALOG_RESULT_OK) {
        completion(nil, IHHTTPError(IHAppStoreHTTPErrorInvalidRequest,
                                    @"The search term cannot be encoded."));
        return;
    }

    NSURL *url = [NSURL URLWithString:[NSString stringWithUTF8String:urlBuffer]];
    if (url == nil || ![url.scheme.lowercaseString isEqualToString:@"https"] ||
        ![url.host.lowercaseString isEqualToString:@"itunes.apple.com"]) {
        completion(nil, IHHTTPError(IHAppStoreHTTPErrorInvalidRequest,
                                    @"The generated catalog URL is invalid."));
        return;
    }

    NSMutableURLRequest *request = [NSMutableURLRequest requestWithURL:url
                                                           cachePolicy:NSURLRequestReloadIgnoringLocalCacheData
                                                       timeoutInterval:20.0];
    request.HTTPMethod = @"GET";
    [request setValue:@"application/json" forHTTPHeaderField:@"Accept"];

    NSURLSessionDataTask *task =
        [[NSURLSession sharedSession] dataTaskWithRequest:request
                                        completionHandler:^(NSData *data,
                                                            NSURLResponse *response,
                                                            NSError *networkError) {
        if (networkError != nil) {
            completion(nil, networkError);
            return;
        }
        if (![response isKindOfClass:[NSHTTPURLResponse class]] ||
            ((NSHTTPURLResponse *)response).statusCode != 200) {
            completion(nil, IHHTTPError(IHAppStoreHTTPErrorBadStatus,
                                        @"Apple's catalog endpoint returned a non-200 response."));
            return;
        }
        if (data.length > 4U * 1024U * 1024U) {
            completion(nil, IHHTTPError(IHAppStoreHTTPErrorResponseTooLarge,
                                        @"The catalog response exceeds the 4 MiB limit."));
            return;
        }
        NSError *parseError = nil;
        NSArray *apps = IHAppStoreParseSearchResponse(data, &parseError);
        completion(apps, parseError);
    }];
    [task resume];
}
