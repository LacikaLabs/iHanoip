# Apple account and App Store compatibility boundary

This component is an early compatibility layer. It does not claim full App Store support.

## Public catalog request support

- Builds correctly percent-encoded software-search URLs for Apple's public iTunes Search API at itunes.apple.com.
- Uses the selected two-letter storefront country code.
- Limits requests to software results and a maximum of 50 results.
- Keeps HTTP transport and response parsing separate from URL construction.

The public Search API provides app metadata. It is not Apple's private App Store client protocol and does not provide Apple ID sign-in, purchase authorization, app downloads, installation, receipts, or code-signing authorization. A Darwin-native HTTP transport and response parser remain separate integration work.

## Account and security boundaries

- Account state is accepted only from an explicitly authorized provider.
- No Apple ID passwords, session cookies, or private tokens are collected or stored by this component.
- No private API hooking, fake media tokens, SAP/Mescal emulation, signature generation, or signing bypasses are implemented.
- Authentication, purchasing, downloads, installation, and signing remain unavailable until legitimate platform providers and authorization exist.

## Tests

From the repository root, run make app-store-test. Host tests validate local state and request construction only. They do not perform a network request or demonstrate Apple service connectivity, code signing, installation, or Moto G60 compatibility.
