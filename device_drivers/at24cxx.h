/**
 * ===================================================================
 *  File Name: at24cxx.h
 *  Type     : Device Controller C-header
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
 *  Version/Date : V1.0 / 2025-Sep-01 / G.RUIZ
 * 		* Initial release
 *  Version/Date : V1.1 / 2025-Sep-06 / G.RUIZ
 * 		* Modified for new I2C controller
 *  Version/Date : V2.0 / 2025-Oct-17 / G.RUIZ
 * 		* Renamed to at24cxx.h
 * 		* Added capability for 16K & 64K devices
 *  Version/Date : V3.0 / 2025-Oct-23 / G.RUIZ
 * 		* Implemented at24cxx.c for opacity
 * 		* Added typedef struct AT24CXX
 * 	Version/Date : v4.0 / 2025-Dec-20 / G.RUIZ
 * 		* Implemented G_HAL library for MCU portability
 * 		* Removed vtI2C data structure
 * 		* Renamed function arguments for clarity
 * 		* Performed housekeeping
 * 		* Fixed bug for AT24C16: word address should only send 1 byte
 *  Version/Date : v4.1 / 2026-Jan-01 / G.RUIZ
 * 		* Happy new year!!
 * 		* Added non-blocking interrupt based functions
 *  Version/Date : v4.2 / 2026-Feb-09 / G.RUIZ
 * 		* Moved NULL definition to g_hal_def.h
 *  Version/Date : v4.2 / 2026-Mar-01 / G.RUIZ
 * 		* Added sequential communication tests
 *	Version/Date : v4.3 / 2026-Mar-06 / G.RUIZ
 *		* Added DMA-send function
 *	Version/Date : v4.4 / 2026-Mar-06 / G.RUIZ
 *		* Added DMA-receive function
 * ===================================================================
 */


#ifndef __AT24CXX__
#define __AT24CXX__


#include <stdint.h>


#include "g_hal.h"





/**
 * @brief	I2C device address for AT24Cxx devices.
 * 			Least significant nibble depends on straps,
 * 			or if used by the device as bank address.
 */ 
#define DEVICE_ID	( 0xA0		)


/**
 * @brief	Supported devices:
 */
typedef enum
{
	AT24C16,
	AT24C32,
	AT24C64
} AT24C_Type;


/**
 * @brief	Read access type
 */
typedef enum
{
	READ_CURRENT,
	READ_ADDRESSED
} ReadAccessMode;


/**
 * @brief	AT24CXX device specs
 */

#define AT24C16_ADDR_BYTE_SIZE			( 1U		)
#define AT24C16_WRITE_CYCLE_TIME_MS		( 10U		)
#define AT24C16_BYTE_PER_PAGE			( 16U		)
#define AT24C16_PAGE_SIZE				( 128U		)

#define AT24C32_64_ADDR_BYTE_SIZE		( 2U		)
#define AT24C32_64_WRITE_CYCLE_TIME_MS	( 20U		)
#define AT24C32_64_BYTE_PER_PAGE		( 32U		)
#define AT24C32_PAGE_SIZE				( 128U		)
#define AT24C64_PAGE_SIZE				( 256U		)

#define AT24CXX_MAX_ADDR_BYTE_SIZE		( AT24C32_64_ADDR_BYTE_SIZE )
#define AT24CXX_MAX_BYTE_PER_PAGE		( AT24C32_64_BYTE_PER_PAGE )
#define AT24CXX_BUFFER_ARRAY_SIZE		( AT24CXX_MAX_ADDR_BYTE_SIZE + AT24CXX_MAX_BYTE_PER_PAGE )

/**
 * @brief	AT24CXX object. User must create a variable at the main project,
 * 			then call InitializeEEPROM(). Requires a G_HAL_I2C_Handle object.
 * 
 */
typedef struct AT24CXX AT24CXX;


struct AT24CXX
{
	/* Device model (currently supported: AT24C16, AT24C32, AT24C64) */
	AT24C_Type model_type;
	
	/* EEPROM's I2C address, initialized by the InitializeEEPROM() factory function */
	uint8_t i2cAddr;

	/* Pointer to a G_HAL I2C object */
	G_HAL_I2C_Handle * i2c;

	/**
	 * @brief	Write byte/s to EEPROM, starting from the given address
	 * @param	eeprom - The AT24CXX handler object
	 * @param	addr - EEPROM address
	 * @param	size - Number of bytes to write
	 * @param	wrbuffer - Pointer to the array of bytes to be written to EEPROM.
	 * 			@attention	Do not write directly to the G_HAL_I2C_Handle object's buffer!
	 * 						Use a byte array and pass it by reference using this function.
	 * @return	0x01 = Success; 0x00 = Failed
	 * 
	 */
	ReturnType ( * write )( AT24CXX * eeprom, uint16_t addr, uint16_t size, uint8_t * wbuffer );

