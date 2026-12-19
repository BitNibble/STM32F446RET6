/******************************************************************************
 main.c
 Author:   <sergio.salazar.santos@gmail.com>
 License:  GNU General Public License
 Software: STM32CubeIDE
 Hardware: Nucleo-F446RE
 Comment:
 PC 0,1,2      ---> 74HC595
 PB 0...7      ---> LCD 4x20
 PA 5          ---> LED indicator
 PC 13         ---> User button
 PA9 and PA10  ---> USART1
 ******************************************************************************/
#ifndef ARM_MATH_CM4
#define ARM_MATH_CM4
#endif

/*** Library ***/
#include "stm32f446ret6.h"
#include "stm32f446_rcc.h"
#include "stm32f446_rtc.h"
#include "stm32f446_adc1.h"
#include "stm32f446_usart1.h"
#include "stm32f446_tim9to14.h"
#include <arm_math.h>
#include "armfunction.h"
#include "explode.h"
#include "74hc595.h"
#include "armlcd.h"
#include "circbuffer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*** File Variables ***/
static EXPLODE_Handle PINA;
static EXPLODE_Handle PINB;
static EXPLODE_Handle PINC;
static HC595_Handle hc;
static ARMLCD0_Handle lcd;
static circbuff circ1;
static circbuff circ2;

static char buffer1[32];
static char buffer2[32];

static uint8_t choice = 3;
static uint8_t hour = 0;
static uint8_t minute = 0;
static uint8_t second = 0;
static uint8_t ano = 0;
static uint8_t mes = 1;
static uint8_t dia = 1;
static uint32_t value = 0;

volatile uint16_t temperature[128] = { 0 };
volatile uint16_t charcount = 0;

static char received[32] = { 0 };
static int8_t count1 = 0;
static uint8_t count2 = 0;
static uint8_t dir = 0;

static char str[33];

/*** Function Prototypes ***/
static void port_init(void);
static void calendario(void);
static void tim9_update_handler(void);
static void usart1_rxne_handler(void);

/******************************************************************************/
int main(void) {
	rcc()->inic();
	fpu_enable();
	rtc()->inic();

	FUNC_enable();
	port_init();

	PINA = EXPLODE_enable();
	PINB = EXPLODE_enable();
	PINC = EXPLODE_enable();
	circ1 = CIRCBUFF_enable(32, buffer1);
	circ2 = CIRCBUFF_enable(32, buffer2);

	hc = hc595_enable(&dev()->gpio->c->MODER, &dev()->gpio->c->ODR, 2, 1, 0);
	lcd = ARMLCD0_enable(dev()->gpio->b);

	circ1.putstr(&circ1.par, "Welcome\r\n");

	while (1) {
		/* 1. Input Sampling & LCD Refresh */
		PINA.update(&PINA.par, dev()->gpio->a->IDR);
		PINB.update(&PINB.par, dev()->gpio->b->IDR);
		PINC.update(&PINC.par, dev()->gpio->c->IDR);
		lcd.reboot();

		/* 2. User Button & Calendar Menu */
		if (PINC.par.LH & (1U << 13)) {
			circ1.putstr(&circ1.par, "Welcome\r\n");
		}
		calendario();

		/* 3. ADC1 Internal Temperature Average */
		uint32_t tempt = 0;
		for (uint32_t i = 0; i < 32; i += 2) {
			tempt += temperature[i];
		}
		uint32_t valuet = tempt / 16U;
		valuet = (uint32_t) (((float) valuet / 3.1f - 943.0f / 3.1f) + 25.0f);

		lcd.gotoxy(1, 0);
		func()->format_string(str, sizeof(str), "%d %cC", (unsigned int) valuet,
				(char) 0xDF);
		lcd.string_size(str, 6);

		lcd.gotoxy(1, 6);
		func()->format_string(str, sizeof(str), "%d",
				(unsigned int) temperature[3]);
		lcd.string_size(str, 4);

		/* 4. USART1 Circular Buffer TX & LCD RX Display */
		lcd.gotoxy(1, 11);
		lcd.string_size(received, 9);

		if (dev()->usart->usart1->SR & USART_SR_TXE) {
			char tx_ch = circ1.get(&circ1.par);
			if (tx_ch) {
				dev()->usart->usart1->DR = (uint8_t) tx_ch;
			}
		}
	}
}

