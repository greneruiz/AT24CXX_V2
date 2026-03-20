/**
 * ===================================================================
 *  File Name: eeprom_demo.c
 *  Type     : C source file
 *  Purpose  : AT24Cxx I2C demo file
 *  Version  : 2.4
 * ===================================================================
 *  Revision History
 *  Version/Date : V1.0 / 2025-Oct-25 / G.RUIZ
 * 		* Initial release
 *  Version/Date : v2.0 / 2026-Jan-17 / G.RUIZ
 * 		* Added non-blocking sequences
 * 		* Use custom hardware abstraction layer
 *		* Replaced STM32_I2C_EVENT_IRQ() with 
 		G_HAL_DEFINE_I2C_EVENT_IRQ() to conform with g_hal_i2c.h v1.3
 *		* Replaced STM32_I2C_ERROR_IRQ() with
		G_HAL_DEFINE_I2C_ERROR_IRQ() to conform with g_hal_i2c.h v1.3
	Version/Date : v2.2 / 2026-Mar-01 / G.RUIZ
 *		* Added sequential tests
 *	Version/Date : v2.3 / 2026-Mar-06 / G.RUIZ
 *		* DMA-send testing
 *	Version/Date : v2.4 / 2026-Mar-15 / G.RUIZ
 *		* Deprecated NVIC functions
 * ===================================================================
 */

#include <stdint.h>
#include <stdio.h>

#include "eeprom_demo.h"

	
ReturnType test_rand_byte( struct AT24CXX * eeprom, CommType comm )
{
	uint8_t rdByte = 0x00;
	uint8_t wrByte = 0xA5;
	char result[2] = { ' ', ' ' };
	printf( "test_rand_byte:\n" );

	if( comm == I2C_BLOCKING )
	{
		printf( "[BLK]\n" );
		if( eeprom->write( eeprom, 0x00, 1U, &wrByte ) == FAIL )
			return FAIL;

		stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );

		if( eeprom->read( eeprom, READ_ADDRESSED, 0x00, 1U, &rdByte ) == FAIL )
			return FAIL;
	}
	else
	{
		printf( "[NBK]\n" );
		if( eeprom->write_nb( eeprom, 0x00, 1U, &wrByte ) == FAIL )
			return FAIL;

		while( !eeprom->i2c_is_idle( eeprom->i2c )){}
		stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );

		eeprom->write_addr_nb( eeprom, 0x00 );
		while( !eeprom->i2c_is_idle( eeprom->i2c )){}
		if( eeprom->read_nb( eeprom, 1U ) == FAIL ) return FAIL;
		while( !eeprom->i2c_is_idle( eeprom->i2c )){}

		rdByte = eeprom->int_buffer[0];
	}

	stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );

	printf( " wr = \n" );
	byte_to_hex_chars( wrByte, result );
	puts( result );
	printf( " \n" );

	printf( "; rd = \n" );
	byte_to_hex_chars( rdByte, result );
	puts( result );
	printf( " \n\n" );

	return PASS;
}

ReturnType test_current_byte( struct AT24CXX * eeprom, CommType comm )
{
	uint8_t rdByte[2];
	uint8_t wrByte[2] = { 0xFF, 0x3C };
	char result[2] = { ' ', ' ' };

	printf( "test_current_byte:\n" );

	if( comm == I2C_BLOCKING )
	{
		printf( "[BLK]\n" );
		if( eeprom->write( eeprom, 0x00, 2U, wrByte ) == FAIL ) return FAIL;
		stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );

		if( eeprom->read( eeprom, READ_ADDRESSED, 0x00, 1U, &rdByte[0] ) == FAIL ) return FAIL;
		if( eeprom->read( eeprom, READ_CURRENT, 0x00, 1U, &rdByte[1] ) == FAIL ) return FAIL;
	}
	else
	{
		printf( "[NBK]\n" );
		if( eeprom->write_nb( eeprom, 0x00, 2U, wrByte ) == FAIL ) return FAIL;
		while( !eeprom->i2c_is_idle( eeprom->i2c )){}

		stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );

		eeprom->write_addr_nb( eeprom, 0x00 );
		while( !eeprom->i2c_is_idle( eeprom->i2c )){}
		if( eeprom->read_nb( eeprom, 1U ) == FAIL ) return FAIL;
		while( !eeprom->i2c_is_idle( eeprom->i2c )){}

		if( eeprom->read_nb( eeprom, 1U ) == FAIL ) return FAIL;
		while( !eeprom->i2c_is_idle( eeprom->i2c )){}

		rdByte[0] = eeprom->int_buffer[0];
		rdByte[1] = eeprom->int_buffer[1];
	}

	stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );

	printf( " wr = \n" );
	byte_to_hex_chars( wrByte[0], result );
	puts( result );
	printf( " \n" );
	byte_to_hex_chars( wrByte[1], result );
	puts( result );

	printf( "; rd = \n" );
	byte_to_hex_chars( rdByte[0], result );
	puts( result );
	printf( " \n" );
	byte_to_hex_chars( rdByte[1], result );
	puts( result );
	printf( " \n\n" );

	return PASS;
}

