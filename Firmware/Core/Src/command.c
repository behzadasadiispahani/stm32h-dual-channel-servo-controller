

#include "command.h"

__IO	uint8_t						SCAN_RX_BUFF[RX_BUF_SIZE]		= {0};
__IO	uint16_t					idxWriteScanRx							= SCAN_RX_START;

__IO	MOTOR_SUPPLY			MOTOR_SUPPLY_CONFIG					= {0};
__IO  uint8_t 					ACTIVATE_TELE								=  0;




