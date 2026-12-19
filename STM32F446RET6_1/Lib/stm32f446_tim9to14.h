/******************************************************************************
	STM32 XXX TIM 9 to 14
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: STM32-XXX
Date:     22062023
*******************************************************************************/
#ifndef _STM32FXXXTIM9TO14_H_
	#define _STM32FXXXTIM9TO14_H_

/*** Library ***/
#include "stm32f446ret6.h"

// ( 9/12 ) TIM
typedef const struct
{
	/*** Clock and Nvic ***/
	void (*clock)(uint8_t state);
	void (*nvic)(uint8_t state);
	/*** Other ***/
	void (*start)(void);
	void (*stop)(void);

}TIM9_Handle, TIM12_Handle;
// ( 10/11/13/14 ) TIM
typedef const struct
{
	/*** Clock and Nvic ***/
	void (*clock)(uint8_t state);
	void (*nvic)(uint8_t state);
	/*** Other ***/
	void (*start)(void);
	void (*stop)(void);

}TIM10_Handle, TIM11_Handle, TIM13_Handle, TIM14_Handle;

TIM9_Handle* tim9(void);
TIM10_Handle* tim10(void);
TIM11_Handle* tim11(void);
TIM12_Handle* tim12(void);
TIM13_Handle* tim13(void);
TIM14_Handle* tim14(void);

#endif

/*** EOF ***/

