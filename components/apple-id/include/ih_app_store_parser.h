#ifndef IH_APP_STORE_PARSER_H
#define IH_APP_STORE_PARSER_H

#import <Foundation/Foundation.h>

/*
 * Parses the public iTunes Search API response.
 * Returns normalized app dictionaries; returns nil and sets error on invalid
 * input or malformed response. The input is capped at 4 MiB and output at
 * 50 entries.
 *
 * Dictionary keys: trackId, trackName, bundleId, sellerName, version,
 * artworkUrl100, trackViewUrl, and price (optional fields are omitted).
 */
FOUNDATION_EXPORT NSArray<NSDictionary<NSString *, id> *> * _Nullable
IHAppStoreParseSearchResponse(NSData * _Nullable data,
                              NSError * _Nullable * _Nullable error);

#endif
