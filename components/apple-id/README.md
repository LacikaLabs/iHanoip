# Apple account and App Store compatibility boundary

This component is an early compatibility layer. It does not claim full App Store support.

## Public catalog request support

- Builds correctly percent-encoded software-search URLs for Apple's public iTunes Search API at itunes.apple.com.
- Uses the selected two-letter storefront country code.
- Requests software results with a maximum of 50 catalog entries.
- Provides a Darwin Foundation HTTP client using NSURLSession and HTTPS to the public catalog host.
- Parses the JSON response with NSJSONSerialization and returns normalized app metadata: track ID, name, bundle ID, seller, version, artwork URL, product page URL, and price when supplied.
- Rejects malformed responses, non-HTTPS artwork/product URLs, empty required fields, and response bodies larger than 4 MiB at the parser boundary.
- The HTTP completion callback runs on NSURLSession's callback queue; callers that update UI must dispatch UI work to the main queue.

The public Search API provides app metadata. It is not Apple's private App Store client protocol and does not provide Apple ID sign-in, purchase authorization, app downloads, installation, receipts, or code-signing authorization. The current client is a catalog metadata client only; it has not yet been validated against a live Apple endpoint or integrated into a device UI.

## Account and security boundaries

- Account state is accepted only from an explicitly authorized provider.
- No Apple ID passwords, session cookies, or private tokens are collected or stored by this component.
- No private API hooking, fake media tokens, SAP/Mescal emulation, signature generation, or signing bypasses are implemented.
- Authentication, purchasing, downloads, installation, and signing remain unavailable until legitimate platform providers and authorization exist.

## Tests

From the repository root, run `make app-store-test` for portable host tests. On macOS, run `make -C components/apple-id darwin-test darwin-check` to compile the Foundation parser/client and run parser fixtures. These tests do not demonstrate live Apple service connectivity, code signing, installation, or Moto G60 compatibility.
