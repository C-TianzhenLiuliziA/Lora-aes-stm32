#include "lora_aes_demo.h"
#include <string.h>
#include <stdio.h>

/* Demo fixed IV only; production should use dynamic IV/key management */
static const uint8_t DEMO_IV[16] = {
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F
};

static void UART_SendBytes(const uint8_t *data, uint16_t len)
{
    /* Replace with actual STM32 HAL_UART_Transmit call */
    (void)data;
    (void)len;
}

void Lora_Encrypt_Send(const char *plaintext)
{
    uint8_t plain_buf[LORA_AES_BLOCK_SIZE] = {0};
    uint8_t cipher_buf[LORA_AES_BLOCK_SIZE] = {0};

    if (plaintext == NULL)
    {
        return;
    }

    uint16_t len = (uint16_t)strlen(plaintext);
    if (len > LORA_AES_BLOCK_SIZE)
    {
        len = LORA_AES_BLOCK_SIZE;
    }

    memcpy(plain_buf, plaintext, len);
    /* Zero padding to 16 bytes */
    aes_encrypt(plain_buf, cipher_buf, LORA_AES_BLOCK_SIZE, DEMO_IV);
    UART_SendBytes(cipher_buf, LORA_AES_BLOCK_SIZE);
}

void Lora_Decrypt_Process(uint8_t *cipher_buf)
{
    uint8_t plain_buf[LORA_AES_BLOCK_SIZE] = {0};

    if (cipher_buf == NULL)
    {
        return;
    }

    aes_decrypt(cipher_buf, plain_buf, LORA_AES_BLOCK_SIZE, DEMO_IV);

    /* Trim trailing zeros after decryption */
    for (int i = (int)LORA_AES_BLOCK_SIZE - 1; i >= 0; i--)
    {
        if (plain_buf[i] == 0x00)
        {
            plain_buf[i] = '\0';
        }
        else
        {
            break;
        }
    }

    Lora_Command_Process((const char *)plain_buf);
}

void Lora_Command_Process(const char *cmd)
{
    if (cmd == NULL)
    {
        return;
    }

    if (strncmp(cmd, "GET_VOL", 7) == 0)
    {
        Lora_Encrypt_Send("VOL:220,221,219");
    }
    else if (strncmp(cmd, "GET_CUR", 7) == 0)
    {
        Lora_Encrypt_Send("CUR:15");
    }
    else if (strncmp(cmd, "SWITCH_A", 8) == 0)
    {
        /* Call real switch function here */
        Lora_Encrypt_Send("SWITCH_A:OK");
    }
    else if (strncmp(cmd, "GET_STATE", 9) == 0)
    {
        Lora_Encrypt_Send("STATE:A");
    }
    else
    {
        /* Unknown command ignored in demo */
    }
}