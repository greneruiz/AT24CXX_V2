
#include "ggg_stm32_helper.h"
#include "at24cxx.h"


#define USE_AT24C16

#if defined( USE_AT24C16 )
	#define MEM_ADDR_BYTE_SIZE		( AT24C16_ADDR_BYTE_SIZE		)
	#define MEM_WRITE_CYCLE_TIME_MS	( AT24C16_WRITE_CYCLE_TIME_MS	)
	#define MEM_BYTE_PER_PAGE		( AT24C16_BYTE_PER_PAGE			)
	#define MEM_PAGE_SIZE			( AT24C16_PAGE_SIZE				)
#elif defined( USE_AT24C32 )
	#define MEM_ADDR_BYTE_SIZE		( AT24C32_ADDR_BYTE_SIZE		)
	#define MEM_WRITE_CYCLE_TIME_MS	( AT24C32_WRITE_CYCLE_TIME_MS	)
	#define MEM_BYTE_PER_PAGE		( AT24C32_BYTE_PER_PAGE			)
	#define MEM_PAGE_SIZE			( AT24C32_PAGE_SIZE				)
#elif defined( USE_AT24C64 )
	#define MEM_ADDR_BYTE_SIZE		( AT24C64_ADDR_BYTE_SIZE		)
	#define MEM_WRITE_CYCLE_TIME_MS	( AT24C64_WRITE_CYCLE_TIME_MS	)
	#define MEM_BYTE_PER_PAGE		( AT24C64_BYTE_PER_PAGE			)
	#define MEM_PAGE_SIZE			( AT24C64_PAGE_SIZE				)
#endif


typedef enum
{
	I2C_BLOCKING,
	I2C_NONBLOCKING,
	I2C_DMA
} CommType;


#define LOG_ERROR_AND_HOLD()		\
	{								\
		printf( " FAILED !\n" );	\
		while(1){}					\
	}


#define EXECUTE_TEST( test, arg, com )	\
	do									\
	{									\
		if( test( &arg, com ) == FAIL )	\
		{								\
			printf( " FAILED !\n" );	\
			while(1){}					\
		}								\
	} while(0)

