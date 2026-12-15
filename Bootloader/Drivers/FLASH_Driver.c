#include "FLASH_Driver.h"

uint8_t FLASH_Unlock(FLASH_RegDef_t* pFLASHx)
{
	if(pFLASHx->CR & (1 << F_LOCK))
	{
		pFLASHx->KEYR=FLASH_KEY1;
		pFLASHx->KEYR=FLASH_KEY2;
	}
	if(pFLASHx->CR & (1 << F_LOCK))
	{
		return FLASH_ERROR;

	}
	return FLASH_OK;
}

void FLASH_Lock(FLASH_RegDef_t* pFLASHx)
	{
		pFLASHx->CR |= (1 << F_LOCK);
	}

uint8_t FLASH_WaitForLastOperation(FLASH_RegDef_t *pFLASHx)
{
	uint32_t timeout = FLASH_TIMEOUT_COUNT;
	while(pFLASHx->SR & (1 << F_BSY) && timeout > 0)
	{
		timeout--;
	}

	if (pFLASHx->SR & (1 << F_BSY))
	{
		return FLASH_TIMEOUT;
	}
	return FLASH_OK;
}

static void FLASH_SetPSIZE(FLASH_RegDef_t *pFLASHx, uint32_t size)
{
    pFLASHx->CR &= ~(0x3U << F_PSIZE);
    pFLASHx->CR |= (size << F_PSIZE);
}

uint8_t FLASH_EraseSector(FLASH_RegDef_t *pFLASHx,uint8_t sector)
{
	uint8_t status;
	if (sector > FLASH_MAX_SECTOR || sector <= FLASH_BOOTLOADER_END)
	{
		return FLASH_ERROR;
	}
	if (pFLASHx->CR & (1U << F_LOCK))
	{
	    return FLASH_ERROR;
	}

	status=FLASH_WaitForLastOperation(pFLASHx);

	if (status != FLASH_OK)
	{
		return status;
	}

	FLASH_SetPSIZE(pFLASHx, FLASH_PSIZE_X32);

	FLASH_ClearErrorFlags(pFLASHx);
	pFLASHx->CR &= ~(0xF << F_SNB);
	pFLASHx->CR |= (1 << F_SER);
	pFLASHx->CR |= ((uint32_t)sector << F_SNB);
	pFLASHx->CR |= (1 << F_STRT);

	status = FLASH_WaitForLastOperation(pFLASHx);

	pFLASHx->CR &= ~(1 << F_SER);

	if (status != FLASH_OK)
	{
	    return status;
	}

	if (pFLASHx->SR & FLASH_SR_ERR_MASK)
	{
	    return FLASH_ERROR;
	}
	return status;
}

void FLASH_ClearErrorFlags(FLASH_RegDef_t *pFLASHx)
{
	pFLASHx->SR = FLASH_SR_ERR_MASK;
}

uint8_t FLASH_ProgramWord(FLASH_RegDef_t *pFLASHx,uint32_t address,uint32_t data)
{
	uint8_t status;
	if (address < FLASH_APP_START_ADDR || (address > (FLASH_APP_END_ADDR - 3U)))
		{
			return FLASH_RANGE_ERROR;
		}

	if (address % 4U != 0U)
		{
			return FLASH_ALIGN_ERROR;
		}

	if(pFLASHx->CR & (1 << F_LOCK))
		{
	    	return FLASH_ERROR;
		}

	status = FLASH_WaitForLastOperation(pFLASHx);

	if (status != FLASH_OK)
		{
			return status;
		}

	FLASH_ClearErrorFlags(pFLASHx);

	//configuring the p_size
	FLASH_SetPSIZE(pFLASHx, FLASH_PSIZE_X32);
	//Flash programming activated
	pFLASHx->CR |= (0x1U << F_PG);

	*((__vo uint32_t*) address)=data;

	// Wait for programming operation
	status = FLASH_WaitForLastOperation(pFLASHx);

	//Flash programming deactivated
	pFLASHx->CR &= ~(1U << F_PG);

	if (status != FLASH_OK)
	{
	    return status;
	}

	// Check programming errors
	if (pFLASHx->SR & FLASH_SR_ERR_MASK)
	{
	    return FLASH_ERROR;
	}

	return FLASH_OK;
}

uint8_t FLASH_ProgramHalfWord(FLASH_RegDef_t *pFLASHx,uint32_t address,uint16_t data)
{
	uint8_t status;
	if (address < FLASH_APP_START_ADDR || (address > (FLASH_APP_END_ADDR - 1U)))
		{
			return FLASH_RANGE_ERROR;
		}

	if (address % 2U != 0U)
		{
			return FLASH_ALIGN_ERROR;
		}

	if(pFLASHx->CR & (1 << F_LOCK))
		{
			return FLASH_ERROR;
		}

	status = FLASH_WaitForLastOperation(pFLASHx);

	if (status != FLASH_OK)
		{
			return status;
		}

	FLASH_ClearErrorFlags(pFLASHx);

	//configuring the p_size
	FLASH_SetPSIZE(pFLASHx, FLASH_PSIZE_X16);
	//Flash programming activated
	pFLASHx->CR |= (0x1U << F_PG);

	*((__vo uint16_t*) address)=data;

	// Wait for programming operation
	status = FLASH_WaitForLastOperation(pFLASHx);

	//Flash programming deactivated
	pFLASHx->CR &= ~(1U << F_PG);

	if (status != FLASH_OK)
	{
		return status;
	}

	// Check programming errors
	if (pFLASHx->SR & FLASH_SR_ERR_MASK)
	{
		return FLASH_ERROR;
	}

	return FLASH_OK;
}