ReturnType test_page( struct AT24CXX * eeprom, CommType comm )
{
	uint8_t rdArray[MEM_BYTE_PER_PAGE];
	uint8_t wrArray[MEM_BYTE_PER_PAGE];
	char result[2] = { ' ', ' ' };

	uint8_t incr = 0U;

	while( incr < 2 )
	{
		for( uint8_t i = 0U; i < MEM_BYTE_PER_PAGE; i++ )
		{
			if( incr == 0x01 )
				wrArray[i] = i;
			else
				wrArray[i] = (uint8_t)( MEM_BYTE_PER_PAGE - i );
		}

		printf( "test_page:\n" );

		if( comm == I2C_BLOCKING )
		{
			printf( "[BLK]\n" );
			if( eeprom->write( eeprom, 0x00, MEM_BYTE_PER_PAGE, wrArray ) == FAIL ) return FAIL;
			stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );

			if( eeprom->read( eeprom, READ_ADDRESSED, 0x00, MEM_BYTE_PER_PAGE, rdArray ) == FAIL ) return FAIL;
		}
		else
		{
			printf( "[NBK]\n" );
			if( eeprom->write_nb( eeprom, 0x00, MEM_BYTE_PER_PAGE, wrArray ) == FAIL ) return FAIL;
			while( !eeprom->i2c_is_idle( eeprom->i2c )){}
			stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );

			eeprom->write_addr_nb( eeprom, 0x00 );
			while( !eeprom->i2c_is_idle( eeprom->i2c )){}
			if( eeprom->read_nb( eeprom, MEM_BYTE_PER_PAGE ) == FAIL ) return FAIL;
			while( !eeprom->i2c_is_idle( eeprom->i2c )){}

			for( uint8_t i = 0U; i < MEM_BYTE_PER_PAGE; i++ )
			{
				rdArray[i] = eeprom->int_buffer[i];
			}
		}

		stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );
		printf( " rd = \n" );
		for( uint8_t i = 0U; i < MEM_BYTE_PER_PAGE; i++ )
		{
			byte_to_hex_chars( rdArray[i], result );
			puts( result );
			printf( " \n" );
		}
		printf( " \n\n" );

		incr++;
	}
	return PASS;
}

ReturnType test_rand_2bytes( struct AT24CXX * eeprom, CommType comm )
{
	uint8_t rdByte[2];
	uint8_t wrByte[2] = { 0xAB, 0xCD };
	char result[2] = { ' ', ' ' };

	printf( "\ntest_rand_2bytes: \n" );

	if( comm == I2C_BLOCKING )
	{
		printf( "[BLK]\n" );
		if( eeprom->write( eeprom, 0x10, 2U, wrByte ) == FAIL ) return FAIL;
		stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );

		if( eeprom->read( eeprom, READ_ADDRESSED, 0x10, 2U, rdByte ) == FAIL ) return FAIL;
	}
	else
	{
		printf( "[NBK]\n" );
		if( eeprom->write_nb( eeprom, 0x10, 2U, wrByte ) == FAIL ) return FAIL;
		while( !eeprom->i2c_is_idle( eeprom->i2c )){}
		stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );

		eeprom->write_addr_nb( eeprom, 0x10 );
		while( !eeprom->i2c_is_idle( eeprom->i2c )){}
		if( eeprom->read_nb( eeprom, 2U ) == FAIL ) return FAIL;
		while( !eeprom->i2c_is_idle( eeprom->i2c )){}

		rdByte[0] = eeprom->int_buffer[0];
		rdByte[1] = eeprom->int_buffer[1];
	}
	
	stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );
	
	printf( "wr = \n" );
	byte_to_hex_chars( wrByte[0], result );
	puts( result );
	printf( " \n" );
	byte_to_hex_chars( wrByte[1], result );
	puts( result );

	printf( "; rd = \n" );
	byte_to_hex_chars( rdByte[0], result );
	puts( result );
	printf( " \n" );
	byte_to_hex_chars( rdByte[1], result );
	puts( result );
	printf( " \n\n" );

	return PASS;
}


