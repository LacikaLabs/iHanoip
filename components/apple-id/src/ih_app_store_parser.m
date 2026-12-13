#import "../include/ih_app_store_parser.h"

static NSString * const IHAppStoreParserErrorDomain = @"org.ihanoip.app-store-parser";
static const NSUInteger IHAppStoreMaximumResponseBytes = 4U * 1024U * 1024U;
static const NSUInteger IHAppStoreMaximumResults = 50U;

typedef NS_ENUM(NSInteger, IHAppStoreParserErrorCode) {
    IHAppStoreParserErrorInvalidInput = 1,
    IHAppStoreParserErrorTooLarge,
    IHAppStoreParserErrorInvalidJSON,
    IHAppStoreParserErrorInvalidResults
};

static NSError *IHParserError(IHAppStoreParserErrorCode code, NSString *message)
{
    return [NSError errorWithDomain:IHAppStoreParserErrorDomain
                               code:code
                           userInfo:@{NSLocalizedDescriptionKey: message}];
}

static NSString *IHNonEmptyString(id value)
{
    if (![value isKindOfClass:[NSString class]]) return nil;
    NSString *string = [(NSString *)value stringByTrimmingCharactersInSet:
                        [NSCharacterSet whitespaceAndNewlineCharacterSet]];
    return string.length > 0U ? string : nil;
}

static NSString *IHHTTPSURLString(id value)
{
    NSString *string = IHNonEmptyString(value);
    if (string == nil) return nil;
    NSURLComponents *parts = [NSURLComponents componentsWithString:string];
    if (![parts.scheme.lowercaseString isEqualToString:@"https"] ||
        parts.host.length == 0U) return nil;
    return string;
}

NSArray<NSDictionary<NSString *, id> *> *
IHAppStoreParseSearchResponse(NSData *data, NSError **error)
{
    if (error != NULL) *error = nil;
    if (data == nil || data.length == 0U) {
        if (error != NULL) *error = IHParserError(IHAppStoreParserErrorInvalidInput,
                                                  @"Response data is empty.");
        return nil;
    }
    if (data.length > IHAppStoreMaximumResponseBytes) {
        if (error != NULL) *error = IHParserError(IHAppStoreParserErrorTooLarge,
                                                  @"Response exceeds the 4 MiB limit.");
        return nil;
    }

    NSError *jsonError = nil;
    id root = [NSJSONSerialization JSONObjectWithData:data
                                               options:0
                                                 error:&jsonError];
    if (![root isKindOfClass:[NSDictionary class]]) {
        if (error != NULL) *error = jsonError ?: IHParserError(
            IHAppStoreParserErrorInvalidJSON, @"Expected a JSON object.");
        return nil;
    }

    id rawResults = ((NSDictionary *)root)[@"results"];
    if (![rawResults isKindOfClass:[NSArray class]]) {
        if (error != NULL) *error = IHParserError(
            IHAppStoreParserErrorInvalidResults, @"The response has no results array.");
        return nil;
    }

    NSMutableArray<NSDictionary<NSString *, id> *> *apps =
        [NSMutableArray arrayWithCapacity:MIN([(NSArray *)rawResults count],
                                               IHAppStoreMaximumResults)];
    for (id item in (NSArray *)rawResults) {
        if (apps.count >= IHAppStoreMaximumResults) break;
        if (![item isKindOfClass:[NSDictionary class]]) continue;
        NSDictionary *record = (NSDictionary *)item;
        id rawTrackId = record[@"trackId"];
        if (![rawTrackId isKindOfClass:[NSNumber class]] ||
            [rawTrackId longLongValue] <= 0) continue;
        NSString *trackName = IHNonEmptyString(record[@"trackName"]);
        if (trackName == nil) continue;

        NSMutableDictionary<NSString *, id> *app = [@{
            @"trackId": rawTrackId,
            @"trackName": trackName
        } mutableCopy];

        NSString *bundleId = IHNonEmptyString(record[@"bundleId"]);
        NSString *sellerName = IHNonEmptyString(record[@"sellerName"]);
        NSString *version = IHNonEmptyString(record[@"version"]);
        NSString *artwork = IHHTTPSURLString(record[@"artworkUrl100"]);
        NSString *trackURL = IHHTTPSURLString(record[@"trackViewUrl"]);
        id price = record[@"price"];

        if (bundleId != nil) app[@"bundleId"] = bundleId;
        if (sellerName != nil) app[@"sellerName"] = sellerName;
        if (version != nil) app[@"version"] = version;
        if (artwork != nil) app[@"artworkUrl100"] = artwork;
        if (trackURL != nil) app[@"trackViewUrl"] = trackURL;
        if ([price isKindOfClass:[NSNumber class]]) app[@"price"] = price;
        [apps addObject:[app copy]];
    }
    return [apps copy];
}