uint8_t FLASH_ProgramByte(FLASH_RegDef_t *pFLASHx,uint32_t address,uint8_t data)
{
	uint8_t status;
	if (address < FLASH_APP_START_ADDR || (address > (FLASH_APP_END_ADDR)))
		{
			return FLASH_RANGE_ERROR;
		}

	if(pFLASHx->CR & (1 << F_LOCK))
		{
			return FLASH_ERROR;
		}

	status = FLASH_WaitForLastOperation(pFLASHx);

	if (status != FLASH_OK)
		{
			return status;
		}

	FLASH_ClearErrorFlags(pFLASHx);

	//configuring the p_size
	FLASH_SetPSIZE(pFLASHx, FLASH_PSIZE_X8);
	//Flash programming activated
	pFLASHx->CR |= (0x1U << F_PG);

	*((__vo uint8_t*) address)=data;

	// Wait for programming operation
	status = FLASH_WaitForLastOperation(pFLASHx);

	//Flash programming deactivated
	pFLASHx->CR &= ~(1U << F_PG);

	if (status != FLASH_OK)
	{
		return status;
	}

	// Check programming errors
	if (pFLASHx->SR & FLASH_SR_ERR_MASK)
	{
		return FLASH_ERROR;
	}

	return FLASH_OK;
}
uint8_t FLASH_ReadWord(uint32_t address, uint32_t *data)
{
	if (data==NULL)
	{
		return FLASH_ERROR;
	}
	if(address < FLASH_APP_START_ADDR || (address > (FLASH_APP_END_ADDR -3U)))
	{
		return FLASH_RANGE_ERROR;
	}
	if (address % 4U != 0U)
	{
		return FLASH_ALIGN_ERROR;
	}
	*data=*((__vo uint32_t*)address);
	return FLASH_OK;
}

uint8_t FLASH_ReadBuffer(uint32_t address, uint8_t *buffer,uint32_t length)
{
	if (buffer == NULL)
	{
		return FLASH_ERROR;
	}
	if(address < FLASH_APP_START_ADDR || (address > (FLASH_APP_END_ADDR)))
	{
		return FLASH_RANGE_ERROR;
	}
	if (length > (FLASH_APP_END_ADDR - address + 1U))
	{
		return FLASH_RANGE_ERROR;
	}
	for (uint32_t i=0; i < length; i++)
	{
		buffer[i]=*((__vo uint8_t*)(address + i));
	}
	return FLASH_OK;

}

uint8_t FLASH_Write(FLASH_RegDef_t *pFLASHx, uint32_t address, uint8_t *buffer,uint32_t length)
{
	uint8_t status;
	uint32_t i = 0;
	uint32_t data;
	if ((pFLASHx == NULL) || (buffer == NULL) || (length == 0U))
	{
		return FLASH_ERROR;
	}
	if (address % 4U != 0U)
	{
	    return FLASH_ALIGN_ERROR;
	}
	if (address < FLASH_APP_START_ADDR || address > FLASH_APP_END_ADDR)
	{
		return FLASH_RANGE_ERROR;
	}
	if (length > (FLASH_APP_END_ADDR - address +1U))
	{
		return FLASH_RANGE_ERROR;
	}
	status = FLASH_Unlock(pFLASHx);
	if (status != FLASH_OK)
	{
		return status;
	}
	while ((i < length) && (status == FLASH_OK))
	{
		if (length - i >=4)
		{
		data = ((uint32_t)buffer[i]) |
			   ((uint32_t)buffer[i + 1U] << 8U) |
			   ((uint32_t)buffer[i + 2U] << 16U) |
			   ((uint32_t)buffer[i + 3U] << 24U);
		status=FLASH_ProgramWord(pFLASHx,address,data);
		if (status == FLASH_OK)
			{
				i =i + 4U;
				address += 4U;
			}
		}

		else if (length - i >= 2U)
		{
			data = ((uint32_t)buffer[i]) |
					((uint32_t)buffer[i + 1U] << 8U);
			status=FLASH_ProgramHalfWord(pFLASHx,address,data);

			if (status == FLASH_OK)
			{
				i = i + 2U;
				address += 2U;
			}
		}
		else
		{
			data = ((uint32_t)buffer[i]);
			status=FLASH_ProgramByte(pFLASHx,address,data);
			if (status == FLASH_OK)
			{
				i = i + 1U;
				address += 1U;
			}
		}
	}
	FLASH_Lock(pFLASHx);
	return status;
}
uint8_t FLASH_Verify(uint32_t address, uint8_t *buffer, uint32_t length)
{

	const __vo uint8_t *pFlash;

	if((buffer == NULL) || (length == 0U))
	{
		return FLASH_ERROR;
	}
	if (address < FLASH_APP_START_ADDR || address > FLASH_APP_END_ADDR)
	{
		return FLASH_RANGE_ERROR;
	}
	if (length > (FLASH_APP_END_ADDR - address +1U))
	{
		return FLASH_RANGE_ERROR;
	}
	pFlash =	(const __vo uint8_t *)address;
	for (uint32_t j = 0U; j < length; j++)
	{
		if (buffer[j] != pFlash[j])
		{
			return FLASH_VERIFY_ERROR;
		}
	}
	return FLASH_OK;
}

uint8_t FLASH_EraseApplication(FLASH_RegDef_t* pFLASHx)
{
	uint8_t status;
	if (pFLASHx == NULL)
	{
		return FLASH_ERROR;
	}
	status = FLASH_Unlock(pFLASHx);
	if(status != FLASH_OK)
	{
		return status;
	}
	for(uint8_t sector = 3U; sector <= 5U; sector++)
	{
		status=FLASH_EraseSector(pFLASHx,sector);
		if (status != FLASH_OK)
		{
			break;
		}
	}
	FLASH_Lock(pFLASHx);
	return status;
}