/******************************************************************************/
static void port_init(void) {
	GPIO_Handle *gp = gpio();

	/* Enable Peripheral Clocks */
	dev()->run->enable_peripheral(GPIOA);
	dev()->run->enable_peripheral(GPIOB);
	dev()->run->enable_peripheral(GPIOC);
	dev()->run->enable_peripheral(USART1);
	dev()->run->enable_peripheral(ADC1);
	dev()->run->enable_peripheral(TIM9);
	dev()->run->enable_peripheral(DMA2);

	/* PA5: Nucleo Green User LED */
	gp->moder(dev()->gpio->a, MODE_OUTPUT, 5);
	gp->pupd(dev()->gpio->a, GPIO_NOPULL, 5);
	gp->ospeed(dev()->gpio->a, GPIO_SPEED_FREQ_VERY_HIGH, 5);

	/* PC13: Nucleo Blue User Button (Active-Low with Pull-Up) */
	gp->moder(dev()->gpio->c, MODE_INPUT, 13);
	gp->pupd(dev()->gpio->c, GPIO_PULLUP, 13);

	/********** USART1 (PA9 = TX, PA10 = RX, AF7, 38400 bps) **********/
	gp->moder(dev()->gpio->a, MODE_AF, 9);
	gp->moder(dev()->gpio->a, MODE_AF, 10);
	gp->af(dev()->gpio->a, 7, 9);
	gp->af(dev()->gpio->a, 7, 10);
	gp->ospeed(dev()->gpio->a, GPIO_SPEED_FREQ_VERY_HIGH, 9);
	gp->ospeed(dev()->gpio->a, GPIO_SPEED_FREQ_VERY_HIGH, 10);
	gp->pupd(dev()->gpio->a, GPIO_PULLUP, 10);

	Usart_WordLength(dev()->usart->usart1, 8);
	Usart_StopBits(dev()->usart->usart1, USART_STOP_1);
	Usart_SamplingMode(dev()->usart->usart1, 16, 38400);

	irq()->uart->usart1->rxne = usart1_rxne_handler;

	SET_BIT(dev()->usart->usart1->CR1,
			USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE | USART_CR1_UE);
	dev()->run->enable_irq(USART1_IRQn);

	/********** TIM9 (74HC595 Shift Register & LED Blink) **********/
	TIM_TypeDef *t9 = dev()->tim->tim9;
	t9->PSC = 300U;
	t9->ARR = 4535U;
	t9->CCR1 = 1400U;
	SET_BIT(t9->CR1, TIM_CR1_ARPE);
	SET_BIT(t9->DIER, TIM_DIER_UIE);

	irq()->timer->tim9->update = tim9_update_handler;
	dev()->run->enable_irq(TIM1_BRK_TIM9_IRQn);
	SET_BIT(t9->CR1, TIM_CR1_CEN);

	/********** ADC1 + DMA2 Stream 0 Circular Scan **********/
	gp->pupd(dev()->gpio->a, GPIO_NOPULL, 0);
	gp->moder(dev()->gpio->a, MODE_ANALOG, 0);

	ADC_TypeDef *adc = dev()->adc->adc1;
	CLEAR_BIT(adc->CR2, ADC_CR2_ADON);

	/* Channel 18 (Internal Temp Sensor on F446) & Channel 0 (PA0) */
	exe()->write_block(&adc->SMPR1, 3, 24, 7U); // SMP18 = 480 cycles
	exe()->write_block(&adc->SMPR2, 3, 0, 7U); // SMP0  = 480 cycles
	exe()->write_block(&adc->SQR1, 4, 20, 1U); // L = 1 (2 conversions)
	exe()->write_block(&adc->SQR3, 5, 0, 18U); // SQ1 = CH18
	exe()->write_block(&adc->SQR3, 5, 5, 0U); // SQ2 = CH0

	SET_BIT(dev()->adc->adc123_common->CCR, ADC_CCR_TSVREFE);
	SET_BIT(adc->CR1, ADC_CR1_SCAN);
	SET_BIT(adc->CR2, ADC_CR2_EOCS | ADC_CR2_DMA | ADC_CR2_DDS | ADC_CR2_CONT);

	/* DMA2 Stream 0 Channel 0: Peripheral-to-Memory Circular (16-bit) */
	DMA_Stream_TypeDef *dma_s0 = dev()->dma->dma2_stream0;
	CLEAR_BIT(dma_s0->CR, DMA_SxCR_EN);
	while (dma_s0->CR & DMA_SxCR_EN)
		;

	dma_s0->PAR = (uint32_t) &adc->DR;
	dma_s0->M0AR = (uint32_t) temperature;
	dma_s0->NDTR = 32U;
	dma_s0->CR = (0U << DMA_SxCR_CHSEL_Pos) | // Channel 0 (ADC1)
			DMA_SxCR_MSIZE_0 |           // 16-bit memory
			DMA_SxCR_PSIZE_0 |           // 16-bit peripheral
			DMA_SxCR_MINC |              // Memory increment
			DMA_SxCR_CIRC;               // Circular mode
	SET_BIT(dma_s0->CR, DMA_SxCR_EN);

	SET_BIT(adc->CR2, ADC_CR2_ADON);
	for (volatile uint16_t d = 1000U; d; d--);
	SET_BIT(adc->CR2, ADC_CR2_SWSTART);
}

