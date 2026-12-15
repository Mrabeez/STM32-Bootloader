#ifndef FLASH_DRIVER_H_
#define FLASH_DRIVER_H_

#include "STM32F401CCUx.h"
#include <stddef.h>
//flash unlock keys
#define FLASH_KEY1    0x45670123U
#define FLASH_KEY2    0xCDEF89ABU

#define FLASH_APP_START_ADDR    0x0800C000U
#define FLASH_APP_END_ADDR      0x0803FFFFU

//FLASH_CR
#define F_LOCK      31
#define F_ERRIE     25
#define F_EOPIE     24
#define F_STRT      16
#define F_PSIZE     8
#define F_SNB       3
#define F_MER       2
#define F_SER       1
#define F_PG        0

//FLASH_SR
#define F_BSY       16
#define F_RDERR     8
#define F_PGSERR    7
#define F_PGPERR    6
#define F_PGAERR    5
#define F_WRPERR    4
#define F_OPERR     1
#define F_EOP       0

//Flash status
#define FLASH_OK             0U
#define FLASH_ERROR          1U
#define FLASH_BUSY           2U
#define FLASH_ALIGN_ERROR    3U
#define FLASH_RANGE_ERROR    4U
#define FLASH_VERIFY_ERROR   5U
#define FLASH_TIMEOUT		 6U

#define FLASH_SR_ERR_MASK  ((1U<<F_OPERR)|(1U<<F_WRPERR)|(1U<<F_PGAERR)|(1U<<F_PGPERR)|(1U<<F_PGSERR))

//P_SIZE
#define FLASH_PSIZE_X8     0U
#define FLASH_PSIZE_X16    1U
#define FLASH_PSIZE_X32    2U
#define FLASH_PSIZE_X64    3U

#define FLASH_MAX_SECTOR       5U
#define FLASH_BOOTLOADER_END   2U

#define FLASH_TIMEOUT_COUNT 7U

uint8_t  FLASH_Unlock(FLASH_RegDef_t* pFLASHx);
void FLASH_Lock(FLASH_RegDef_t* pFLASHx);
uint8_t FLASH_WaitForLastOperation(FLASH_RegDef_t *pFLASHx);
uint8_t FLASH_EraseSector(FLASH_RegDef_t *pFLASHx,uint8_t sector);
void FLASH_ClearErrorFlags(FLASH_RegDef_t *pFLASHx);
uint8_t FLASH_ProgramWord(FLASH_RegDef_t *pFLASHx,uint32_t address,uint32_t data);
uint8_t FLASH_ProgramHalfWord(FLASH_RegDef_t *pFLASHx,uint32_t address,uint16_t data);
uint8_t FLASH_ProgramByte(FLASH_RegDef_t *pFLASHx,uint32_t address,uint8_t data);
uint8_t FLASH_ReadWord(uint32_t address, uint32_t *data);
uint8_t FLASH_ReadBuffer(uint32_t address, uint8_t *buffer,uint32_t length);
uint8_t FLASH_Write(FLASH_RegDef_t *pFLASHx, uint32_t address, uint8_t *buffer,uint32_t length);
uint8_t FLASH_Verify(uint32_t address, uint8_t *buffer, uint32_t length);
uint8_t FLASH_EraseApplication(FLASH_RegDef_t* pFLASHx);

#endif /* FLASH_DRIVER_H_ */
