#ifndef LORA_AES_DEMO_H
#define LORA_AES_DEMO_H

#include <stdint.h>

#define LORA_AES_BLOCK_SIZE 16U

/* External AES-128 implementation (demo wrapper) */
void aes_encrypt(const unsigned char *pPlainText,
                 unsigned char *pCipherText,
                 unsigned int nDataLen,
                 const unsigned char *pIV);

void aes_decrypt(const unsigned char *pCipherText,
                 unsigned char *pPlainText,
                 unsigned int nDataLen,
                 const unsigned char *pIV);

/* LORA encrypted communication wrapper */
void Lora_Encrypt_Send(const char *plaintext);
void Lora_Decrypt_Process(uint8_t *cipher_buf);

/* Sanitized protocol command parser */
void Lora_Command_Process(const char *cmd);

#endif /* LORA_AES_DEMO_H */