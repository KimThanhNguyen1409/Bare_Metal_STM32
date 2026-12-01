#ifndef FLASH_H
#define FLASH_H
#include "stm32f103.h"

#define FLASH_BASE_ADDR       0x08000000UL
#define FLASH_END_ADDR        0x0800FFFFUL
#define FLASH_PAGE_SIZE       0x00000400UL

#define FLASH_BOOT_START_ADDR 0x08000000UL // 12 KB Bootloader (0x08000000 - 0x08002FFF)
#define FLASH_APP_START_ADDR  0x08003000UL // 48 KB App        (0x08003000 - 0x0800EFFF)
#define FLASH_META_START_ADDR 0x0800F000UL //  4 KB Metadata   (0x0800F000 - 0x0800FFFF)

#define FLASH_KEY1            0x45670123UL
#define FLASH_KEY2            0xCDEF89ABUL

#define FLASH_SR_BSY          (1U << 0)
#define FLASH_SR_PGERR        (1U << 2)
#define FLASH_SR_WRPRTERR     (1U << 4)
#define FLASH_SR_EOP          (1U << 5)
#define FLASH_CR_PG           (1U << 0)
#define FLASH_CR_PER          (1U << 1)
#define FLASH_CR_STRT         (1U << 6)
#define FLASH_CR_LOCK         (1U << 7)

typedef enum
{
    FLASH_OK = 0,
    FLASH_ERR_NULL_PTR,
    FLASH_ERR_PARAM,
    FLASH_ERR_PROTECTED,
    FLASH_ERR_ALIGNMENT,
    FLASH_ERR_TIMEOUT,
    FLASH_ERR_PROG,
    FLASH_ERR_WRP,
    FLASH_ERR_VERIFY
} Flash_Status_t;

void           Flash_Unlock(void);
void           Flash_Lock(void);
Flash_Status_t Flash_ErasePage(uint32_t page_addr, uint32_t timeout);
Flash_Status_t Flash_EraseRange(uint32_t start_addr, uint32_t length, uint32_t timeout);
Flash_Status_t Flash_WriteHalfWord(uint32_t addr, uint16_t data, uint32_t timeout);
Flash_Status_t Flash_WriteBuffer(uint32_t start_addr, const uint8_t *pData, uint32_t length, uint32_t timeout);

#endif /*FLASH_H*/