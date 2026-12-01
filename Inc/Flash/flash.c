#include "flash.h"

void Flash_Unlock(void)
{
    if (FLASH->CR & FLASH_CR_LOCK)
    {
        FLASH->KEYR = FLASH_KEY1;
        FLASH->KEYR = FLASH_KEY2;
    }
}

void Flash_Lock(void)
{
    FLASH->CR |= FLASH_CR_LOCK;
}

Flash_Status_t Flash_ErasePage(uint32_t page_addr, uint32_t timeout)
{
    if (page_addr % 1024 != 0 || page_addr < FLASH_APP_START_ADDR || page_addr > 0x0800FFFFUL)
    {
        return FLASH_ERR_WRP;
    }

    Flash_Status_t status = Flash_WaitReady(timeout);
    if (status != FLASH_OK)
    {
        return status;
    }

    FLASH->CR |= FLASH_CR_PER;
    FLASH->AR = page_addr;
    FLASH->CR |= FLASH_CR_STRT;

    status = Flash_WaitReady(timeout);
    FLASH->CR &= ~FLASH_CR_PER;

    return FLASH_OK;
}
Flash_Status_t Flash_EraseRange(uint32_t start_addr, uint32_t length, uint32_t timeout)
{
    if (length == 0U)
    {
        return FLASH_ERR_PARAM;
    }
    uint32_t page     = start_addr & ~(1024U - 1U);
    uint32_t end_addr = start_addr + length;
    Flash_Unlock();
    while (page < end_addr)
    {
        Flash_Status_t status = Flash_ErasePage(page, timeout);
        if (status != FLASH_OK)
        {
            Flash_Lock();
            return status;
        }
        page += 1024U;
    }
    Flash_Lock();
    return FLASH_OK;
}
Flash_Status_t Flash_WriteHalfWord(uint32_t addr, uint16_t data, uint32_t timeout)
{
    if ((addr & 1U) != 0U || addr < FLASH_APP_START_ADDR || addr > 0x0800FFFEUL)
    {
        return FLASH_ERR_WRP;
    }
    Flash_Status_t status = Flash_WaitReady(timeout);
    if (status != FLASH_OK)
    {
        return status;
    }
    FLASH->CR |= FLASH_CR_PG;
    *(volatile uint16_t *)addr = data;
    status                     = Flash_WaitReady(timeout);
    FLASH->CR &= ~FLASH_CR_PG;
    if (status != FLASH_OK)
    {
        return status;
    }

    if (*(volatile uint16_t *)addr != data)
    {
        return FLASH_ERR_VERIFY;
    }
    return FLASH_OK;
}
Flash_Status_t Flash_WriteBuffer(uint32_t start_addr, const uint8_t *pData, uint32_t length, uint32_t timeout)
{
    if (pData == NULL)
    {
        return FLASH_ERR_NULL_PTR;
    }
    if (length == 0U)
    {
        return FLASH_ERR_PARAM;
    }
    if ((start_addr & 1U) != 0U || start_addr < FLASH_APP_START_ADDR || (start_addr + length - 1U) > 0x0800FFFFUL)
    {
        return FLASH_ERR_WRP;
    }

    Flash_Unlock();
    uint32_t i = 0U;
    while (i < length)
    {
        uint16_t half_word = (uint16_t)pData[i];
        if ((i + 1U) < length)
        {
            half_word |= ((uint16_t)pData[i + 1U] << 8);
        }
        else
        {
            half_word |= 0xFF00U;
        }
        Flash_Status_t status = Flash_WriteHalfWord(start_addr + i, half_word, timeout);
        if (status != FLASH_OK)
        {
            Flash_Lock();
            return status;
        }

        i += 2U;
    }
    Flash_Lock();
    return FLASH_OK;
}