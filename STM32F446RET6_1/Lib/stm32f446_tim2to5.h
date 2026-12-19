/******************************************************************************
	STM32 XXX TIM 2 to 5
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: STM32-XXX
Date:     22062023
Comment:
	
*******************************************************************************/
#ifndef _STM32FXXXTIM2TO5_H_
	#define _STM32FXXXTIM2TO5_H_

/*** Library ***/
#include "stm32f446ret6.h"
/*** TIMER 2 to 5 TypeDef ***/
// ( 2 and 5 ) TIM
typedef const struct
{
	/*** Bit Mapping ***/
	TIM_TypeDef* instance;
	/*** Clock and Nvic ***/
	void (*clock)(uint8_t state);
	void (*nvic)(uint8_t state);
	/*** Other ***/
	void (*start)(void);
	void (*stop)(void);
}STM32FXXX_TIM2_Handler, STM32FXXX_TIM5_Handler;
// ( 3 and 4 ) TIM
typedef const struct
{
	/*** Clock and Nvic ***/
	void (*clock)(uint8_t state);
	void (*nvic)(uint8_t state);
	/*** Other ***/
	void (*start)(void);
	void (*stop)(void);
}STM32FXXX_TIM3_Handler, STM32FXXX_TIM4_Handler;

STM32FXXX_TIM2_Handler* tim2(void);
STM32FXXX_TIM3_Handler* tim3(void);
STM32FXXX_TIM4_Handler* tim4(void);
STM32FXXX_TIM5_Handler* tim5(void);

#endif
/*** EOF ***/

