# Apple account and Store compatibility boundary

This is a host-testable compatibility foundation, not an App Store client.

## Included

- Apple account state model that accepts state only from an explicitly
  authorized provider adapter.
- Storefront country-code validation for metadata received from a trusted
  source; it does not invent or inject a storefront.
- Store access checks that distinguish missing authorization from an
  unavailable Apple service.
- An Objective-C Mescal capability boundary that reports unavailable until a
  legitimate, authorized signing provider exists.
- An observation-only store integration file and portable host tests.

## Deliberately not implemented

- Apple ID credential collection or storage.
- Private Apple API hooking or response replacement.
- Fake media tokens, SAP/Mescal emulation, signature generation, or signing
  bypasses.
- App Store catalog browsing, purchase, download, or installation.

## Test

From the repository root:

    make app-store-test

The test validates local state and metadata logic only. A passing test does not
demonstrate Apple service connectivity, code-signing compatibility, app
installation, or operation on the Moto G60.