	/**
	 * @brief	Read byte/s from EEPROM.
	 * @param	eeprom - The AT24CXX handler object
	 * @param	accessMode - If READ_CURRENT, no start address is send, and will sequentially read the memory.
	 *						If READ_ADDRESSED, sequentially reads the memory starting from the given address.
	* @param	addr - EEPROM start address
	* @param	size - Number of bytes to read
	* @param	rbuffer - Pointer to the array of bytes read from EEPROM
	* @return	0x01 = Success; 0x00 = Failed
	*/
	ReturnType ( * read )( AT24CXX * eeprom, ReadAccessMode accessMode, uint16_t addr, uint16_t size, uint8_t * rbuffer );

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
	ReturnType ( * read_seq )( AT24CXX * eeprom, uint16_t addr, uint16_t size, uint8_t * rbuffer );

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
	ReturnType ( * write_nb )( AT24CXX * eeprom, uint16_t addr, uint16_t size, uint8_t * wbuffer );

	void ( * write_addr_nb )( AT24CXX * eeprom, uint16_t addr );

	/**
	 * @brief	Non-blocking function to read byte/s from EEPROM.
	 * @brief	The read bytes are stored in eeprom.int_buffer.
	 * @param	eeprom - The AT24CXX handler object
	* @param	size - Number of bytes to read
	* @return	0x01 = PASS
	* @return	0x00 = FAIL
	*/
	ReturnType ( * read_nb )( AT24CXX * eeprom, uint16_t size );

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
	ReturnType ( * read_seq_nb )( AT24CXX * eeprom, uint16_t addr, uint16_t size );

	/**
	 * @brief	Checks for the current I2C state.
	 * @param	i2c G_HAL_I2C_Handle defined in g_hal_i2c.h
	 * @return	0x01 = PASS (state = I2C_STATE_IDLE)
	 * @return	0x00 = FAIL (state != I2C_STATE_IDLE)
	 */
	ReturnType ( * i2c_is_idle )( G_HAL_I2C_Handle * i2c );

	/**
	 * @brief	Performs an I2C-write using DMA.
	 * @param	eeprom - The AT24CXX handler object
	 * @param	size - Number of bytes to write
	 * @param	wrbuffer - Pointer to the array of bytes to be written to EEPROM. Must include the EEPROM address.
	 * @return	0x00 (FAIL)
	 * @return	0x01 (PASS)
	 */
	ReturnType ( * write_dma )( AT24CXX * eeprom, uint16_t addr, uint16_t size, uint8_t * wbuffer );

	/**
	 * @brief	Performs an I2C-read using DMA.
	 * @param	eeprom - The AT24CXX handler object
	 * @param	size - Number of bytes to read
	 * @return	0x00 (FAIL)
	 * @return	0x01 (PASS)
	 * 
	 */
	ReturnType ( * read_dma )( AT24CXX * eeprom, uint16_t size );

	/* Internal byte buffer for interrupt/DMA-based communications. Also used as a readback buffer. */
	uint8_t int_buffer[AT24CXX_BUFFER_ARRAY_SIZE];
};



#ifdef USE_DYNAMIC_ALLOCATION
#include <stdlib.h>
	/**
	 * @brief	Factory to dynamically allocate an AT24CXX handler object.
	 * @param	type - Device model.
	 * @param	i2c - Pointer to an I2C object which will be used by *eeprom handler object.
	 * @param	devID_lsn - Least significant nibble of the device (through straps or as bank addressing)
	 * @return	The AT24CXX object handler created by this factory.
	 * 
	 */
	AT24CXX * InitializeEEPROM( AT24C_Type type, G_HAL_I2C_Handle * i2c, uint8_t devID_lsn );
#else
	/**
	 * @brief	Factory to initialize an AT24CXX handler object.
	 * @param	eeprom - Pointer to an AT24CXX handler object.
	 * @param	type - Device model.
	 * @param	i2c - Pointer to a G_HAL_I2C_Handle object which will be used by this *AT24CXX handler object.
	 * @param	devID_lsn - Least significant nibble of the device (through straps or as bank addressing)
	 * @return	0x01 = Success; 0x00 = Failed
	 */
	extern ReturnType InitializeEEPROM( AT24CXX * eeprom, AT24C_Type type, G_HAL_I2C_Handle * i2c, uint8_t devID_lsn );
#endif





#endif	///__AT24CXX__