ReturnType test_page_sequential( struct AT24CXX * eeprom, CommType comm )
{
	uint8_t rdArray[MEM_BYTE_PER_PAGE];
	uint8_t wrArray[MEM_BYTE_PER_PAGE];
	char result[2] = { ' ', ' ' };

	uint8_t startAddr = 0x20;

	for( uint8_t i = 0U; i < MEM_BYTE_PER_PAGE; i++ )
	{
		wrArray[i] = i * 2;
	}

//	printf( "test_page_sequential:\n" );

	if( comm == I2C_BLOCKING )
	{
//		printf( "[BLK]\n" );
		if( eeprom->write( eeprom, startAddr, MEM_BYTE_PER_PAGE, wrArray ) == FAIL ) return FAIL;
		stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );
		if( eeprom->read_seq( eeprom, startAddr, MEM_BYTE_PER_PAGE, rdArray ) == FAIL ) return FAIL;
	}
	else
	{
//		printf( "[NBK]\n" );
//		if( eeprom->write_nb( eeprom, startAddr, MEM_BYTE_PER_PAGE, wrArray ) == FAIL ) return FAIL;
//		while( !eeprom->i2c_is_idle( eeprom->i2c )){}
//		stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );

		///read_seq_nb here
		if( eeprom->read_seq_nb( eeprom, startAddr, MEM_BYTE_PER_PAGE ) == FAIL ) return FAIL;
		while( !eeprom->i2c_is_idle( eeprom->i2c )){}

		for( uint8_t i = 0U; i < MEM_BYTE_PER_PAGE; i++ )
		{
			rdArray[i] = eeprom->int_buffer[i];
		}		
	}

	stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );
//	printf( " rd = \n" );
	for( uint8_t i = 0U; i < MEM_BYTE_PER_PAGE; i++ )
	{
		byte_to_hex_chars( rdArray[i], result );
		puts( result );
//		printf( "\n" );
	}

//	printf( " \n\n" );
	return PASS;
}


ReturnType test_dma_send( struct AT24CXX * eeprom, CommType comm )
{
	uint8_t wrArray[MEM_BYTE_PER_PAGE];
//	char result[2] = { ' ', ' ' };

	uint8_t startAddr = 0x10;

	for( uint8_t i = 0U; i < MEM_BYTE_PER_PAGE; i++ )
	{
		wrArray[i] = ( i + 1 ) * 3;
	}

	/* Write using DMA */
	eeprom->write_dma( eeprom, startAddr, MEM_BYTE_PER_PAGE, wrArray );
	while( eeprom->i2c->txDMAHandle->check_state( eeprom->i2c->txDMAHandle ) == FAIL ){}
	
	stm32_set_and_wait_ms( MEM_WRITE_CYCLE_TIME_MS, 0x00 );

	/* Clear the buffer to be sure we're saving the reads there in the next step */
	for( uint8_t i = 0U; i < MEM_BYTE_PER_PAGE; i++ )
	{
		eeprom->int_buffer[i] = 0x00;
	}

	/* Read using DMA */
	if( comm == I2C_NONBLOCKING )
	{
		eeprom->write_nb( eeprom, startAddr, 0U, &wrArray[0] );
		while( !eeprom->i2c_is_idle( eeprom->i2c )){}
	}
	else return FAIL;

	eeprom->read_dma( eeprom, MEM_BYTE_PER_PAGE );
	while( eeprom->i2c->rxDMAHandle->check_state( eeprom->i2c->rxDMAHandle ) == FAIL ){}

	return PASS;
}