/******************************************************************************/
static void tim9_update_handler(void) {
	if (dir) {
		gpio()->clear_pin(dev()->gpio->a, 5);
		hc.byte(&hc.par, (uint8_t) ~(1U << count1--));
		if (count1 < 0)
			dir = 0;
	} else {
		gpio()->set_pin(dev()->gpio->a, 5);
		hc.byte(&hc.par, (uint8_t) ~(1U << count1++));
		if (count1 > 7)
			dir = 1;
	}
	count2++;
}

/******************************************************************************/
static void usart1_rxne_handler(void) {
	charcount++;
	char rx = (char) (dev()->usart->usart1->DR & 0xFFU);
	if (rx) {
		circ2.put(&circ2.par, rx);
		if (rx == '\r') {
			circ2.getstr(&circ2.par, received);
			size_t len = strlen(received);
			if (len > 0) {
				received[len - 1] = '\0';
			}
		}
	}
}

/******************************************************************************/
static void calendario(void) {
	char vecT[8];
	char vecD[8];

	const uint16_t min1 = 0, max1 = 50;
	const uint16_t min2 = 50, max2 = 120;
	const uint16_t min3 = 120, max3 = 500;

	switch (choice) {
	case 1: // Show Time
		lcd.gotoxy(0, 0);
		lcd.string_size("Rel", 4);
		rtc()->tr2vec(vecT);
		lcd.gotoxy(3, 0);
		func()->format_string(str, sizeof(str), "hora: %d%d:%d%d:%d%d", vecT[0],
				vecT[1], vecT[2], vecT[3], vecT[4], vecT[5]);
		lcd.string_size(str, 14);

		value = func()->triggerA(PINC.par.LL, 13, rtc()->get_ss());
		if (value > min1 && value < max1) {
			rtc()->dr2vec(vecD);
			func()->format_string(str, sizeof(str),
					"data: %d%d:%d%d:20%d%d\r\n", vecD[5], vecD[6], vecD[3],
					vecD[4], vecD[0], vecD[1]);
			circ1.putstr(&circ1.par, str);
			lcd.clear();
			choice = 2;
		} else if (value > min2 && value < max2) {
			circ1.putstr(&circ1.par, "acertar hora\r\n");
			lcd.clear();
			choice = 4;
		} else if (value > min3 && value < max3) {
			circ1.putstr(&circ1.par, "Calendario\r\n");
			lcd.clear();
			choice = 3;
		}
		break;

	case 2: // Show Date
		lcd.gotoxy(0, 0);
		lcd.string_size("Dat", 4);
		rtc()->dr2vec(vecD);
		lcd.gotoxy(3, 0);
		func()->format_string(str, sizeof(str), "data: %d%d:%d%d:20%d%d",
				vecD[5], vecD[6], vecD[3], vecD[4], vecD[0], vecD[1]);
		lcd.string_size(str, 16);

		value = func()->triggerA(PINC.par.LL, 13, rtc()->get_ss());
		if (value > min1 && value < max1) {
			rtc()->tr2vec(vecT);
			func()->format_string(str, sizeof(str), "hora: %d%d:%d%d:%d%d\r\n",
					vecT[0], vecT[1], vecT[2], vecT[3], vecT[4], vecT[5]);
			circ1.putstr(&circ1.par, str);
			lcd.clear();
			choice = 1;
		} else if (value > min2 && value < max2) {
			circ1.putstr(&circ1.par, "acertar ano\r\n");
			lcd.clear();
			choice = 7;
		} else if (value > min3 && value < max3) {
			circ1.putstr(&circ1.par, "Calendario\r\n");
			lcd.clear();
			choice = 3;
		}
		break;

	case 3: // Combined View
		lcd.gotoxy(0, 0);
		lcd.string_size("Cal", 4);

		rtc()->dr2vec(vecD);
		lcd.gotoxy(2, 0);
		func()->format_string(str, sizeof(str), "data: %d%d:%d%d:20%d%d",
				vecD[5], vecD[6], vecD[3], vecD[4], vecD[0], vecD[1]);
		lcd.string_size(str, 16);

		rtc()->tr2vec(vecT);
		lcd.gotoxy(3, 0);
		func()->format_string(str, sizeof(str), "hora: %d%d:%d%d:%d%d", vecT[0],
				vecT[1], vecT[2], vecT[3], vecT[4], vecT[5]);
		lcd.string_size(str, 14);
		value = func()->triggerA(PINC.par.LL, 13, rtc()->get_ss());
		if (value > min3 && value < max3) {
			circ1.putstr(&circ1.par, "Relogio\r\n");
			lcd.clear();
			choice = 1;
		}
		break;
	case 4: // Set Hour
		lcd.gotoxy(0, 0);
		lcd.string_size("Hr", 4);
		value = func()->triggerA(PINC.par.LL, 13, rtc()->get_ss());
		if (value > min1 && value < max1) {
			hour = (hour >= 23) ? 0 : hour + 1;
			lcd.gotoxy(2, 0);
			func()->format_string(str, sizeof(str), "hora: %d", hour);
			lcd.string_size(str, 8);
		} else if (value > min2 && value < max2) {
			circ1.putstr(&circ1.par, "acertar minutos\r\n");
			lcd.clear();
			choice = 5;
		} else if (value > min3) {
			circ1.putstr(&circ1.par, "Relogio\r\n");
			rtc()->set_hour(hour);
			lcd.clear();
			choice = 1;
		}
		break;
	case 5: // Set Minute
		lcd.gotoxy(0, 0);
		lcd.string_size("Min", 4);
		value = func()->triggerA(PINC.par.LL, 13, rtc()->get_ss());
		if (value > min1 && value < max1) {
			minute = (minute >= 59) ? 0 : minute + 1;
			lcd.gotoxy(2, 0);
			func()->format_string(str, sizeof(str), "minuto: %d", minute);
			lcd.string_size(str, 10);
		} else if (value > min2 && value < max2) {
			circ1.putstr(&circ1.par, "acertar segundos\r\n");
			lcd.clear();
			choice = 6;
		} else if (value > min3) {
			circ1.putstr(&circ1.par, "Relogio\r\n");
			rtc()->set_minute(minute);
			lcd.clear();
			choice = 1;
		}
		break;
	case 6: // Set Second
		lcd.gotoxy(0, 0);
		lcd.string_size("Seg", 4);
		value = func()->triggerA(PINC.par.LL, 13, rtc()->get_ss());
		if (value > min1 && value < max1) {
			second = (second >= 59) ? 0 : second + 1;
			lcd.gotoxy(2, 0);
			func()->format_string(str, sizeof(str), "segundo: %d", second);
			lcd.string_size(str, 11);
		} else if (value > min2 && value < max2) {
			circ1.putstr(&circ1.par, "Relogio\r\n");
			lcd.clear();
			choice = 1;
		} else if (value > min3) {
			circ1.putstr(&circ1.par, "Relogio\r\n");
			rtc()->set_second(second);
			lcd.clear();
			choice = 1;
		}
		break;
	case 7: // Set Year
		lcd.gotoxy(0, 0);
		lcd.string_size("Ano", 4);
		value = func()->triggerA(PINC.par.LL, 13, rtc()->get_ss());
		if (value > min1 && value < max1) {
			ano = (ano >= 99) ? 0 : ano + 1;
			lcd.gotoxy(2, 0);
			func()->format_string(str, sizeof(str), "Ano: %d", ano);
			lcd.string_size(str, 7);
		} else if (value > min2 && value < max2) {
			circ1.putstr(&circ1.par, "acertar mes\r\n");
			lcd.clear();
			choice = 8;
		} else if (value > min3) {
			circ1.putstr(&circ1.par, "Data\r\n");
			rtc()->set_year(ano);
			lcd.clear();
			choice = 2;
		}
		break;
	case 8: // Set Month
		lcd.gotoxy(0, 0);
		lcd.string_size("Mes", 4);
		value = func()->triggerA(PINC.par.LL, 13, rtc()->get_ss());
		if (value > min1 && value < max1) {
			mes = (mes >= 12) ? 1 : mes + 1;
			lcd.gotoxy(2, 0);
			func()->format_string(str, sizeof(str), "mes: %d", mes);
			lcd.string_size(str, 7);
		} else if (value > min2 && value < max2) {
			circ1.putstr(&circ1.par, "acertar dia\r\n");
			lcd.clear();
			choice = 9;
		} else if (value > min3) {
			circ1.putstr(&circ1.par, "Data\r\n");
			rtc()->set_month(mes);
			lcd.clear();
			choice = 2;
		}
		break;
	case 9: // Set Day
		lcd.gotoxy(0, 0);
		lcd.string_size("Dia", 4);
		value = func()->triggerA(PINC.par.LL, 13, rtc()->get_ss());
		if (value > min1 && value < max1) {
			dia = (dia >= 31) ? 1 : dia + 1;
			lcd.gotoxy(2, 0);
			func()->format_string(str, sizeof(str), "dia: %d", dia);
			lcd.string_size(str, 7);
		} else if (value > min2 && value < max2) {
			circ1.putstr(&circ1.par, "Data\r\n");
			lcd.clear();
			choice = 2;
		} else if (value > min3) {
			circ1.putstr(&circ1.par, "Data\r\n");
			rtc()->set_day(dia);
			lcd.clear();
			choice = 2;
		}
		break;
	default:
		break;
	}
}

/*** EOF ***/

