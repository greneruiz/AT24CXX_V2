/**
 * ===================================================================
 *  File Name: at24cxx.c
 *  Type     : Device Controller C-source
 *  Purpose  : AT24CXX - Serial EEPROM
 *  Version  : 4.4
 * ===================================================================
 *  Description
 * 		* AT24C32 32Kb EEPROM controller for STM32F1xx.
 * 		* 32 bytes per page for 128 pages.
 * 		* Communication is thru I2C.
 * 		* DeviceID LSNibble is based on A2..A0 straps (for AT24C32/64)
 * ===================================================================
 *  Revision History
 *  Version/Date : V1.0 / 2025-Oct-24 / G.RUIZ
 * 		* Initial release
 * 		* Implemented at24cxx.c for opacity
 * 		* Implemented error catches
 * 	Version/Date : v2.0 / 2025-Dec-20 / G.RUIZ
 * 		* Implemented G_HAL library for MCU portability
 * 		* Removed vtI2C data structure
 * 		* Renamed function arguments for clarity
 * 		* Performed housekeeping
 * 		* Fixed bug for AT24C16: word address should only send 1 byte
 *  Version/Date : v2.1  / 2026-Jan-01 / G.RUIZ
 * 		* Happy new year!!
 * 		* Added non-blocking interrupt based functions
 *  Version/Date : v2.2 / 2026-Mar-01 / G.RUIZ
 * 		* Added sequential communication tests
 *  Version/Date : v2.3 / 2026-Mar-01 / G.RUIZ
 * 		* Added sequential communication tests
 *	Version/Date : v4.4 / 2026-Mar-06 / G.RUIZ
 *		* Added DMA-receeive function
 * ===================================================================
 */



#include "at24cxx.h"



typedef enum
{
	WR_BIT,
	RD_BIT
} EEPROM_AccessType;


/**
 * ===================================================================
 * @brief	SECTION_3.0 Function declarations
 * ===================================================================
 */

/**
 * @brief	Write byte/s to EEPROM, starting from the given address.
 * @param	eeprom - The AT24CXX handler object
 * @param	addr - EEPROM address
 * @param	size - Number of bytes to write
 * @param	wbuffer - Pointer to the array of bytes to be written to EEPROM
 * @return	0x01 = PASS
 * @return	0x00 = FAIL
 * 
 */
ReturnType eeprom_write( AT24CXX * eeprom, uint16_t addr, uint16_t size, uint8_t * wbuffer );

/**
 * @brief	Read byte/s from EEPROM.
 * @param	eeprom - The AT24CXX handler object
 * @param	accessMode - If READ_CURRENT, no start address is send, and will sequentially read the memory.
 *						If READ_ADDRESSED, sequentially reads the memory starting from the given address.
 * @param	addr - EEPROM start address
 * @param	size - Number of bytes to read
 * @param	rbuffer - Pointer to the array of bytes read from EEPROM
 * @return	0x01 = PASS
 * @return	0x00 = FAIL
 */
ReturnType eeprom_read( AT24CXX * eeprom, ReadAccessMode accessMode, uint16_t addr, uint16_t size, uint8_t * rbuffer );

/**
 * @brief	Read a stream of bytes to EEPROM, starting from the given address
 * 			The difference between read() and read_seq() is in the underlying hardware-level function;
 * 			In read(), it performs separate write() into read(). In read_seq(), it uses sequential read,
 * 			which encapsulates write() into read() in one function.
 * @param	eeprom - The AT24CXX handler object
 * @param	addr - EEPROM address
 * @param	size - Number of bytes to read
* @param	rbuffer - Pointer to the array of bytes read from EEPROM
 * @return	0x01 = Success; 0x00 = Failed
 * 
 */
ReturnType eeprom_read_seq( AT24CXX * eeprom, uint16_t addr, uint16_t size, uint8_t * rbuffer );
	
