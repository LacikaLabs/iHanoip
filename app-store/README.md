# App Store compatibility

The active implementation foundation lives in
[`components/apple-id/`](../components/apple-id/).

It currently provides portable Apple-account state validation, trusted
storefront metadata validation, service capability boundaries, and host tests.
It does **not** connect to Apple's catalog, authentication, purchase, download,
or installation services. No App Store compatibility is claimed.

Apple account state must come from an authorized provider. Store and signing
operations fail closed when the required provider is unavailable. The project
does not implement private-API response replacement, fake media tokens,
signature fabrication, or signing/authentication bypasses.

Run `make app-store-test` from the repository root to test the local
compatibility logic. Passing those tests is not evidence of Apple service
connectivity or on-device App Store operation.
