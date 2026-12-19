/**********************************************************************
stm32f446ret6.h
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: STM32F446RET6
**********************************************************************/
#ifndef STM32F4XX_FAMILY_H
#define STM32F4XX_FAMILY_H

#include <stm32f446_gpio.h>
#include "stm32f446_dev.h"
#include "stm32f446_irq.h"

/****************************************/
/*******   0 -> HSI    1->HSE   *********/
#define H_Clock_Source 1
/****   PLL ON -> 1    PLL OFF = 0   ****/
#define PLL_ON_OFF 1
/****************************************/

// Clamping wrappers
#define LIMIT_INC(val, max, min)  ((val) >= (max) ? (min) : (val) + 1)
#define LIMIT_DEC(val, max, min)  ((val) <= (min) ? (max) : (val) - 1)

/*******************************************************************/
/************************* Generic UTILS ***************************/
/*******************************************************************/
typedef enum {
	USART_STOP_1   = 0,
	USART_STOP_0_5,
	USART_STOP_2,
	USART_STOP_1_5
} USART_StopBits_t;

typedef struct { uint8_t sequence[16]; uint8_t length; uint8_t index; } ADC_RegularTracker;
typedef struct { uint8_t sequence[4];  uint8_t length; uint8_t index; } ADC_InjectTracker;

/************************* Generic UTILS ***************************/
U_word writeHLbyte(uint16_t v);

/************************** I2C UTILS ******************************/
void I2C_SclClock(I2C_TypeDef *i2c, uint32_t scl_hz);

/**************************** ADC UTILS ****************************/
void adc_set_regular_auto(ADC_TypeDef *adc, ADC_RegularTracker *tracker, uint8_t count, ...);
void adc_set_injected_auto(ADC_TypeDef *adc, ADC_InjectTracker *tracker, uint8_t count, ...);

/************************** USART UTILS ***************************/
void Usart_WordLength(USART_TypeDef* usart, uint8_t wordlength);
void Usart_StopBits(USART_TypeDef* usart, USART_StopBits_t stopbits);
void Usart_SamplingMode(USART_TypeDef* usart, uint8_t samplingmode, uint32_t baudrate);

/************************** FPU ENABLE *****************************/
void fpu_enable(void);

#endif
/*** EOF ***/

