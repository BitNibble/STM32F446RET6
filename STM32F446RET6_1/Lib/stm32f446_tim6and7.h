/******************************************************************************
	STM32 XXX TIM 6 and 7
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: STM32-XXX
Date:     22062023
Comment:
	
*******************************************************************************/
#ifndef _STM32FXXXTIM6AND7_H_
	#define _STM32FXXXTIM6AND7_H_

/*** Library ***/
#include "stm32f446ret6.h"
/*** TIMER TypeDef***/
// ( 6 and 7 ) TIM 
typedef const struct
{
	/*** Clock and Nvic ***/
	void (*clock)(uint8_t state);
	void (*nvic)(uint8_t state);
	/*** Other ***/
	void (*start)(void);
	void (*stop)(void);
}STM32FXXX_TIM6_Handler, STM32FXXX_TIM7_Handler;

STM32FXXX_TIM6_Handler* tim6(void);
STM32FXXX_TIM7_Handler* tim7(void);

#endif
/*** EOF ***/