/**
 * @brief	Non-blocking function to write byte/s to EEPROM, starting from the given address.
 * @param	eeprom - The AT24CXX handler object
 * @param	addr - EEPROM address
 * @param	size - Number of bytes to write
 * @param	wbuffer - Pointer to the array of bytes to be written to EEPROM
 * @return	0x01 = PASS
 * @return	0x00 = FAIL
 * 
 */
ReturnType eeprom_write_nb( AT24CXX * eeprom, uint16_t addr, uint16_t size, uint8_t * wbuffer );

/**
 * @brief	Non-blocking function to read byte/s from EEPROM.
 * @param	eeprom - The AT24CXX handler object
 * @param	size - Number of bytes to read
 * @return	0x01 = PASS
 * @return	0x00 = FAIL
 */
ReturnType eeprom_read_nb( AT24CXX * eeprom, uint16_t size );

/**
 * @brief	Non-blocking function to read a stream of bytes to EEPROM, starting from the given address
 * 			The difference between read() and read_seq() is in the underlying hardware-level function;
 * 			In read(), it performs separate write() into read(). In read_seq(), it uses sequential read,
 * 			which encapsulates write() into read() in one function.
 * @param	eeprom - The AT24CXX handler object
 * @param	size - Number of bytes to read
 * @return	0x01 = PASS
 * @return	0x00 = FAIL
 */
ReturnType eeprom_read_seq_nb( AT24CXX * eeprom, uint16_t addr, uint16_t size );

/**
 * @brief	Checks for the current I2C state.
 * @param	i2c G_HAL_I2C_Handle defined in g_hal_i2c.h
 * @return	0x01 = PASS (state = I2C_STATE_IDLE)
 * @return	0x00 = FAIL (state != I2C_STATE_IDLE)
 */
ReturnType eeprom_check_i2c_status( G_HAL_I2C_Handle * i2c );

void eeprom_send_memory_address_nb( AT24CXX * eeprom, uint16_t addr );

/**
 * @brief	Performs an I2C-write using DMA.
 * @param	eeprom - The AT24CXX handler object
 * @param	addr - EEPROM address
 * @param	size - Number of bytes to write
 * @param	wrbuffer - Pointer to the array of bytes to be written to EEPROM.
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 */
ReturnType eeprom_write_dma( AT24CXX * eeprom, uint16_t addr, uint16_t size, uint8_t * wbuffer );

/**
 * @brief	Performs an I2C-read using DMA.
 * @param	eeprom - The AT24CXX handler object
 * @param	size - Number of bytes to read
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType eeprom_read_dma( AT24CXX * eeprom, uint16_t size );



/**
 * ===================================================================
 * @brief	Factory Function for AT24CXX handler object
 * ===================================================================
 */

#if defined( USE_DYNAMIC_ALLOCATION )
	/**
	 * @brief	Factory to dynamically allocate an AT24CXX handler object.
	 * @param	type - Device model.
	 * @param	i2c - Pointer to an I2C object which will be used by *eeprom handler object.
	 * @param	devID_lsn - Least significant nibble of the device (through straps or as bank addressing)
	 * @return	The AT24CXX object handler created by this factory.
	 * 
	 */
	AT24CXX * InitializeEEPROM( AT24C_Type type, G_HAL_I2C_Handle * i2c, uint8_t devID_lsn )
	{
		AT24CXX * obj = (AT24CXX *)malloc( sizeof( AT24CXX ));
		if( obj == NULL || i2c == NULL )
			return NULL;
		
		obj->model_type = type;
		obj->i2c = i2c;
		obj->i2cAddr = DEVICE_ID | ( devID_lsn & 0x0E );
		obj->write = &eeprom_write;
		obj->read = &eeprom_read;
		obj->write_nb = &eeprom_write_nb;
		obj->write_addr_nb = &eeprom_send_memory_address_nb;
		obj->read_nb = &eeprom_read_nb;
		obj->i2c_is_idle = &eeprom_check_i2c_status;

		return obj;
	}