/**
 * Statically initialize an i2c and dma handle:
 * 
 */
G_HAL_I2C_Handle i2c;
G_HAL_DMA_Handle i2c_txdma;
G_HAL_DMA_Handle i2c_rxdma;


/**
 * Statically initialize the EEPROM object:
 */
AT24CXX eeprom;



int main( void )
{
	uint8_t devid_lsn;
	uint8_t led_logic = 0x00;

	#if defined( USE_AT24C16 )
		devid_lsn = 0x00;	/// use as block select
	#else
		devid_lsn = 0x0E;	/// use straps
	#endif

	stm32_init_led_and_button();
	stm32_set_mcu_clk_to_hse( 0x01, 0x00 );
	stm32_set_and_wait_ms( 500U, 0x00 );
	stm32_init_sw_uart();
	stm32_set_and_wait_ms( 500U, 0x00 );

	G_HAL_InitializeI2CHandle( &i2c, I2C_CH1, I2C_SM_100KHZ );
	InitializeEEPROM( &eeprom, AT24C16, &i2c, devid_lsn );
	stm32_set_and_wait_ms( 500U, 0x00 );

	/**
	 * EEPROM tests using BLOCKING I2C functions
	 */
	EXECUTE_TEST( test_rand_2bytes, eeprom, I2C_BLOCKING );
	EXECUTE_TEST( test_rand_byte, eeprom, I2C_BLOCKING );
	EXECUTE_TEST( test_current_byte, eeprom, I2C_BLOCKING );
	EXECUTE_TEST( test_page, eeprom, I2C_BLOCKING );
	EXECUTE_TEST( test_page_sequential, eeprom, I2C_BLOCKING );

	/**
	 * EEPROM tests using NON-BLOCKING (IRQ) I2C functions
	 */
	G_HAL_Enable_Cortex_IRQ();

	EXECUTE_TEST( test_rand_2bytes, eeprom, I2C_NONBLOCKING );
	EXECUTE_TEST( test_rand_byte, eeprom, I2C_NONBLOCKING );
	EXECUTE_TEST( test_current_byte, eeprom, I2C_NONBLOCKING );
	EXECUTE_TEST( test_page, eeprom, I2C_NONBLOCKING );
	EXECUTE_TEST( test_page_sequential, eeprom, I2C_NONBLOCKING );

	/**
	 * EEPROM tests using DMA-I2C functions
	 */
	G_HAL_InitializeDMAHandle( &i2c_txdma, 49 );	// 49 = stream6, channel1 (see RM0368 Table 28)
	G_HAL_InitializeDMAHandle( &i2c_rxdma, 41 );	// 41 = stream5, channel1 (see RM0368 Table 28)
	G_HAL_I2C_Assign_DMA( &i2c, &i2c_txdma, &i2c_rxdma );

	EXECUTE_TEST( test_dma_send, eeprom, I2C_NONBLOCKING );

	/**
	 * EEPROM test using FreeRTOS non-blocking (IRQ) I2C functions
	 */
//	G_HAL_Disable_Cortex_IRQ();
//	G_HAL_I2C_Disable_NVIC( &i2c );
//	G_HAL_I2C_Set_NVIC_Priority( &i2c, configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY, configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY );
//	G_HAL_I2C_Enable_NVIC( &i2c );
//	G_HAL_Enable_Cortex_IRQ();



	while(1)
	{
		stm32_led_set( led_logic );
		stm32_set_and_wait_ms( 500U, 0x00 );
		led_logic = ( ~led_logic ) & 0x01;
	}
}

/**
 * Create the function declarations for the NVIC functions
 */
G_HAL_DEFINE_I2C_EVENT_IRQ( i2c, 1 )
G_HAL_DEFINE_I2C_ERROR_IRQ( i2c, 1 )
G_HAL_DEFINE_DMA_EVENT_IRQ( i2c_txdma, 1, 6 )
G_HAL_DEFINE_DMA_EVENT_IRQ( i2c_rxdma, 1, 5 )



/**
 * Task1: Write to an EEPROM page, then read back the page. Loop the LED afterwards.
 */
