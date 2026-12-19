/**********************************************************************
stm32f446_hw.h
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: STM32F446RET6
**********************************************************************/
#ifndef STM32F446_HW_H
#define STM32F446_HW_H

#include <stm32f4xx.h>

#define ZERO 0
#define ONE 1UL
#define TWO 2UL
#define NIBBLE_BITS 4UL
#define BYTE_BITS 8UL
#define DBYTE_BITS 16UL
#define WORD_BITS 32UL
#define DWORD_BITS 64UL

typedef union{
	struct UN8bit{
		uint8_t bit0:1;
		uint8_t bit1:1;
		uint8_t bit2:1;
		uint8_t bit3:1;
		uint8_t bit4:1;
		uint8_t bit5:1;
		uint8_t bit6:1;
		uint8_t bit7:1;
	}par;
	uint8_t var;
}U_byte;

typedef union{
	struct UN16bit{
		uint8_t l;
		uint8_t h;
	}par;
	uint16_t var;
}U_dbyte;

typedef union{
	struct UN32bit{
		uint16_t l;
		uint16_t h;
	}par;
	uint32_t var;
}U_word;

typedef union{
	struct UN64bit{
		uint32_t l;
		uint32_t h;
	}par;
	uint64_t var;
}U_dword;

/*** DEV PERIPHERAL BLOCKS ***/
typedef const struct {
	NVIC_Type*      nvic;
	SCB_Type*       scb;
	SCnSCB_Type*    scnscb;
	SysTick_Type*   systick;
	DWT_Type*       dwt;
	ITM_Type*       itm;
	TPI_Type*       tpi;
	MPU_Type*       mpu;
	FPU_Type*       fpu;
	CoreDebug_Type* coredebug;
	RCC_TypeDef*    rcc;
	FLASH_TypeDef*  flash;
	PWR_TypeDef*    pwr;
	SYSCFG_TypeDef* syscfg;
	EXTI_TypeDef*   exti;
	CRC_TypeDef*    crc;
	IWDG_TypeDef*   iwdg;
	WWDG_TypeDef*   wwdg;
	DBGMCU_TypeDef* dbgmcu;
	RTC_TypeDef*    rtc;
} DEV_core;

typedef const struct {
	GPIO_TypeDef* a;
	GPIO_TypeDef* b;
	GPIO_TypeDef* c;
	GPIO_TypeDef* d;
	GPIO_TypeDef* e;
	GPIO_TypeDef* f;
	GPIO_TypeDef* g;
	GPIO_TypeDef* h;
} DEV_gpio;

typedef const struct {
	DMA_TypeDef*        dma1;
	DMA_Stream_TypeDef* dma1_stream0;
	DMA_Stream_TypeDef* dma1_stream1;
	DMA_Stream_TypeDef* dma1_stream2;
	DMA_Stream_TypeDef* dma1_stream3;
	DMA_Stream_TypeDef* dma1_stream4;
	DMA_Stream_TypeDef* dma1_stream5;
	DMA_Stream_TypeDef* dma1_stream6;
	DMA_Stream_TypeDef* dma1_stream7;

	DMA_TypeDef*        dma2;
	DMA_Stream_TypeDef* dma2_stream0;
	DMA_Stream_TypeDef* dma2_stream1;
	DMA_Stream_TypeDef* dma2_stream2;
	DMA_Stream_TypeDef* dma2_stream3;
	DMA_Stream_TypeDef* dma2_stream4;
	DMA_Stream_TypeDef* dma2_stream5;
	DMA_Stream_TypeDef* dma2_stream6;
	DMA_Stream_TypeDef* dma2_stream7;
} DEV_dma;

typedef const struct {
	/* Advanced */
	TIM_TypeDef* tim1;
	TIM_TypeDef* tim8;
	/* General Purpose */
	TIM_TypeDef* tim2;
	TIM_TypeDef* tim3;
	TIM_TypeDef* tim4;
	TIM_TypeDef* tim5;
	/* Basic */
	TIM_TypeDef* tim6;
	TIM_TypeDef* tim7;
	/* Lite */
	TIM_TypeDef* tim9;
	TIM_TypeDef* tim10;
	TIM_TypeDef* tim11;
	TIM_TypeDef* tim12;
	TIM_TypeDef* tim13;
	TIM_TypeDef* tim14;
} DEV_tim;

typedef const struct {
	USART_TypeDef* usart1;
	USART_TypeDef* usart2;
	USART_TypeDef* usart3;
	USART_TypeDef* uart4;
	USART_TypeDef* uart5;
	USART_TypeDef* usart6;
} DEV_usart;

typedef const struct {
	SPI_TypeDef* spi1;
	SPI_TypeDef* spi2;
	SPI_TypeDef* spi3;
	SPI_TypeDef* spi4;
//	SPI_TypeDef* i2s2ext;
//	SPI_TypeDef* i2s3ext;
} DEV_spi;

typedef const struct {
	I2C_TypeDef*    i2c1;
	I2C_TypeDef*    i2c2;
	I2C_TypeDef*    i2c3;
	FMPI2C_TypeDef* fmpi2c1;
} DEV_i2c;

typedef const struct {
	ADC_TypeDef*        adc1;
	ADC_TypeDef*        adc2;
	ADC_TypeDef*        adc3;
	ADC_Common_TypeDef* adc123_common;
} DEV_adc;

typedef const struct {
	DAC_TypeDef* dac;
} DEV_dac;

typedef const struct {
	CAN_TypeDef*                can1;
	CAN_TypeDef*                can2;
	SDIO_TypeDef*               sdio;
	FMC_Bank1_TypeDef*          fmc_bank1;
	QUADSPI_TypeDef*            qspi;
	SAI_TypeDef*                sai1;
	SAI_TypeDef*                sai2;
	SPDIFRX_TypeDef*            spdifrx;
	CEC_TypeDef*                cec;
	USB_OTG_GlobalTypeDef*      usb_otg_global;
	USB_OTG_DeviceTypeDef*      usb_otg_device;
	USB_OTG_INEndpointTypeDef*  usb_otg_inendpoint;
	USB_OTG_OUTEndpointTypeDef* usb_otg_outendpoint;
	USB_OTG_HostTypeDef*        usb_otg_host;
	USB_OTG_HostChannelTypeDef* usb_otg_hostchannel;
} DEV_ext;

#endif
/*** EOF ***/