#else
	/**
	 * @brief	Factory to initialize an AT24CXX handler object.
	 * @param	eeprom - Pointer to an AT24CXX handler object.
	 * @param	i2c - Pointer to an I2C object which will be used by *eeprom handler object.
	 * @param	devID_lsn - Least significant nibble of the device (through straps or as bank addressing)
	 * @return	0x01 = Success; 0x00 = Failed
	 */
	ReturnType InitializeEEPROM( AT24CXX * eeprom, AT24C_Type type, G_HAL_I2C_Handle * i2c, uint8_t devID_lsn )
	{
		if( i2c == NULL )
			return FAIL;

		eeprom->model_type = type;
		eeprom->i2c = i2c;
		eeprom->i2cAddr = DEVICE_ID | ( devID_lsn & 0x0E );
		eeprom->write = &eeprom_write;
		eeprom->read = &eeprom_read;
		eeprom->read_seq = &eeprom_read_seq;
		eeprom->write_nb = &eeprom_write_nb;
		eeprom->write_addr_nb = &eeprom_send_memory_address_nb;
		eeprom->read_nb = &eeprom_read_nb;
		eeprom->read_seq_nb = &eeprom_read_seq_nb;
		eeprom->i2c_is_idle = &eeprom_check_i2c_status;
		eeprom->write_dma = &eeprom_write_dma;
		eeprom->read_dma = &eeprom_read_dma;

		return PASS;
	}
#endif


/**
 * ===================================================================
 * @brief	Function definitions - blocking
 * ===================================================================
 */

static void eeprom_send_memory_address( AT24CXX * eeprom, uint16_t addr )
{
	uint8_t _memAddr[AT24CXX_MAX_ADDR_BYTE_SIZE];
	uint16_t _size = 0U;

	/* Prepare the word address according to device model type */	
	if( eeprom->model_type == AT24C16 )											
	{
		_memAddr[0] = addr & 0x00FF;
		_size = AT24C16_ADDR_BYTE_SIZE;
	}
	else
	{
		_memAddr[0] = ( addr & 0xFF00 ) >> 8U;
		_memAddr[1] = addr & 0x00FF;
		_size = AT24C32_64_ADDR_BYTE_SIZE;
	}

	eeprom->i2c->send( eeprom->i2c, I2C_RESTART_ENABLED, _size, _memAddr );	/* Send the word address, keeping the transaction open */
}

ReturnType eeprom_write( AT24CXX * eeprom, uint16_t addr, uint16_t size, uint8_t * wbuffer )
{
	if( eeprom == NULL )
		return FAIL;

	eeprom->i2c->tgtDevAddr = eeprom->i2cAddr | WR_BIT;					/* Assemble the device address */
	eeprom_send_memory_address( eeprom, addr );							/* Prepare the memory address */

	eeprom->i2c->send_bytes( eeprom->i2c, size, wbuffer );
	eeprom->i2c->stop( eeprom->i2c );									/* Manually stop the I2C transaction */

	return PASS;
}

ReturnType eeprom_read( AT24CXX * eeprom, ReadAccessMode accessMode, uint16_t addr, uint16_t size, uint8_t * rbuffer )
{
	if( eeprom == NULL )
		return FAIL;

	if( accessMode == READ_ADDRESSED )
	{
		eeprom->i2c->tgtDevAddr = eeprom->i2cAddr | WR_BIT;				/* Assemble the device address */
		eeprom_send_memory_address( eeprom, addr );						/* Prepare the memory address */
	}

	eeprom->i2c->tgtDevAddr = eeprom->i2cAddr | RD_BIT;
	eeprom->i2c->receive( eeprom->i2c, size, rbuffer );

	return PASS;
}


