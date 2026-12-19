/**********************************************************************
stm32f446_utils.c
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: STM32F446RET6
**********************************************************************/
#include "stm32f446ret6.h"
#include <stdarg.h>
#include <math.h>

/*** Generic UTILS ***/
U_word writeHLbyte(uint16_t v)
{
	U_word w;
	w.par.h = v >> 8;
	w.par.l = v & 0xFF;
	return w;
}
/************************** I2C UTILS ******************************/
void I2C_SclClock(I2C_TypeDef *i2c, uint32_t scl_hz)
{
	exe()->write_field(&i2c->CR1, I2C_CR1_SWRST, I2C_CR1_SWRST_Pos, 1);
	exe()->write_field(&i2c->CR1, I2C_CR1_SWRST, I2C_CR1_SWRST_Pos, 0);
	uint32_t pclk1    = dev()->get->pclk1();
	uint32_t freq_mhz = pclk1 / 1000000;
	exe()->write_block(&i2c->CR2, 6, 0, (freq_mhz & 0x3F));
	uint32_t ccr = 0;
	if (scl_hz <= 100000) {
		CLEAR_BIT(i2c->CCR, I2C_CCR_FS);
		ccr = pclk1 / (2 * scl_hz);
		if (ccr < 4) ccr = 4;
		exe()->write_block(&i2c->CCR, 12, 0, ccr);
		exe()->write_block(&i2c->TRISE, 6, 0, freq_mhz + 1);
		} else {
		exe()->write_field(&i2c->CCR, I2C_CCR_FS, I2C_CCR_FS_Pos, 1);
		ccr = pclk1 / (3 * scl_hz);
		if (ccr < 1) ccr = 1;
		exe()->write_block(&i2c->CCR, 12, 0, ccr);
		uint32_t trise = ((freq_mhz * 300) / 1000) + 1;
		exe()->write_block(&i2c->TRISE, 6, 0, trise);
	}
	exe()->write_field(&i2c->CR1, I2C_CR1_PE, I2C_CR1_PE_Pos, 1);
}
/**************************** ADC UTILS ****************************/
void adc_set_regular_auto(ADC_TypeDef *adc, ADC_RegularTracker *tracker, uint8_t count, ...)
{
	if (count == 0 || count > 16) return;
	va_list args;
	va_start(args, count);
	tracker->length = count;
	tracker->index  = 0;
	adc->SQR1 &= ~ADC_SQR1_L;
	adc->SQR1 &= ~0x000FFFFFU;
	adc->SQR2 = 0;
	adc->SQR3 = 0;
	exe()->write_field(&adc->SQR1, ADC_SQR1_L, ADC_SQR1_L_Pos, (uint32_t)((count - 1) & 0x0F));
	for (uint8_t i = 0; i < count; ++i) {
		uint8_t ch = (uint8_t)va_arg(args, int);
		tracker->sequence[i] = ch;
		if (ch == 16 || ch == 17) {
			exe()->write_field(&dev()->adc->adc123_common->CCR, ADC_CCR_TSVREFE, ADC_CCR_TSVREFE_Pos, 1);
			} else if (ch == 18) {
			exe()->write_field(&dev()->adc->adc123_common->CCR, ADC_CCR_VBATE, ADC_CCR_VBATE_Pos, 1);
		}
		uint32_t smp = (ch >= 16) ? 7U : 3U;
		if (ch <= 9) {
			exe()->write_block(&adc->SMPR2, 3, (uint8_t)(3 * ch), smp);
			} else {
			exe()->write_block(&adc->SMPR1, 3, (uint8_t)(3 * (ch - 10)), smp);
		}
		uint8_t pos_bit;
		if (i < 6) {
			pos_bit = 5 * i;
			exe()->write_block(&adc->SQR3, 5, pos_bit, ch);
			} else if (i < 12) {
			pos_bit = 5 * (i - 6);
			exe()->write_block(&adc->SQR2, 5, pos_bit, ch);
			} else {
			pos_bit = 5 * (i - 12);
			exe()->write_block(&adc->SQR1, 5, pos_bit, ch);
		}
	}
	va_end(args);
}
void adc_set_injected_auto(ADC_TypeDef *adc, ADC_InjectTracker *tracker, uint8_t count, ...)
{
	if (count == 0 || count > 4) return;
	va_list args;
	va_start(args, count);
	tracker->length = count;
	tracker->index  = 0;
	adc->JSQR = 0;
	exe()->write_block(&adc->JSQR, 2, 20, (uint32_t)((count - 1) & 0x3));
	for (uint8_t i = 0; i < count; ++i) {
		uint8_t ch = (uint8_t)va_arg(args, int);
		tracker->sequence[i] = ch;
		if (ch == 16 || ch == 17) {
			exe()->write_field(&dev()->adc->adc123_common->CCR, ADC_CCR_TSVREFE, ADC_CCR_TSVREFE_Pos, 1);
			} else if (ch == 18) {
			exe()->write_field(&dev()->adc->adc123_common->CCR, ADC_CCR_VBATE, ADC_CCR_VBATE_Pos, 1);
		}
		uint32_t smp = (ch >= 16) ? 7U : 3U;
		if (ch <= 9) {
			exe()->write_block(&adc->SMPR2, 3, (uint8_t)(3 * ch), smp);
			} else {
			exe()->write_block(&adc->SMPR1, 3, (uint8_t)(3 * (ch - 10)), smp);
		}
		uint8_t pos_bit = 5 * (3 - i);
		exe()->write_block(&adc->JSQR, 5, pos_bit, ch);
	}
	va_end(args);
}
/************************** USART UTILS **************************/
void Usart_WordLength(USART_TypeDef* usart, uint8_t wordlength) {
	if(wordlength == 9) usart->CR1 |= (1 << USART_CR1_M_Pos);
	else usart->CR1 &= ~(1 << USART_CR1_M_Pos);
}
void Usart_StopBits(USART_TypeDef* usart, USART_StopBits_t stop)
{
	usart->CR2 &= ~USART_CR2_STOP;
	usart->CR2 |= ((uint32_t)stop << USART_CR2_STOP_Pos);
}
void Usart_SamplingMode(USART_TypeDef* usart, uint8_t samplingmode, uint32_t baudrate) {
	if(samplingmode==8) usart->CR1 |= USART_CR1_OVER8;
	else { usart->CR1 &= ~USART_CR1_OVER8; samplingmode=16; }
	uint32_t pclk = (usart==USART1 || usart==USART6) ? dev()->get->pclk2() : dev()->get->pclk1();
	double usartdiv = (double)pclk / (samplingmode * baudrate);
	uint32_t mantissa = (uint32_t)usartdiv;
	double fractionf = usartdiv - mantissa;
	uint32_t brr = 0;
	if(samplingmode==16) {
		uint32_t fraction = (uint32_t)round(fractionf);
		if(fraction==16){ mantissa++; fraction=0; }
		brr = (mantissa<<4) | (fraction & 0xF);
		} else {
		uint32_t fraction = (uint32_t)round(fractionf);
		if(fraction==8){ mantissa++; fraction=0; }
		brr = (mantissa<<4) | ((fraction & 0x7)<<1);
	}
	usart->BRR = brr;
}
/************************** FPU ENABLE *****************************/
void fpu_enable(void) {
	dev()->core->scb->CPACR |= (0xF << 20);
}

/*** EOF ***/

