# Q21 – Flag Byte with Byte Stuffing

Uses `F` as the flag byte and `E` as the escape byte for a readable demonstration. Every payload occurrence of F or E is preceded by E. The receiver removes the escape byte and reconstructs the payload. These are symbolic characters for the lab; a real implementation uses agreed byte values.