ReturnType eeprom_read_seq( AT24CXX * eeprom, uint16_t addr, uint16_t size, uint8_t * rbuffer )
{
	if( eeprom == NULL )
		return FAIL;

	uint8_t _memAddr[AT24CXX_MAX_ADDR_BYTE_SIZE];
	uint16_t _size = 0U;

	/* Prepare the word address according to device model type */	
	if( eeprom->model_type == AT24C16 )											
	{
		_memAddr[0] = addr & 0x00FF;
		_size = AT24C16_ADDR_BYTE_SIZE;
	}
	else
	{
		_memAddr[0] = ( addr & 0xFF00 ) >> 8U;
		_memAddr[1] = addr & 0x00FF;
		_size = AT24C32_64_ADDR_BYTE_SIZE;
	}
	eeprom->i2c->tgtDevAddr = eeprom->i2cAddr;
	eeprom->i2c->sequential( eeprom->i2c, _size, _memAddr, size, rbuffer );
	
	return PASS;
}


/**
 * ===================================================================
 * @brief	Function definitions - non-blocking
 * ===================================================================
 */

/**
 * @brief	Non-blocking: Write byte/s to EEPROM, starting from the given address.
 * @param	eeprom - The AT24CXX handler object
 * @param	addr - EEPROM address
 * @param	size - Number of bytes to write
 * @param	wbuffer - Pointer to the array of bytes to be written to EEPROM
 * @return	0x01 = Success; 0x00 = Failed
 * 
 */
ReturnType eeprom_write_nb( AT24CXX * eeprom, uint16_t addr, uint16_t size, uint8_t * wbuffer )
{
	if( eeprom == NULL )
		return FAIL;
		
	uint16_t _size = 0U;

	if( eeprom->model_type == AT24C16 )											
	{
		eeprom->int_buffer[0] = addr & 0x00FF;
		_size = AT24C16_ADDR_BYTE_SIZE + size;

		for( uint16_t i = 0U; i < size; i++ )
		{
			eeprom->int_buffer[i + 1] = wbuffer[i];
		}
	}
	else
	{
		eeprom->int_buffer[0] = ( addr & 0xFF00 ) >> 8U;
		eeprom->int_buffer[1] = addr & 0x00FF;
		_size = AT24C32_64_ADDR_BYTE_SIZE + size;

		for( uint16_t i = 0U; i < size; i++ )
		{
			eeprom->int_buffer[i + 2] = wbuffer[i];
		}
	}

	eeprom->i2c->tgtDevAddr = eeprom->i2cAddr | WR_BIT;
	eeprom->i2c->send_nb( eeprom->i2c, I2C_RESTART_DISABLED, _size, eeprom->int_buffer );
//	for( int i = 0; i < 900; i++ ){}
	return PASS;
}


void eeprom_send_memory_address_nb( AT24CXX * eeprom, uint16_t addr )
{
	uint16_t _size = 0U;

	/* Prepare the word address according to device model type */	
	if( eeprom->model_type == AT24C16 )											
	{
		eeprom->int_buffer[0] = addr & 0x00FF;
		_size = AT24C16_ADDR_BYTE_SIZE;
	}
	else
	{
		eeprom->int_buffer[0] = ( addr & 0xFF00 ) >> 8U;
		eeprom->int_buffer[1] = addr & 0x00FF;
		_size = AT24C32_64_ADDR_BYTE_SIZE;
	}

	eeprom->i2c->tgtDevAddr = eeprom->i2cAddr | WR_BIT;
	eeprom->i2c->send_nb( eeprom->i2c, I2C_RESTART_ENABLED, _size, eeprom->int_buffer );	/* Send the word address, keeping the transaction open */
}


ReturnType eeprom_read_nb( AT24CXX * eeprom, uint16_t size )
{
	if( eeprom == NULL )
		return FAIL;

//	if( accessMode == READ_ADDRESSED )
//	{
//		eeprom->i2c->tgtDevAddr = eeprom->i2cAddr | WR_BIT;
//		eeprom_send_memory_address_nb( eeprom, addr );
//	}

	eeprom->i2c->tgtDevAddr = eeprom->i2cAddr | RD_BIT;
	eeprom->i2c->receive_nb( eeprom->i2c, size, eeprom->int_buffer );

	return PASS;
}

