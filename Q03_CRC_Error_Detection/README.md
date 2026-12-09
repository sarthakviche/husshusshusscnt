# Q3 – CRC for 16-bit data

Enter exactly 16 binary data bits (representing two 8-bit ASCII characters) and a binary generator polynomial such as `10011`. The program appends generator-degree zeros, performs modulo-2 division, prints the CRC codeword, and checks a received codeword.

CRC detects errors; it does not correct them. The received frame is assumed to have the same length as the generated codeword.
