/******************************************************************************
stm32f446_irq.h
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: STM32F446RE
*******************************************************************************/
#ifndef STM32F446_IRQ_H
#define STM32F446_IRQ_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
	#endif

	/*-------------------------------------------------------------
	CALLBACK
	-------------------------------------------------------------*/

	typedef void (*callback_t)(void);

	/*-------------------------------------------------------------
	TIM (TIM1 - TIM14)
	-------------------------------------------------------------*/

	typedef struct
	{
		callback_t update;
		callback_t cc1;
		callback_t cc2;
		callback_t cc3;
		callback_t cc4;
		callback_t trigger;
		callback_t break_event;
		callback_t commutation;

	} irq_tim_adv_event_t;

	typedef struct
	{
		callback_t update;
		callback_t cc1;
		callback_t cc2;
		callback_t cc3;
		callback_t cc4;
		callback_t trigger;

	} irq_tim_gp_event_t;

	typedef struct
	{
		callback_t update;

	} irq_tim_basic_event_t;

	typedef struct
	{
		callback_t update;
		callback_t cc1;
		callback_t cc2;
		callback_t trigger;

	} irq_tim_2ch_event_t;

	typedef struct
	{
		callback_t update;
		callback_t cc1;

	} irq_tim_1ch_event_t;

	typedef struct
	{
		irq_tim_adv_event_t   *tim1;
		irq_tim_gp_event_t    *tim2;
		irq_tim_gp_event_t    *tim3;
		irq_tim_gp_event_t    *tim4;
		irq_tim_gp_event_t    *tim5;
		irq_tim_basic_event_t *tim6;
		irq_tim_basic_event_t *tim7;
		irq_tim_adv_event_t   *tim8;
		irq_tim_2ch_event_t   *tim9;
		irq_tim_1ch_event_t   *tim10;
		irq_tim_1ch_event_t   *tim11;
		irq_tim_2ch_event_t   *tim12;
		irq_tim_1ch_event_t   *tim13;
		irq_tim_1ch_event_t   *tim14;

	} irq_tim_t;

	/* TIM1 */
	void tim1_u_callback(void);
	void tim1_cc1_callback(void);
	void tim1_cc2_callback(void);
	void tim1_cc3_callback(void);
	void tim1_cc4_callback(void);
	void tim1_trg_callback(void);
	void tim1_brk_callback(void);
	void tim1_com_callback(void);

	/* TIM2–TIM5 */
	void tim2_u_callback(void);
	void tim2_cc1_callback(void);
	void tim2_cc2_callback(void);
	void tim2_cc3_callback(void);
	void tim2_cc4_callback(void);
	void tim2_trg_callback(void);

	void tim3_u_callback(void);
	void tim3_cc1_callback(void);
	void tim3_cc2_callback(void);
	void tim3_cc3_callback(void);
	void tim3_cc4_callback(void);
	void tim3_trg_callback(void);

	void tim4_u_callback(void);
	void tim4_cc1_callback(void);
	void tim4_cc2_callback(void);
	void tim4_cc3_callback(void);
	void tim4_cc4_callback(void);
	void tim4_trg_callback(void);

	void tim5_u_callback(void);
	void tim5_cc1_callback(void);
	void tim5_cc2_callback(void);
	void tim5_cc3_callback(void);
	void tim5_cc4_callback(void);
	void tim5_trg_callback(void);

	/* TIM6–TIM7 */
	void tim6_u_callback(void);
	void tim7_u_callback(void);

	/* TIM8 */
	void tim8_u_callback(void);
	void tim8_cc1_callback(void);
	void tim8_cc2_callback(void);
	void tim8_cc3_callback(void);
	void tim8_cc4_callback(void);
	void tim8_trg_callback(void);
	void tim8_brk_callback(void);
	void tim8_com_callback(void);

	/* TIM9–TIM14 */
	void tim9_u_callback(void);
	void tim9_cc1_callback(void);
	void tim9_cc2_callback(void);
	void tim9_trg_callback(void);

	void tim10_u_callback(void);
	void tim10_cc1_callback(void);

	void tim11_u_callback(void);
	void tim11_cc1_callback(void);

	void tim12_u_callback(void);
	void tim12_cc1_callback(void);
	void tim12_cc2_callback(void);
	void tim12_trg_callback(void);

	void tim13_u_callback(void);
	void tim13_cc1_callback(void);

	void tim14_u_callback(void);
	void tim14_cc1_callback(void);

	/*-------------------------------------------------------------
	USART / UART (USART1..3, UART4..5, USART6)
	-------------------------------------------------------------*/

	typedef struct
	{
		callback_t rxne;
		callback_t txe;
		callback_t tc;
		callback_t idle;

		callback_t ore;
		callback_t ne;
		callback_t fe;
		callback_t pe;

		callback_t cts;
		callback_t lbd;

	} irq_usart_event_t;

	typedef struct
	{
		irq_usart_event_t *usart1;
		irq_usart_event_t *usart2;
		irq_usart_event_t *usart3;
		irq_usart_event_t *uart4;
		irq_usart_event_t *uart5;
		irq_usart_event_t *usart6;

	} irq_uart_t;

	/* USART1 */
	void usart1_pe_callback(void);
	void usart1_fe_callback(void);
	void usart1_ne_callback(void);
	void usart1_ore_callback(void);
	void usart1_idle_callback(void);
	void usart1_rxne_callback(void);
	void usart1_txe_callback(void);
	void usart1_tc_callback(void);
	void usart1_cts_callback(void);
	void usart1_lbd_callback(void);

	/* USART2 */
	void usart2_pe_callback(void);
	void usart2_fe_callback(void);
	void usart2_ne_callback(void);
	void usart2_ore_callback(void);
	void usart2_idle_callback(void);
	void usart2_rxne_callback(void);
	void usart2_txe_callback(void);
	void usart2_tc_callback(void);
	void usart2_cts_callback(void);
	void usart2_lbd_callback(void);

	/* USART3 */
	void usart3_pe_callback(void);
	void usart3_fe_callback(void);
	void usart3_ne_callback(void);
	void usart3_ore_callback(void);
	void usart3_idle_callback(void);
	void usart3_rxne_callback(void);
	void usart3_txe_callback(void);
	void usart3_tc_callback(void);
	void usart3_cts_callback(void);
	void usart3_lbd_callback(void);

	/* UART4 */
	void uart4_pe_callback(void);
	void uart4_fe_callback(void);
	void uart4_ne_callback(void);
	void uart4_ore_callback(void);
	void uart4_idle_callback(void);
	void uart4_rxne_callback(void);
	void uart4_txe_callback(void);
	void uart4_tc_callback(void);
	void uart4_cts_callback(void);
	void uart4_lbd_callback(void);

	/* UART5 */
	void uart5_pe_callback(void);
	void uart5_fe_callback(void);
	void uart5_ne_callback(void);
	void uart5_ore_callback(void);
	void uart5_idle_callback(void);
	void uart5_rxne_callback(void);
	void uart5_txe_callback(void);
	void uart5_tc_callback(void);
	void uart5_cts_callback(void);
	void uart5_lbd_callback(void);

	/* USART6 */
	void usart6_pe_callback(void);
	void usart6_fe_callback(void);
	void usart6_ne_callback(void);
	void usart6_ore_callback(void);
	void usart6_idle_callback(void);
	void usart6_rxne_callback(void);
	void usart6_txe_callback(void);
	void usart6_tc_callback(void);
	void usart6_cts_callback(void);
	void usart6_lbd_callback(void);

	/*-------------------------------------------------------------
	I2C (I2C1 - I2C3)
	-------------------------------------------------------------*/

	typedef struct
	{
		callback_t sb;
		callback_t addr;
		callback_t add10;
		callback_t stopf;
		callback_t btf;
		callback_t rxne;
		callback_t txe;

		callback_t berr;
		callback_t arlo;
		callback_t af;
		callback_t ovr;
		callback_t pecerr;
		callback_t timeout;
		callback_t smbalert;

	} irq_i2c_event_t;

	typedef struct
	{
		irq_i2c_event_t *i2c1;
		irq_i2c_event_t *i2c2;
		irq_i2c_event_t *i2c3;

	} irq_i2c_t;

	/* I2C1 */
	void i2c1_sb_callback(void);
	void i2c1_addr_callback(void);
	void i2c1_add10_callback(void);
	void i2c1_stopf_callback(void);
	void i2c1_btf_callback(void);
	void i2c1_rxne_callback(void);
	void i2c1_txe_callback(void);
	void i2c1_berr_callback(void);
	void i2c1_arlo_callback(void);
	void i2c1_af_callback(void);
	void i2c1_ovr_callback(void);
	void i2c1_pecerr_callback(void);
	void i2c1_timeout_callback(void);
	void i2c1_smbalert_callback(void);

	/* I2C2 */
	void i2c2_sb_callback(void);
	void i2c2_addr_callback(void);
	void i2c2_add10_callback(void);
	void i2c2_stopf_callback(void);
	void i2c2_btf_callback(void);
	void i2c2_rxne_callback(void);
	void i2c2_txe_callback(void);
	void i2c2_berr_callback(void);
	void i2c2_arlo_callback(void);
	void i2c2_af_callback(void);
	void i2c2_ovr_callback(void);
	void i2c2_pecerr_callback(void);
	void i2c2_timeout_callback(void);
	void i2c2_smbalert_callback(void);

	/* I2C3 */
	void i2c3_sb_callback(void);
	void i2c3_addr_callback(void);
	void i2c3_add10_callback(void);
	void i2c3_stopf_callback(void);
	void i2c3_btf_callback(void);
	void i2c3_rxne_callback(void);
	void i2c3_txe_callback(void);
	void i2c3_berr_callback(void);
	void i2c3_arlo_callback(void);
	void i2c3_af_callback(void);
	void i2c3_ovr_callback(void);
	void i2c3_pecerr_callback(void);
	void i2c3_timeout_callback(void);
	void i2c3_smbalert_callback(void);

	/*-------------------------------------------------------------
	SPI (SPI1 - SPI4)
	-------------------------------------------------------------*/

	typedef struct
	{
		callback_t rxne;
		callback_t txe;

		callback_t ovr;
		callback_t modf;
		callback_t crcerr;
		callback_t fre;

	} irq_spi_event_t;

	typedef struct
	{
		irq_spi_event_t *spi1;
		irq_spi_event_t *spi2;
		irq_spi_event_t *spi3;
		irq_spi_event_t *spi4;

	} irq_spi_t;

	/* SPI1 */
	void spi1_rxne_callback(void);
	void spi1_txe_callback(void);
	void spi1_ovr_callback(void);
	void spi1_modf_callback(void);
	void spi1_crcerr_callback(void);
	void spi1_fre_callback(void);

	/* SPI2 */
	void spi2_rxne_callback(void);
	void spi2_txe_callback(void);
	void spi2_ovr_callback(void);
	void spi2_modf_callback(void);
	void spi2_crcerr_callback(void);
	void spi2_fre_callback(void);

	/* SPI3 */
	void spi3_rxne_callback(void);
	void spi3_txe_callback(void);
	void spi3_ovr_callback(void);
	void spi3_modf_callback(void);
	void spi3_crcerr_callback(void);
	void spi3_fre_callback(void);

	/* SPI4 */
	void spi4_rxne_callback(void);
	void spi4_txe_callback(void);
	void spi4_ovr_callback(void);
	void spi4_modf_callback(void);
	void spi4_crcerr_callback(void);
	void spi4_fre_callback(void);

	/*-------------------------------------------------------------
	DMA (Streams 0..7)
	-------------------------------------------------------------*/

	typedef struct
	{
		callback_t tc;
		callback_t ht;
		callback_t te;
		callback_t dme;
		callback_t fe;

	} irq_dma_stream_t;

	typedef struct
	{
		irq_dma_stream_t *stream0;
		irq_dma_stream_t *stream1;
		irq_dma_stream_t *stream2;
		irq_dma_stream_t *stream3;
		irq_dma_stream_t *stream4;
		irq_dma_stream_t *stream5;
		irq_dma_stream_t *stream6;
		irq_dma_stream_t *stream7;
	} irq_dma_controller_t;
	typedef struct
	{
		irq_dma_controller_t *dma1;
		irq_dma_controller_t *dma2;
	} irq_dma_t;
	/* DMA1 Streams 0..7 */
	void dma1_stream0_tc_callback(void);
	void dma1_stream0_ht_callback(void);
	void dma1_stream0_te_callback(void);
	void dma1_stream0_dme_callback(void);
	void dma1_stream0_fe_callback(void);
	void dma1_stream1_tc_callback(void);
	void dma1_stream1_ht_callback(void);
	void dma1_stream1_te_callback(void);
	void dma1_stream1_dme_callback(void);
	void dma1_stream1_fe_callback(void);
	void dma1_stream2_tc_callback(void);
	void dma1_stream2_ht_callback(void);
	void dma1_stream2_te_callback(void);
	void dma1_stream2_dme_callback(void);
	void dma1_stream2_fe_callback(void);
	void dma1_stream3_tc_callback(void);
	void dma1_stream3_ht_callback(void);
	void dma1_stream3_te_callback(void);
	void dma1_stream3_dme_callback(void);
	void dma1_stream3_fe_callback(void);
	void dma1_stream4_tc_callback(void);
	void dma1_stream4_ht_callback(void);
	void dma1_stream4_te_callback(void);
	void dma1_stream4_dme_callback(void);
	void dma1_stream4_fe_callback(void);
	void dma1_stream5_tc_callback(void);
	void dma1_stream5_ht_callback(void);
	void dma1_stream5_te_callback(void);
	void dma1_stream5_dme_callback(void);
	void dma1_stream5_fe_callback(void);
	void dma1_stream6_tc_callback(void);
	void dma1_stream6_ht_callback(void);
	void dma1_stream6_te_callback(void);
	void dma1_stream6_dme_callback(void);
	void dma1_stream6_fe_callback(void);
	void dma1_stream7_tc_callback(void);
	void dma1_stream7_ht_callback(void);
	void dma1_stream7_te_callback(void);
	void dma1_stream7_dme_callback(void);
	void dma1_stream7_fe_callback(void);
	/* DMA2 Streams 0..7 */
	void dma2_stream0_tc_callback(void);
	void dma2_stream0_ht_callback(void);
	void dma2_stream0_te_callback(void);
	void dma2_stream0_dme_callback(void);
	void dma2_stream0_fe_callback(void);
	void dma2_stream1_tc_callback(void);
	void dma2_stream1_ht_callback(void);
	void dma2_stream1_te_callback(void);
	void dma2_stream1_dme_callback(void);
	void dma2_stream1_fe_callback(void);
	void dma2_stream2_tc_callback(void);
	void dma2_stream2_ht_callback(void);
	void dma2_stream2_te_callback(void);
	void dma2_stream2_dme_callback(void);
	void dma2_stream2_fe_callback(void);
	void dma2_stream3_tc_callback(void);
	void dma2_stream3_ht_callback(void);
	void dma2_stream3_te_callback(void);
	void dma2_stream3_dme_callback(void);
	void dma2_stream3_fe_callback(void);
	void dma2_stream4_tc_callback(void);
	void dma2_stream4_ht_callback(void);
	void dma2_stream4_te_callback(void);
	void dma2_stream4_dme_callback(void);
	void dma2_stream4_fe_callback(void);
	void dma2_stream5_tc_callback(void);
	void dma2_stream5_ht_callback(void);
	void dma2_stream5_te_callback(void);
	void dma2_stream5_dme_callback(void);
	void dma2_stream5_fe_callback(void);
	void dma2_stream6_tc_callback(void);
	void dma2_stream6_ht_callback(void);
	void dma2_stream6_te_callback(void);
	void dma2_stream6_dme_callback(void);
	void dma2_stream6_fe_callback(void);
	void dma2_stream7_tc_callback(void);
	void dma2_stream7_ht_callback(void);
	void dma2_stream7_te_callback(void);
	void dma2_stream7_dme_callback(void);
	void dma2_stream7_fe_callback(void);
	/*-------------------------------------------------------------
	ADC (ADC1, ADC2, ADC3)
	-------------------------------------------------------------*/
	typedef struct
	{
		callback_t eoc;
		callback_t jeoc;
		callback_t awd;
		callback_t overrun;
	} irq_adc_event_t;
	typedef struct
	{
		irq_adc_event_t *adc1;
		irq_adc_event_t *adc2;
		irq_adc_event_t *adc3;
	} irq_adc_t;
	void adc1_eoc_callback(void);
	void adc1_jeoc_callback(void);
	void adc1_awd_callback(void);
	void adc1_overrun_callback(void);
	void adc2_eoc_callback(void);
	void adc2_jeoc_callback(void);
	void adc2_awd_callback(void);
	void adc2_overrun_callback(void);
	void adc3_eoc_callback(void);
	void adc3_jeoc_callback(void);
	void adc3_awd_callback(void);
	void adc3_overrun_callback(void);
	/*-------------------------------------------------------------
	DAC (DAC1, DAC2 Underrun)
	-------------------------------------------------------------*/
	typedef struct
	{
		callback_t dmaudr1;
		callback_t dmaudr2;
	} irq_dac_t;
	void dac1_dmaudr_callback(void);
	void dac2_dmaudr_callback(void);
	/*-------------------------------------------------------------
	CAN (CAN1, CAN2)
	-------------------------------------------------------------*/
	typedef struct
	{
		callback_t tx;
		callback_t rx0;
		callback_t rx1;
		callback_t sce;
	} irq_can_event_t;
	typedef struct
	{
		irq_can_event_t *can1;
		irq_can_event_t *can2;
	} irq_can_t;
	void can1_tx_callback(void);
	void can1_rx0_callback(void);
	void can1_rx1_callback(void);
	void can1_sce_callback(void);
	void can2_tx_callback(void);
	void can2_rx0_callback(void);
	void can2_rx1_callback(void);
	void can2_sce_callback(void);
	/*-------------------------------------------------------------
	EXTI
	-------------------------------------------------------------*/
	typedef struct
	{
		callback_t line0;
		callback_t line1;
		callback_t line2;
		callback_t line3;
		callback_t line4;
		callback_t line5_9;
		callback_t line10_15;
	} irq_exti_t;
	void exti_line0_callback(void);
	void exti_line1_callback(void);
	void exti_line2_callback(void);
	void exti_line3_callback(void);
	void exti_line4_callback(void);
	void exti_line5_9_callback(void);
	void exti_line10_15_callback(void);
	/*-------------------------------------------------------------
	RTC
	-------------------------------------------------------------*/
	typedef struct
	{
		callback_t AlarmA;
		callback_t AlarmB;
		callback_t WakeUp;
		callback_t TimeStamp;
		callback_t Tamper;
	} irq_rtc_t;
	void rtc_alarma_callback(void);
	void rtc_alarmb_callback(void);
	void rtc_wakeup_callback(void);
	void rtc_timestamp_callback(void);
	void rtc_tamper_callback(void);
	/*-------------------------------------------------------------
	ROOT
	-------------------------------------------------------------*/
	typedef struct
	{
		irq_tim_t  *timer;
		irq_uart_t *uart;
		irq_i2c_t  *i2c;
		irq_spi_t  *spi;
		irq_dma_t  *dma;
		irq_adc_t  *adc;
		irq_dac_t  *dac;
		irq_can_t  *can;
		irq_exti_t *exti;
		irq_rtc_t  *rtc;
	} IRQ_Handle;
	IRQ_Handle *irq(void);
	#ifdef __cplusplus
}
#endif

#endif
/*** EOF ***/