ReturnType eeprom_read_seq_nb( AT24CXX * eeprom, uint16_t addr, uint16_t size )
{
	if( eeprom == NULL )
		return FAIL;

//	uint8_t _memAddr[AT24CXX_MAX_ADDR_BYTE_SIZE];
	uint16_t _size = 0U;

	/* Prepare the word address according to device model type */	
	if( eeprom->model_type == AT24C16 )											
	{
		eeprom->int_buffer[0] = addr & 0x00FF;
		_size = AT24C16_ADDR_BYTE_SIZE;
	}
	else
	{
		eeprom->int_buffer[0] = ( addr & 0xFF00 ) >> 8U;
		eeprom->int_buffer[1] = addr & 0x00FF;
		_size = AT24C32_64_ADDR_BYTE_SIZE;
	}
	eeprom->i2c->tgtDevAddr = eeprom->i2cAddr;
	eeprom->i2c->sequential_nb( eeprom->i2c, _size, eeprom->int_buffer, size, eeprom->int_buffer );
	
	return PASS;
}


/**
 * @brief	Checks for the current I2C state.
 * @param	i2c G_HAL_I2C_Handle defined in g_hal_i2c.h
 * @return	0x01 = PASS (state = I2C_STATE_IDLE)
 * @return	0x00 = FAIL (state != I2C_STATE_IDLE)
 */
ReturnType eeprom_check_i2c_status( G_HAL_I2C_Handle * i2c )
{
	return i2c->check_irq( i2c );
}


/**
 * @brief	Performs an I2C-write using DMA.
 * @param	eeprom - The AT24CXX handler object
 * @param	addr - EEPROM address
 * @param	size - Number of bytes to write
 * @param	wrbuffer - Pointer to the array of bytes to be written to EEPROM.
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 */
ReturnType eeprom_write_dma( AT24CXX * eeprom, uint16_t addr, uint16_t size, uint8_t * wbuffer )
{
	if( eeprom == NULL )
		return FAIL;
	
	if( eeprom->i2c->txDMAHandle == NULL )
		return FAIL;

	uint16_t _size = 0U;
	if( eeprom->model_type == AT24C16 )											
	{
		eeprom->int_buffer[0] = addr & 0x00FF;
		_size = AT24C16_ADDR_BYTE_SIZE + size;

		for( uint16_t i = 0U; i < size; i++ )
		{
			eeprom->int_buffer[i + 1] = wbuffer[i];	/// TODO: We may have to put a mutex for this buffer...
		}
	}
	else
	{
		eeprom->int_buffer[0] = ( addr & 0xFF00 ) >> 8U;
		eeprom->int_buffer[1] = addr & 0x00FF;
		_size = AT24C32_64_ADDR_BYTE_SIZE + size;

		for( uint16_t i = 0U; i < size; i++ )
		{
			eeprom->int_buffer[i + 2] = wbuffer[i];
		}
	}	

	eeprom->i2c->tgtDevAddr = eeprom->i2cAddr | WR_BIT;
	eeprom->i2c->send_dma( eeprom->i2c, _size, eeprom->int_buffer, G_HAL_PRIORITY_HIGH );


	return PASS;
}


/**
 * @brief	Performs an I2C-read using DMA.
 * @param	eeprom - The AT24CXX handler object
 * @param	size - Number of bytes to read
 * @return	0x00 (FAIL)
 * @return	0x01 (PASS)
 * 
 */
ReturnType eeprom_read_dma( AT24CXX * eeprom, uint16_t size )
{
	if( eeprom == NULL )
		return FAIL;

	if( eeprom->i2c->rxDMAHandle == NULL )
		return FAIL;

	eeprom->i2c->tgtDevAddr = eeprom->i2cAddr | RD_BIT;
	eeprom->i2c->receive_dma( eeprom->i2c, size, eeprom->int_buffer, G_HAL_PRIORITY_HIGH );

	return PASS;
}