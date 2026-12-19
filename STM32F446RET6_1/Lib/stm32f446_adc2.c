/******************************************************************************
	STM32 XXX ADC2
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: STM32-XXX
Date:     28022024
Comment:
	
*******************************************************************************/
/*** File Library ***/
#include <stm32f446_adc2.h>
#include <stm32f446_nvic.h>

/*** Define and Macro ***/
#define ADC_STAB_DELAY 15
#define END_OF_CONVERSION_TIME_OUT 100

/*** ADC2 ***/
#ifdef STM32F446xx

void ADC2_Clock(uint8_t state)
{
	if(state){ RCC->APB2ENR |= RCC_APB2ENR_ADC2EN; }else{ RCC->APB2ENR &= ~RCC_APB2ENR_ADC2EN; }
}
void ADC2_Nvic(uint8_t state)
{
	if(state){ exe()->write_bit_block(NVIC->ISER, 1, ADC_IRQn, 1); } else{ exe()->write_bit_block(NVIC->ICER, 1, ADC_IRQn, 1); }
}
void ADC2_start(void)
{
	exe()->write_field(&ADC2->CR2, ADC_CR2_ADON, ADC_CR2_ADON_Pos, 1);
}
void ADC2_stop(void)
{
	exe()->write_field(&ADC2->CR2, ADC_CR2_ADON, ADC_CR2_ADON_Pos, 0);
}

/*** ADC2 ***/
static STM32FXXX_ADC2_Handler stm32fxxx_adc2_setup = {
	.clock = ADC2_Clock,
	.nvic = ADC2_Nvic,
	.start = ADC2_start,
	.stop = ADC2_stop,
};

STM32FXXX_ADC2_Handler* adc2(void){ return (STM32FXXX_ADC2_Handler*) &stm32fxxx_adc2_setup; }

#endif

/*** EOF ***/

