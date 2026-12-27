# Protocol Summary

Sanitized summary only.

## Frame
- Type: command / status / alarm
- Payload: fixed or variable length
- AES-128: payload padded to 16-byte boundary before encryption
- Receiver: decrypt -> trim trailing 0x00 -> parse

## Note
Company-specific thresholds, real device parameters and production code are not included.