/******************************************************************************
stm32f446_irq.c
Author:   <sergio.salazar.santos@gmail.com>
License:  GNU General Public License
Hardware: STM32F446RE
*******************************************************************************/
#include "stm32f446_irq.h"
#include <stm32f4xx.h>

/*-------------------------------------------------------------
INSTANCES & WEAK CALLBACKS
-------------------------------------------------------------*/

static irq_tim_adv_event_t   tim1  = {0};
static irq_tim_gp_event_t    tim2  = {0};
static irq_tim_gp_event_t    tim3  = {0};
static irq_tim_gp_event_t    tim4  = {0};
static irq_tim_gp_event_t    tim5  = {0};
static irq_tim_basic_event_t tim6  = {0};
static irq_tim_basic_event_t tim7  = {0};
static irq_tim_adv_event_t   tim8  = {0};
static irq_tim_2ch_event_t   tim9  = {0};
static irq_tim_1ch_event_t   tim10 = {0};
static irq_tim_1ch_event_t   tim11 = {0};
static irq_tim_2ch_event_t   tim12 = {0};
static irq_tim_1ch_event_t   tim13 = {0};
static irq_tim_1ch_event_t   tim14 = {0};

static irq_tim_t tim =
{
	&tim1, &tim2, &tim3, &tim4, &tim5, &tim6, &tim7,
	&tim8, &tim9, &tim10, &tim11, &tim12, &tim13, &tim14
};

__attribute__((weak)) void tim1_u_callback(void)   {}
__attribute__((weak)) void tim1_cc1_callback(void) {}
__attribute__((weak)) void tim1_cc2_callback(void) {}
__attribute__((weak)) void tim1_cc3_callback(void) {}
__attribute__((weak)) void tim1_cc4_callback(void) {}
__attribute__((weak)) void tim1_trg_callback(void) {}
__attribute__((weak)) void tim1_brk_callback(void) {}
__attribute__((weak)) void tim1_com_callback(void) {}

__attribute__((weak)) void tim2_u_callback(void)   {}
__attribute__((weak)) void tim2_cc1_callback(void) {}
__attribute__((weak)) void tim2_cc2_callback(void) {}
__attribute__((weak)) void tim2_cc3_callback(void) {}
__attribute__((weak)) void tim2_cc4_callback(void) {}
__attribute__((weak)) void tim2_trg_callback(void) {}

__attribute__((weak)) void tim3_u_callback(void)   {}
__attribute__((weak)) void tim3_cc1_callback(void) {}
__attribute__((weak)) void tim3_cc2_callback(void) {}
__attribute__((weak)) void tim3_cc3_callback(void) {}
__attribute__((weak)) void tim3_cc4_callback(void) {}
__attribute__((weak)) void tim3_trg_callback(void) {}

__attribute__((weak)) void tim4_u_callback(void)   {}
__attribute__((weak)) void tim4_cc1_callback(void) {}
__attribute__((weak)) void tim4_cc2_callback(void) {}
__attribute__((weak)) void tim4_cc3_callback(void) {}
__attribute__((weak)) void tim4_cc4_callback(void) {}
__attribute__((weak)) void tim4_trg_callback(void) {}

__attribute__((weak)) void tim5_u_callback(void)   {}
__attribute__((weak)) void tim5_cc1_callback(void) {}
__attribute__((weak)) void tim5_cc2_callback(void) {}
__attribute__((weak)) void tim5_cc3_callback(void) {}
__attribute__((weak)) void tim5_cc4_callback(void) {}
__attribute__((weak)) void tim5_trg_callback(void) {}

__attribute__((weak)) void tim6_u_callback(void)   {}
__attribute__((weak)) void tim7_u_callback(void)   {}

__attribute__((weak)) void tim8_u_callback(void)   {}
__attribute__((weak)) void tim8_cc1_callback(void) {}
__attribute__((weak)) void tim8_cc2_callback(void) {}
__attribute__((weak)) void tim8_cc3_callback(void) {}
__attribute__((weak)) void tim8_cc4_callback(void) {}
__attribute__((weak)) void tim8_trg_callback(void) {}
__attribute__((weak)) void tim8_brk_callback(void) {}
__attribute__((weak)) void tim8_com_callback(void) {}

__attribute__((weak)) void tim9_u_callback(void)   {}
__attribute__((weak)) void tim9_cc1_callback(void) {}
__attribute__((weak)) void tim9_cc2_callback(void) {}
__attribute__((weak)) void tim9_trg_callback(void) {}

__attribute__((weak)) void tim10_u_callback(void)   {}
__attribute__((weak)) void tim10_cc1_callback(void) {}

__attribute__((weak)) void tim11_u_callback(void)   {}
__attribute__((weak)) void tim11_cc1_callback(void) {}

__attribute__((weak)) void tim12_u_callback(void)   {}
__attribute__((weak)) void tim12_cc1_callback(void) {}
__attribute__((weak)) void tim12_cc2_callback(void) {}
__attribute__((weak)) void tim12_trg_callback(void) {}

__attribute__((weak)) void tim13_u_callback(void)   {}
__attribute__((weak)) void tim13_cc1_callback(void) {}

__attribute__((weak)) void tim14_u_callback(void)   {}
__attribute__((weak)) void tim14_cc1_callback(void) {}

static irq_usart_event_t usart1 = {0};
static irq_usart_event_t usart2 = {0};
static irq_usart_event_t usart3 = {0};
static irq_usart_event_t uart4  = {0};
static irq_usart_event_t uart5  = {0};
static irq_usart_event_t usart6 = {0};

static irq_uart_t uart = { &usart1, &usart2, &usart3, &uart4, &uart5, &usart6 };

__attribute__((weak)) void usart1_pe_callback(void)   {}
__attribute__((weak)) void usart1_fe_callback(void)   {}
__attribute__((weak)) void usart1_ne_callback(void)   {}
__attribute__((weak)) void usart1_ore_callback(void)  {}
__attribute__((weak)) void usart1_idle_callback(void) {}
__attribute__((weak)) void usart1_rxne_callback(void) {}
__attribute__((weak)) void usart1_txe_callback(void)  {}
__attribute__((weak)) void usart1_tc_callback(void)   {}
__attribute__((weak)) void usart1_cts_callback(void)  {}
__attribute__((weak)) void usart1_lbd_callback(void)  {}

__attribute__((weak)) void usart2_pe_callback(void)   {}
__attribute__((weak)) void usart2_fe_callback(void)   {}
__attribute__((weak)) void usart2_ne_callback(void)   {}
__attribute__((weak)) void usart2_ore_callback(void)  {}
__attribute__((weak)) void usart2_idle_callback(void) {}
__attribute__((weak)) void usart2_rxne_callback(void) {}
__attribute__((weak)) void usart2_txe_callback(void)  {}
__attribute__((weak)) void usart2_tc_callback(void)   {}
__attribute__((weak)) void usart2_cts_callback(void)  {}
__attribute__((weak)) void usart2_lbd_callback(void)  {}

__attribute__((weak)) void usart3_pe_callback(void)   {}
__attribute__((weak)) void usart3_fe_callback(void)   {}
__attribute__((weak)) void usart3_ne_callback(void)   {}
__attribute__((weak)) void usart3_ore_callback(void)  {}
__attribute__((weak)) void usart3_idle_callback(void) {}
__attribute__((weak)) void usart3_rxne_callback(void) {}
__attribute__((weak)) void usart3_txe_callback(void)  {}
__attribute__((weak)) void usart3_tc_callback(void)   {}
__attribute__((weak)) void usart3_cts_callback(void)  {}
__attribute__((weak)) void usart3_lbd_callback(void)  {}

__attribute__((weak)) void uart4_pe_callback(void)    {}
__attribute__((weak)) void uart4_fe_callback(void)    {}
__attribute__((weak)) void uart4_ne_callback(void)    {}
__attribute__((weak)) void uart4_ore_callback(void)   {}
__attribute__((weak)) void uart4_idle_callback(void)  {}
__attribute__((weak)) void uart4_rxne_callback(void)  {}
__attribute__((weak)) void uart4_txe_callback(void)   {}
__attribute__((weak)) void uart4_tc_callback(void)    {}
__attribute__((weak)) void uart4_cts_callback(void)   {}
__attribute__((weak)) void uart4_lbd_callback(void)   {}

__attribute__((weak)) void uart5_pe_callback(void)    {}
__attribute__((weak)) void uart5_fe_callback(void)    {}
__attribute__((weak)) void uart5_ne_callback(void)    {}
__attribute__((weak)) void uart5_ore_callback(void)   {}
__attribute__((weak)) void uart5_idle_callback(void)  {}
__attribute__((weak)) void uart5_rxne_callback(void)  {}
__attribute__((weak)) void uart5_txe_callback(void)   {}
__attribute__((weak)) void uart5_tc_callback(void)    {}
__attribute__((weak)) void uart5_cts_callback(void)   {}
__attribute__((weak)) void uart5_lbd_callback(void)   {}

__attribute__((weak)) void usart6_pe_callback(void)   {}
__attribute__((weak)) void usart6_fe_callback(void)   {}
__attribute__((weak)) void usart6_ne_callback(void)   {}
__attribute__((weak)) void usart6_ore_callback(void)  {}
__attribute__((weak)) void usart6_idle_callback(void) {}
__attribute__((weak)) void usart6_rxne_callback(void) {}
__attribute__((weak)) void usart6_txe_callback(void)  {}
__attribute__((weak)) void usart6_tc_callback(void)   {}
__attribute__((weak)) void usart6_cts_callback(void)  {}
__attribute__((weak)) void usart6_lbd_callback(void)  {}

static irq_i2c_event_t irq_i2c1 = {0};
static irq_i2c_event_t irq_i2c2 = {0};
static irq_i2c_event_t irq_i2c3 = {0};

static irq_i2c_t i2c = { &irq_i2c1, &irq_i2c2, &irq_i2c3 };

__attribute__((weak)) void i2c1_sb_callback(void)       {}
__attribute__((weak)) void i2c1_addr_callback(void)     {}
__attribute__((weak)) void i2c1_add10_callback(void)    {}
__attribute__((weak)) void i2c1_stopf_callback(void)    {}
__attribute__((weak)) void i2c1_btf_callback(void)      {}
__attribute__((weak)) void i2c1_rxne_callback(void)     {}
__attribute__((weak)) void i2c1_txe_callback(void)      {}
__attribute__((weak)) void i2c1_berr_callback(void)     {}
__attribute__((weak)) void i2c1_arlo_callback(void)     {}
__attribute__((weak)) void i2c1_af_callback(void)       {}
__attribute__((weak)) void i2c1_ovr_callback(void)      {}
__attribute__((weak)) void i2c1_pecerr_callback(void)   {}
__attribute__((weak)) void i2c1_timeout_callback(void)  {}
__attribute__((weak)) void i2c1_smbalert_callback(void) {}

__attribute__((weak)) void i2c2_sb_callback(void)       {}
__attribute__((weak)) void i2c2_addr_callback(void)     {}
__attribute__((weak)) void i2c2_add10_callback(void)    {}
__attribute__((weak)) void i2c2_stopf_callback(void)    {}
__attribute__((weak)) void i2c2_btf_callback(void)      {}
__attribute__((weak)) void i2c2_rxne_callback(void)     {}
__attribute__((weak)) void i2c2_txe_callback(void)      {}
__attribute__((weak)) void i2c2_berr_callback(void)     {}
__attribute__((weak)) void i2c2_arlo_callback(void)     {}
__attribute__((weak)) void i2c2_af_callback(void)       {}
__attribute__((weak)) void i2c2_ovr_callback(void)      {}
__attribute__((weak)) void i2c2_pecerr_callback(void)   {}
__attribute__((weak)) void i2c2_timeout_callback(void)  {}
__attribute__((weak)) void i2c2_smbalert_callback(void) {}
__attribute__((weak)) void i2c3_sb_callback(void)       {}
__attribute__((weak)) void i2c3_addr_callback(void)     {}
__attribute__((weak)) void i2c3_add10_callback(void)    {}
__attribute__((weak)) void i2c3_stopf_callback(void)    {}
__attribute__((weak)) void i2c3_btf_callback(void)      {}
__attribute__((weak)) void i2c3_rxne_callback(void)     {}
__attribute__((weak)) void i2c3_txe_callback(void)      {}
__attribute__((weak)) void i2c3_berr_callback(void)     {}
__attribute__((weak)) void i2c3_arlo_callback(void)     {}
__attribute__((weak)) void i2c3_af_callback(void)       {}
__attribute__((weak)) void i2c3_ovr_callback(void)      {}
__attribute__((weak)) void i2c3_pecerr_callback(void)   {}
__attribute__((weak)) void i2c3_timeout_callback(void)  {}
__attribute__((weak)) void i2c3_smbalert_callback(void) {}
static irq_spi_event_t irq_spi1 = {0};
static irq_spi_event_t irq_spi2 = {0};
static irq_spi_event_t irq_spi3 = {0};
static irq_spi_event_t irq_spi4 = {0};
static irq_spi_t spi = { &irq_spi1, &irq_spi2, &irq_spi3, &irq_spi4 };
__attribute__((weak)) void spi1_rxne_callback(void)   {}
__attribute__((weak)) void spi1_txe_callback(void)    {}
__attribute__((weak)) void spi1_ovr_callback(void)    {}
__attribute__((weak)) void spi1_modf_callback(void)   {}
__attribute__((weak)) void spi1_crcerr_callback(void) {}
__attribute__((weak)) void spi1_fre_callback(void)    {}
__attribute__((weak)) void spi2_rxne_callback(void)   {}
__attribute__((weak)) void spi2_txe_callback(void)    {}
__attribute__((weak)) void spi2_ovr_callback(void)    {}
__attribute__((weak)) void spi2_modf_callback(void)   {}
__attribute__((weak)) void spi2_crcerr_callback(void) {}
__attribute__((weak)) void spi2_fre_callback(void)    {}
__attribute__((weak)) void spi3_rxne_callback(void)   {}
__attribute__((weak)) void spi3_txe_callback(void)    {}
__attribute__((weak)) void spi3_ovr_callback(void)    {}
__attribute__((weak)) void spi3_modf_callback(void)   {}
__attribute__((weak)) void spi3_crcerr_callback(void) {}
__attribute__((weak)) void spi3_fre_callback(void)    {}
__attribute__((weak)) void spi4_rxne_callback(void)   {}
__attribute__((weak)) void spi4_txe_callback(void)    {}
__attribute__((weak)) void spi4_ovr_callback(void)    {}
__attribute__((weak)) void spi4_modf_callback(void)   {}
__attribute__((weak)) void spi4_crcerr_callback(void) {}
__attribute__((weak)) void spi4_fre_callback(void)    {}
static irq_dma_stream_t dma1_s0 = {0}, dma1_s1 = {0}, dma1_s2 = {0}, dma1_s3 = {0};
static irq_dma_stream_t dma1_s4 = {0}, dma1_s5 = {0}, dma1_s6 = {0}, dma1_s7 = {0};
static irq_dma_stream_t dma2_s0 = {0}, dma2_s1 = {0}, dma2_s2 = {0}, dma2_s3 = {0};
static irq_dma_stream_t dma2_s4 = {0}, dma2_s5 = {0}, dma2_s6 = {0}, dma2_s7 = {0};
static irq_dma_controller_t irq_dma1 = {
	&dma1_s0, &dma1_s1, &dma1_s2, &dma1_s3, &dma1_s4, &dma1_s5, &dma1_s6, &dma1_s7
};
static irq_dma_controller_t irq_dma2 = {
	&dma2_s0, &dma2_s1, &dma2_s2, &dma2_s3, &dma2_s4, &dma2_s5, &dma2_s6, &dma2_s7
};
static irq_dma_t dma = { &irq_dma1, &irq_dma2 };
__attribute__((weak)) void dma1_stream0_tc_callback(void)  {}
__attribute__((weak)) void dma1_stream0_ht_callback(void)  {}
__attribute__((weak)) void dma1_stream0_te_callback(void)  {}
__attribute__((weak)) void dma1_stream0_dme_callback(void) {}
__attribute__((weak)) void dma1_stream0_fe_callback(void)  {}
__attribute__((weak)) void dma1_stream1_tc_callback(void)  {}
__attribute__((weak)) void dma1_stream1_ht_callback(void)  {}
__attribute__((weak)) void dma1_stream1_te_callback(void)  {}
__attribute__((weak)) void dma1_stream1_dme_callback(void) {}
__attribute__((weak)) void dma1_stream1_fe_callback(void)  {}
__attribute__((weak)) void dma1_stream2_tc_callback(void)  {}
__attribute__((weak)) void dma1_stream2_ht_callback(void)  {}
__attribute__((weak)) void dma1_stream2_te_callback(void)  {}
__attribute__((weak)) void dma1_stream2_dme_callback(void) {}
__attribute__((weak)) void dma1_stream2_fe_callback(void)  {}
__attribute__((weak)) void dma1_stream3_tc_callback(void)  {}
__attribute__((weak)) void dma1_stream3_ht_callback(void)  {}
__attribute__((weak)) void dma1_stream3_te_callback(void)  {}
__attribute__((weak)) void dma1_stream3_dme_callback(void) {}
__attribute__((weak)) void dma1_stream3_fe_callback(void)  {}
__attribute__((weak)) void dma1_stream4_tc_callback(void)  {}
__attribute__((weak)) void dma1_stream4_ht_callback(void)  {}
__attribute__((weak)) void dma1_stream4_te_callback(void)  {}
__attribute__((weak)) void dma1_stream4_dme_callback(void) {}
__attribute__((weak)) void dma1_stream4_fe_callback(void)  {}
__attribute__((weak)) void dma1_stream5_tc_callback(void)  {}
__attribute__((weak)) void dma1_stream5_ht_callback(void)  {}
__attribute__((weak)) void dma1_stream5_te_callback(void)  {}
__attribute__((weak)) void dma1_stream5_dme_callback(void) {}
__attribute__((weak)) void dma1_stream5_fe_callback(void)  {}
__attribute__((weak)) void dma1_stream6_tc_callback(void)  {}
__attribute__((weak)) void dma1_stream6_ht_callback(void)  {}
__attribute__((weak)) void dma1_stream6_te_callback(void)  {}
__attribute__((weak)) void dma1_stream6_dme_callback(void) {}
__attribute__((weak)) void dma1_stream6_fe_callback(void)  {}
__attribute__((weak)) void dma1_stream7_tc_callback(void)  {}
__attribute__((weak)) void dma1_stream7_ht_callback(void)  {}
__attribute__((weak)) void dma1_stream7_te_callback(void)  {}
__attribute__((weak)) void dma1_stream7_dme_callback(void) {}
__attribute__((weak)) void dma1_stream7_fe_callback(void)  {}
__attribute__((weak)) void dma2_stream0_tc_callback(void)  {}
__attribute__((weak)) void dma2_stream0_ht_callback(void)  {}
__attribute__((weak)) void dma2_stream0_te_callback(void)  {}
__attribute__((weak)) void dma2_stream0_dme_callback(void) {}
__attribute__((weak)) void dma2_stream0_fe_callback(void)  {}
__attribute__((weak)) void dma2_stream1_tc_callback(void)  {}
__attribute__((weak)) void dma2_stream1_ht_callback(void)  {}
__attribute__((weak)) void dma2_stream1_te_callback(void)  {}
__attribute__((weak)) void dma2_stream1_dme_callback(void) {}
__attribute__((weak)) void dma2_stream1_fe_callback(void)  {}
__attribute__((weak)) void dma2_stream2_tc_callback(void)  {}
__attribute__((weak)) void dma2_stream2_ht_callback(void)  {}
__attribute__((weak)) void dma2_stream2_te_callback(void)  {}
__attribute__((weak)) void dma2_stream2_dme_callback(void) {}
__attribute__((weak)) void dma2_stream2_fe_callback(void)  {}
__attribute__((weak)) void dma2_stream3_tc_callback(void)  {}
__attribute__((weak)) void dma2_stream3_ht_callback(void)  {}
__attribute__((weak)) void dma2_stream3_te_callback(void)  {}
__attribute__((weak)) void dma2_stream3_dme_callback(void) {}
__attribute__((weak)) void dma2_stream3_fe_callback(void)  {}
__attribute__((weak)) void dma2_stream4_tc_callback(void)  {}
__attribute__((weak)) void dma2_stream4_ht_callback(void)  {}
__attribute__((weak)) void dma2_stream4_te_callback(void)  {}
__attribute__((weak)) void dma2_stream4_dme_callback(void) {}
__attribute__((weak)) void dma2_stream4_fe_callback(void)  {}
__attribute__((weak)) void dma2_stream5_tc_callback(void)  {}
__attribute__((weak)) void dma2_stream5_ht_callback(void)  {}
__attribute__((weak)) void dma2_stream5_te_callback(void)  {}
__attribute__((weak)) void dma2_stream5_dme_callback(void) {}
__attribute__((weak)) void dma2_stream5_fe_callback(void)  {}
__attribute__((weak)) void dma2_stream6_tc_callback(void)  {}
__attribute__((weak)) void dma2_stream6_ht_callback(void)  {}
__attribute__((weak)) void dma2_stream6_te_callback(void)  {}
__attribute__((weak)) void dma2_stream6_dme_callback(void) {}
__attribute__((weak)) void dma2_stream6_fe_callback(void)  {}
__attribute__((weak)) void dma2_stream7_tc_callback(void)  {}
__attribute__((weak)) void dma2_stream7_ht_callback(void)  {}
__attribute__((weak)) void dma2_stream7_te_callback(void)  {}
__attribute__((weak)) void dma2_stream7_dme_callback(void) {}
__attribute__((weak)) void dma2_stream7_fe_callback(void)  {}
static irq_adc_event_t irq_adc1 = {0};
static irq_adc_event_t irq_adc2 = {0};
static irq_adc_event_t irq_adc3 = {0};
static irq_adc_t adc = { &irq_adc1, &irq_adc2, &irq_adc3 };
__attribute__((weak)) void adc1_eoc_callback(void)     {}
__attribute__((weak)) void adc1_jeoc_callback(void)    {}
__attribute__((weak)) void adc1_awd_callback(void)     {}
__attribute__((weak)) void adc1_overrun_callback(void) {}
__attribute__((weak)) void adc2_eoc_callback(void)     {}
__attribute__((weak)) void adc2_jeoc_callback(void)    {}
__attribute__((weak)) void adc2_awd_callback(void)     {}
__attribute__((weak)) void adc2_overrun_callback(void) {}
__attribute__((weak)) void adc3_eoc_callback(void)     {}
__attribute__((weak)) void adc3_jeoc_callback(void)    {}
__attribute__((weak)) void adc3_awd_callback(void)     {}
__attribute__((weak)) void adc3_overrun_callback(void) {}
static irq_dac_t dac = {0};
__attribute__((weak)) void dac1_dmaudr_callback(void) {}
__attribute__((weak)) void dac2_dmaudr_callback(void) {}
static irq_can_event_t irq_can1 = {0};
static irq_can_event_t irq_can2 = {0};
static irq_can_t can = { &irq_can1, &irq_can2 };
__attribute__((weak)) void can1_tx_callback(void)  {}
__attribute__((weak)) void can1_rx0_callback(void) {}
__attribute__((weak)) void can1_rx1_callback(void) {}
__attribute__((weak)) void can1_sce_callback(void) {}
__attribute__((weak)) void can2_tx_callback(void)  {}
__attribute__((weak)) void can2_rx0_callback(void) {}
__attribute__((weak)) void can2_rx1_callback(void) {}
__attribute__((weak)) void can2_sce_callback(void) {}
static irq_exti_t exti = {0};
__attribute__((weak)) void exti_line0_callback(void)     {}
__attribute__((weak)) void exti_line1_callback(void)     {}
__attribute__((weak)) void exti_line2_callback(void)     {}
__attribute__((weak)) void exti_line3_callback(void)     {}
__attribute__((weak)) void exti_line4_callback(void)     {}
__attribute__((weak)) void exti_line5_9_callback(void)   {}
__attribute__((weak)) void exti_line10_15_callback(void) {}
static irq_rtc_t rtc = {0};
__attribute__((weak)) void rtc_alarma_callback(void)    {}
__attribute__((weak)) void rtc_alarmb_callback(void)    {}
__attribute__((weak)) void rtc_wakeup_callback(void)    {}
__attribute__((weak)) void rtc_timestamp_callback(void) {}
__attribute__((weak)) void rtc_tamper_callback(void)    {}
static IRQ_Handle irq_root =
{
	&tim, &uart, &i2c, &spi, &dma, &adc, &dac, &can, &exti, &rtc
};
IRQ_Handle *irq(void)
{
	return &irq_root;
}
/*-------------------------------------------------------------
HARDWARE IRQ HANDLERS (STM32F446RE)
-------------------------------------------------------------*/
static inline void dispatch_tim_2ch(TIM_TypeDef *TIMx, irq_tim_2ch_event_t *evt,
void (*u_cb)(void), void (*c1_cb)(void), void (*c2_cb)(void), void (*t_cb)(void))
{
	uint32_t sr = TIMx->SR, dier = TIMx->DIER;
	if ((sr & TIM_SR_UIF) && (dier & TIM_DIER_UIE)) {
		TIMx->SR = ~TIM_SR_UIF;
		if (evt->update) evt->update(); else u_cb();
	}
	if ((sr & TIM_SR_CC1IF) && (dier & TIM_DIER_CC1IE)) {
		TIMx->SR = ~TIM_SR_CC1IF;
		if (evt->cc1) evt->cc1(); else c1_cb();
	}
	if ((sr & TIM_SR_CC2IF) && (dier & TIM_DIER_CC2IE)) {
		TIMx->SR = ~TIM_SR_CC2IF;
		if (evt->cc2) evt->cc2(); else c2_cb();
	}
	if ((sr & TIM_SR_TIF) && (dier & TIM_DIER_TIE)) {
		TIMx->SR = ~TIM_SR_TIF;
		if (evt->trigger) evt->trigger(); else t_cb();
	}
}
static inline void dispatch_tim_1ch(TIM_TypeDef *TIMx, irq_tim_1ch_event_t *evt,
void (*u_cb)(void), void (*c1_cb)(void))
{
	uint32_t sr = TIMx->SR, dier = TIMx->DIER;
	if ((sr & TIM_SR_UIF) && (dier & TIM_DIER_UIE)) {
		TIMx->SR = ~TIM_SR_UIF;
		if (evt->update) evt->update(); else u_cb();
	}
	if ((sr & TIM_SR_CC1IF) && (dier & TIM_DIER_CC1IE)) {
		TIMx->SR = ~TIM_SR_CC1IF;
		if (evt->cc1) evt->cc1(); else c1_cb();
	}
}
static inline void dispatch_tim_cc(TIM_TypeDef *TIMx, irq_tim_adv_event_t *evt,
void (*c1_cb)(void), void (*c2_cb)(void), void (*c3_cb)(void), void (*c4_cb)(void))
{
	uint32_t sr = TIMx->SR, dier = TIMx->DIER;
	if ((sr & TIM_SR_CC1IF) && (dier & TIM_DIER_CC1IE)) {
		TIMx->SR = ~TIM_SR_CC1IF;
		if (evt->cc1) evt->cc1(); else c1_cb();
	}
	if ((sr & TIM_SR_CC2IF) && (dier & TIM_DIER_CC2IE)) {
		TIMx->SR = ~TIM_SR_CC2IF;
		if (evt->cc2) evt->cc2(); else c2_cb();
	}
	if ((sr & TIM_SR_CC3IF) && (dier & TIM_DIER_CC3IE)) {
		TIMx->SR = ~TIM_SR_CC3IF;
		if (evt->cc3) evt->cc3(); else c3_cb();
	}
	if ((sr & TIM_SR_CC4IF) && (dier & TIM_DIER_CC4IE)) {
		TIMx->SR = ~TIM_SR_CC4IF;
		if (evt->cc4) evt->cc4(); else c4_cb();
	}
}
static inline void dispatch_tim_gp(TIM_TypeDef *TIMx, irq_tim_gp_event_t *evt,
void (*u_cb)(void), void (*c1_cb)(void), void (*c2_cb)(void), void (*c3_cb)(void), void (*c4_cb)(void), void (*t_cb)(void))
{
	uint32_t sr = TIMx->SR, dier = TIMx->DIER;
	if ((sr & TIM_SR_UIF) && (dier & TIM_DIER_UIE)) {
		TIMx->SR = ~TIM_SR_UIF;
		if (evt->update) evt->update(); else u_cb();
	}
	if ((sr & TIM_SR_CC1IF) && (dier & TIM_DIER_CC1IE)) {
		TIMx->SR = ~TIM_SR_CC1IF;
		if (evt->cc1) evt->cc1(); else c1_cb();
	}
	if ((sr & TIM_SR_CC2IF) && (dier & TIM_DIER_CC2IE)) {
		TIMx->SR = ~TIM_SR_CC2IF;
		if (evt->cc2) evt->cc2(); else c2_cb();
	}
	if ((sr & TIM_SR_CC3IF) && (dier & TIM_DIER_CC3IE)) {
		TIMx->SR = ~TIM_SR_CC3IF;
		if (evt->cc3) evt->cc3(); else c3_cb();
	}
	if ((sr & TIM_SR_CC4IF) && (dier & TIM_DIER_CC4IE)) {
		TIMx->SR = ~TIM_SR_CC4IF;
		if (evt->cc4) evt->cc4(); else c4_cb();
	}
	if ((sr & TIM_SR_TIF) && (dier & TIM_DIER_TIE)) {
		TIMx->SR = ~TIM_SR_TIF;
		if (evt->trigger) evt->trigger(); else t_cb();
	}
}
/* TIM1 & TIM9..11 */
void TIM1_BRK_TIM9_IRQHandler(void)
{
	if ((TIM1->SR & TIM_SR_BIF) && (TIM1->DIER & TIM_DIER_BIE)) {
		TIM1->SR = ~TIM_SR_BIF;
		if (irq()->timer->tim1->break_event) irq()->timer->tim1->break_event();
		else tim1_brk_callback();
	}
	dispatch_tim_2ch(TIM9, irq()->timer->tim9, tim9_u_callback, tim9_cc1_callback, tim9_cc2_callback, tim9_trg_callback);
}
void TIM1_UP_TIM10_IRQHandler(void)
{
	if ((TIM1->SR & TIM_SR_UIF) && (TIM1->DIER & TIM_DIER_UIE)) {
		TIM1->SR = ~TIM_SR_UIF;
		if (irq()->timer->tim1->update) irq()->timer->tim1->update();
		else tim1_u_callback();
	}
	dispatch_tim_1ch(TIM10, irq()->timer->tim10, tim10_u_callback, tim10_cc1_callback);
}
void TIM1_TRG_COM_TIM11_IRQHandler(void)
{
	uint32_t sr = TIM1->SR, dier = TIM1->DIER;
	if ((sr & TIM_SR_TIF) && (dier & TIM_DIER_TIE)) {
		TIM1->SR = ~TIM_SR_TIF;
		if (irq()->timer->tim1->trigger) irq()->timer->tim1->trigger();
		else tim1_trg_callback();
	}
	if ((sr & TIM_SR_COMIF) && (dier & TIM_DIER_COMIE)) {
		TIM1->SR = ~TIM_SR_COMIF;
		if (irq()->timer->tim1->commutation) irq()->timer->tim1->commutation();
		else tim1_com_callback();
	}
	dispatch_tim_1ch(TIM11, irq()->timer->tim11, tim11_u_callback, tim11_cc1_callback);
}
void TIM1_CC_IRQHandler(void)
{
	dispatch_tim_cc(TIM1, irq()->timer->tim1, tim1_cc1_callback, tim1_cc2_callback, tim1_cc3_callback, tim1_cc4_callback);
}
/* TIM2..TIM5 */
void TIM2_IRQHandler(void) { dispatch_tim_gp(TIM2, irq()->timer->tim2, tim2_u_callback, tim2_cc1_callback, tim2_cc2_callback, tim2_cc3_callback, tim2_cc4_callback, tim2_trg_callback); }
void TIM3_IRQHandler(void) { dispatch_tim_gp(TIM3, irq()->timer->tim3, tim3_u_callback, tim3_cc1_callback, tim3_cc2_callback, tim3_cc3_callback, tim3_cc4_callback, tim3_trg_callback); }
void TIM4_IRQHandler(void) { dispatch_tim_gp(TIM4, irq()->timer->tim4, tim4_u_callback, tim4_cc1_callback, tim4_cc2_callback, tim4_cc3_callback, tim4_cc4_callback, tim4_trg_callback); }
void TIM5_IRQHandler(void) { dispatch_tim_gp(TIM5, irq()->timer->tim5, tim5_u_callback, tim5_cc1_callback, tim5_cc2_callback, tim5_cc3_callback, tim5_cc4_callback, tim5_trg_callback); }
/* TIM6 + DAC & TIM7 */
void TIM6_DAC_IRQHandler(void)
{
	if ((TIM6->SR & TIM_SR_UIF) && (TIM6->DIER & TIM_DIER_UIE)) {
		TIM6->SR = ~TIM_SR_UIF;
		if (irq()->timer->tim6->update) irq()->timer->tim6->update();
		else tim6_u_callback();
	}
	if ((DAC->SR & DAC_SR_DMAUDR1) && (DAC->CR & DAC_CR_DMAUDRIE1)) {
		DAC->SR = DAC_SR_DMAUDR1;
		if (irq()->dac->dmaudr1) irq()->dac->dmaudr1();
		else dac1_dmaudr_callback();
	}
	if ((DAC->SR & DAC_SR_DMAUDR2) && (DAC->CR & DAC_CR_DMAUDRIE2)) {
		DAC->SR = DAC_SR_DMAUDR2;
		if (irq()->dac->dmaudr2) irq()->dac->dmaudr2();
		else dac2_dmaudr_callback();
	}
}
void TIM7_IRQHandler(void)
{
	if ((TIM7->SR & TIM_SR_UIF) && (TIM7->DIER & TIM_DIER_UIE)) {
		TIM7->SR = ~TIM_SR_UIF;
		if (irq()->timer->tim7->update) irq()->timer->tim7->update();
		else tim7_u_callback();
	}
}
/* TIM8 & TIM12..14 */
void TIM8_BRK_TIM12_IRQHandler(void)
{
	if ((TIM8->SR & TIM_SR_BIF) && (TIM8->DIER & TIM_DIER_BIE)) {
		TIM8->SR = ~TIM_SR_BIF;
		if (irq()->timer->tim8->break_event) irq()->timer->tim8->break_event();
		else tim8_brk_callback();
	}
	dispatch_tim_2ch(TIM12, irq()->timer->tim12, tim12_u_callback, tim12_cc1_callback, tim12_cc2_callback, tim12_trg_callback);
}
void TIM8_UP_TIM13_IRQHandler(void)
{
	if ((TIM8->SR & TIM_SR_UIF) && (TIM8->DIER & TIM_DIER_UIE)) {
		TIM8->SR = ~TIM_SR_UIF;
		if (irq()->timer->tim8->update) irq()->timer->tim8->update();
		else tim8_u_callback();
	}
	dispatch_tim_1ch(TIM13, irq()->timer->tim13, tim13_u_callback, tim13_cc1_callback);
}
void TIM8_TRG_COM_TIM14_IRQHandler(void)
{
	uint32_t sr = TIM8->SR, dier = TIM8->DIER;
	if ((sr & TIM_SR_TIF) && (dier & TIM_DIER_TIE)) {
		TIM8->SR = ~TIM_SR_TIF;
		if (irq()->timer->tim8->trigger) irq()->timer->tim8->trigger();
		else tim8_trg_callback();
	}
	if ((sr & TIM_SR_COMIF) && (dier & TIM_DIER_COMIE)) {
		TIM8->SR = ~TIM_SR_COMIF;
		if (irq()->timer->tim8->commutation) irq()->timer->tim8->commutation();
		else tim8_com_callback();
	}
	dispatch_tim_1ch(TIM14, irq()->timer->tim14, tim14_u_callback, tim14_cc1_callback);
}
void TIM8_CC_IRQHandler(void)
{
	dispatch_tim_cc(TIM8, irq()->timer->tim8, tim8_cc1_callback, tim8_cc2_callback, tim8_cc3_callback, tim8_cc4_callback);
}
/* USART / UART */
static inline void dispatch_usart(USART_TypeDef *USARTx, irq_usart_event_t *evt,
void (*pe)(void), void (*fe)(void), void (*ne)(void), void (*ore)(void),
void (*idle)(void), void (*rxne)(void), void (*txe)(void), void (*tc)(void),
void (*cts)(void), void (*lbd)(void))
{
	uint32_t sr = USARTx->SR, cr1 = USARTx->CR1, cr2 = USARTx->CR2, cr3 = USARTx->CR3;
	if ((sr & USART_SR_PE) && (cr1 & USART_CR1_PEIE)) {
		(void)USARTx->DR;
		if (evt->pe) evt->pe(); else pe();
	}
	if ((sr & USART_SR_FE) && (cr3 & USART_CR3_EIE)) {
		(void)USARTx->DR;
		if (evt->fe) evt->fe(); else fe();
	}
	if ((sr & USART_SR_NE) && (cr3 & USART_CR3_EIE)) {
		(void)USARTx->DR;
		if (evt->ne) evt->ne(); else ne();
	}
	if ((sr & USART_SR_ORE) && ((cr1 & USART_CR1_RXNEIE) || (cr3 & USART_CR3_EIE))) {
		(void)USARTx->DR;
		if (evt->ore) evt->ore(); else ore();
	}
	if ((sr & USART_SR_IDLE) && (cr1 & USART_CR1_IDLEIE)) {
		(void)USARTx->DR;
		if (evt->idle) evt->idle(); else idle();
	}
	if ((sr & USART_SR_RXNE) && (cr1 & USART_CR1_RXNEIE)) {
		if (evt->rxne) evt->rxne(); else rxne();
	}
	if ((sr & USART_SR_TXE) && (cr1 & USART_CR1_TXEIE)) {
		if (evt->txe) evt->txe(); else txe();
	}
	if ((sr & USART_SR_TC) && (cr1 & USART_CR1_TCIE)) {
		USARTx->SR = ~USART_SR_TC;
		if (evt->tc) evt->tc(); else tc();
	}
	if ((sr & USART_SR_CTS) && (cr3 & USART_CR3_CTSIE)) {
		USARTx->SR = ~USART_SR_CTS;
		if (evt->cts) evt->cts(); else cts();
	}
	if ((sr & USART_SR_LBD) && (cr2 & USART_CR2_LBDIE)) {
		USARTx->SR = ~USART_SR_LBD;
		if (evt->lbd) evt->lbd(); else lbd();
	}
}
void USART1_IRQHandler(void) {
	dispatch_usart(USART1, irq()->uart->usart1, usart1_pe_callback, usart1_fe_callback, usart1_ne_callback,
	usart1_ore_callback, usart1_idle_callback, usart1_rxne_callback, usart1_txe_callback, usart1_tc_callback,
	usart1_cts_callback, usart1_lbd_callback);
}
void USART2_IRQHandler(void) {
	dispatch_usart(USART2, irq()->uart->usart2, usart2_pe_callback, usart2_fe_callback, usart2_ne_callback,
	usart2_ore_callback, usart2_idle_callback, usart2_rxne_callback, usart2_txe_callback, usart2_tc_callback,
	usart2_cts_callback, usart2_lbd_callback);
}
void USART3_IRQHandler(void) {
	dispatch_usart(USART3, irq()->uart->usart3, usart3_pe_callback, usart3_fe_callback, usart3_ne_callback,
	usart3_ore_callback, usart3_idle_callback, usart3_rxne_callback, usart3_txe_callback, usart3_tc_callback,
	usart3_cts_callback, usart3_lbd_callback);
}
void UART4_IRQHandler(void) {
	dispatch_usart(UART4, irq()->uart->uart4, uart4_pe_callback, uart4_fe_callback, uart4_ne_callback,
	uart4_ore_callback, uart4_idle_callback, uart4_rxne_callback, uart4_txe_callback, uart4_tc_callback,
	uart4_cts_callback, uart4_lbd_callback);
}
void UART5_IRQHandler(void) {
	dispatch_usart(UART5, irq()->uart->uart5, uart5_pe_callback, uart5_fe_callback, uart5_ne_callback,
	uart5_ore_callback, uart5_idle_callback, uart5_rxne_callback, uart5_txe_callback, uart5_tc_callback,
	uart5_cts_callback, uart5_lbd_callback);
}
void USART6_IRQHandler(void) {
	dispatch_usart(USART6, irq()->uart->usart6, usart6_pe_callback, usart6_fe_callback, usart6_ne_callback,
	usart6_ore_callback, usart6_idle_callback, usart6_rxne_callback, usart6_txe_callback, usart6_tc_callback,
	usart6_cts_callback, usart6_lbd_callback);
}
/* I2C1..I2C3 */
static inline void dispatch_i2c_ev(I2C_TypeDef *I2Cx, irq_i2c_event_t *evt,
void (*sb)(void), void (*addr)(void), void (*add10)(void),
void (*stopf)(void), void (*btf)(void), void (*rxne)(void), void (*txe)(void))
{
	uint32_t sr1 = I2Cx->SR1;
	uint32_t cr2 = I2Cx->CR2;
	if ((sr1 & I2C_SR1_SB) && (cr2 & I2C_CR2_ITEVTEN)) {
		if (evt->sb) evt->sb(); else sb();
	}
	if ((sr1 & I2C_SR1_ADDR) && (cr2 & I2C_CR2_ITEVTEN)) {
		(void)I2Cx->SR2;
		if (evt->addr) evt->addr(); else addr();
	}
	if ((sr1 & I2C_SR1_ADD10) && (cr2 & I2C_CR2_ITEVTEN)) {
		(void)I2Cx->SR2;
		if (evt->add10) evt->add10(); else add10();
	}
	if ((sr1 & I2C_SR1_STOPF) && (cr2 & I2C_CR2_ITEVTEN)) {
		I2Cx->CR1 |= 0U;
		if (evt->stopf) evt->stopf(); else stopf();
	}
	if ((sr1 & I2C_SR1_BTF) && (cr2 & I2C_CR2_ITEVTEN)) {
		if (evt->btf) evt->btf(); else btf();
	}
	if ((sr1 & I2C_SR1_RXNE) && (cr2 & I2C_CR2_ITEVTEN) && (cr2 & I2C_CR2_ITBUFEN)) {
		if (evt->rxne) evt->rxne(); else rxne();
	}
	if ((sr1 & I2C_SR1_TXE) && (cr2 & I2C_CR2_ITEVTEN) && (cr2 & I2C_CR2_ITBUFEN)) {
		if (evt->txe) evt->txe(); else txe();
	}
}
static inline void dispatch_i2c_er(I2C_TypeDef *I2Cx, irq_i2c_event_t *evt,
void (*berr)(void), void (*arlo)(void), void (*af)(void),
void (*ovr)(void), void (*pecerr)(void), void (*timeout)(void), void (*smbalert)(void))
{
	uint32_t sr1 = I2Cx->SR1;
	uint32_t cr2 = I2Cx->CR2;
	if (!(cr2 & I2C_CR2_ITERREN)) return;
	if (sr1 & I2C_SR1_BERR) {
		I2Cx->SR1 = ~I2C_SR1_BERR;
		if (evt->berr) evt->berr(); else berr();
	}
	if (sr1 & I2C_SR1_ARLO) {
		I2Cx->SR1 = ~I2C_SR1_ARLO;
		if (evt->arlo) evt->arlo(); else arlo();
	}
	if (sr1 & I2C_SR1_AF) {
		I2Cx->SR1 = ~I2C_SR1_AF;
		if (evt->af) evt->af(); else af();
	}
	if (sr1 & I2C_SR1_OVR) {
		I2Cx->SR1 = ~I2C_SR1_OVR;
		if (evt->ovr) evt->ovr(); else ovr();
	}
	if (sr1 & I2C_SR1_PECERR) {
		I2Cx->SR1 = ~I2C_SR1_PECERR;
		if (evt->pecerr) evt->pecerr(); else pecerr();
	}
	if (sr1 & I2C_SR1_TIMEOUT) {
		I2Cx->SR1 = ~I2C_SR1_TIMEOUT;
		if (evt->timeout) evt->timeout(); else timeout();
	}
	if (sr1 & I2C_SR1_SMBALERT) {
		I2Cx->SR1 = ~I2C_SR1_SMBALERT;
		if (evt->smbalert) evt->smbalert(); else smbalert();
	}
}
void I2C1_EV_IRQHandler(void) {
	dispatch_i2c_ev(I2C1, irq()->i2c->i2c1, i2c1_sb_callback, i2c1_addr_callback, i2c1_add10_callback,
	i2c1_stopf_callback, i2c1_btf_callback, i2c1_rxne_callback, i2c1_txe_callback);
}
void I2C1_ER_IRQHandler(void) {
	dispatch_i2c_er(I2C1, irq()->i2c->i2c1, i2c1_berr_callback, i2c1_arlo_callback, i2c1_af_callback,
	i2c1_ovr_callback, i2c1_pecerr_callback, i2c1_timeout_callback, i2c1_smbalert_callback);
}
void I2C2_EV_IRQHandler(void) {
	dispatch_i2c_ev(I2C2, irq()->i2c->i2c2, i2c2_sb_callback, i2c2_addr_callback, i2c2_add10_callback,
	i2c2_stopf_callback, i2c2_btf_callback, i2c2_rxne_callback, i2c2_txe_callback);
}
void I2C2_ER_IRQHandler(void) {
	dispatch_i2c_er(I2C2, irq()->i2c->i2c2, i2c2_berr_callback, i2c2_arlo_callback, i2c2_af_callback,
	i2c2_ovr_callback, i2c2_pecerr_callback, i2c2_timeout_callback, i2c2_smbalert_callback);
}
void I2C3_EV_IRQHandler(void) {
	dispatch_i2c_ev(I2C3, irq()->i2c->i2c3, i2c3_sb_callback, i2c3_addr_callback, i2c3_add10_callback,
	i2c3_stopf_callback, i2c3_btf_callback, i2c3_rxne_callback, i2c3_txe_callback);
}
void I2C3_ER_IRQHandler(void) {
	dispatch_i2c_er(I2C3, irq()->i2c->i2c3, i2c3_berr_callback, i2c3_arlo_callback, i2c3_af_callback,
	i2c3_ovr_callback, i2c3_pecerr_callback, i2c3_timeout_callback, i2c3_smbalert_callback);
}
/* SPI1..SPI4 */
static inline void dispatch_spi(SPI_TypeDef *SPIx, irq_spi_event_t *evt,
void (*rxne)(void), void (*txe)(void), void (*ovr)(void), void (*modf)(void), void (*crc)(void), void (*fre)(void))
{
	uint32_t sr = SPIx->SR, cr2 = SPIx->CR2;
	if ((sr & SPI_SR_RXNE) && (cr2 & SPI_CR2_RXNEIE)) {
		if (evt->rxne) evt->rxne(); else rxne();
	}
	if ((sr & SPI_SR_TXE) && (cr2 & SPI_CR2_TXEIE)) {
		if (evt->txe) evt->txe(); else txe();
	}
	if ((sr & SPI_SR_OVR) && (cr2 & SPI_CR2_ERRIE)) {
		(void)SPIx->DR; (void)SPIx->SR;
		if (evt->ovr) evt->ovr(); else ovr();
	}
	if ((sr & SPI_SR_MODF) && (cr2 & SPI_CR2_ERRIE)) {
		(void)SPIx->SR; CLEAR_BIT(SPIx->CR1, SPI_CR1_SPE);
		if (evt->modf) evt->modf(); else modf();
	}
	if ((sr & SPI_SR_CRCERR) && (cr2 & SPI_CR2_ERRIE)) {
		SPIx->SR = ~SPI_SR_CRCERR;
		if (evt->crcerr) evt->crcerr(); else crc();
	}
	if ((sr & SPI_SR_FRE) && (cr2 & SPI_CR2_ERRIE)) {
		(void)SPIx->SR;
		if (evt->fre) evt->fre(); else fre();
	}
}
void SPI1_IRQHandler(void) { dispatch_spi(SPI1, irq()->spi->spi1, spi1_rxne_callback, spi1_txe_callback, spi1_ovr_callback, spi1_modf_callback, spi1_crcerr_callback, spi1_fre_callback); }
void SPI2_IRQHandler(void) { dispatch_spi(SPI2, irq()->spi->spi2, spi2_rxne_callback, spi2_txe_callback, spi2_ovr_callback, spi2_modf_callback, spi2_crcerr_callback, spi2_fre_callback); }
void SPI3_IRQHandler(void) { dispatch_spi(SPI3, irq()->spi->spi3, spi3_rxne_callback, spi3_txe_callback, spi3_ovr_callback, spi3_modf_callback, spi3_crcerr_callback, spi3_fre_callback); }
void SPI4_IRQHandler(void) { dispatch_spi(SPI4, irq()->spi->spi4, spi4_rxne_callback, spi4_txe_callback, spi4_ovr_callback, spi4_modf_callback, spi4_crcerr_callback, spi4_fre_callback); }
/* DMA1 & DMA2 Streams 0..7 */
static inline void dispatch_dma_stream(volatile uint32_t *isr_reg, volatile uint32_t *ifcr_reg,
uint8_t shift, DMA_Stream_TypeDef *stream, irq_dma_stream_t *evt,
void (*tc)(void), void (*ht)(void), void (*te)(void), void (*dme)(void), void (*fe)(void))
{
	uint32_t isr = (*isr_reg >> shift) & 0x3DU;
	uint32_t cr  = stream->CR;
	uint32_t fcr = stream->FCR;
	if ((isr & DMA_LISR_TCIF0) && (cr & DMA_SxCR_TCIE)) {
		*ifcr_reg = (DMA_LIFCR_CTCIF0 << shift);
		if (evt->tc) evt->tc(); else tc();
	}
	if ((isr & DMA_LISR_HTIF0) && (cr & DMA_SxCR_HTIE)) {
		*ifcr_reg = (DMA_LIFCR_CHTIF0 << shift);
		if (evt->ht) evt->ht(); else ht();
	}
	if ((isr & DMA_LISR_TEIF0) && (cr & DMA_SxCR_TEIE)) {
		*ifcr_reg = (DMA_LIFCR_CTEIF0 << shift);
		if (evt->te) evt->te(); else te();
	}
	if ((isr & DMA_LISR_DMEIF0) && (cr & DMA_SxCR_DMEIE)) {
		*ifcr_reg = (DMA_LIFCR_CDMEIF0 << shift);
		if (evt->dme) evt->dme(); else dme();
	}
	if ((isr & DMA_LISR_FEIF0) && (fcr & DMA_SxFCR_FEIE)) {
		*ifcr_reg = (DMA_LIFCR_CFEIF0 << shift);
		if (evt->fe) evt->fe(); else fe();
	}
}
void DMA1_Stream0_IRQHandler(void) {
	dispatch_dma_stream(&DMA1->LISR, &DMA1->LIFCR, 0U, DMA1_Stream0, irq()->dma->dma1->stream0,
	dma1_stream0_tc_callback, dma1_stream0_ht_callback, dma1_stream0_te_callback, dma1_stream0_dme_callback, dma1_stream0_fe_callback);
}
void DMA1_Stream1_IRQHandler(void) {
	dispatch_dma_stream(&DMA1->LISR, &DMA1->LIFCR, 6U, DMA1_Stream1, irq()->dma->dma1->stream1,
	dma1_stream1_tc_callback, dma1_stream1_ht_callback, dma1_stream1_te_callback, dma1_stream1_dme_callback, dma1_stream1_fe_callback);
}
void DMA1_Stream2_IRQHandler(void) {
	dispatch_dma_stream(&DMA1->LISR, &DMA1->LIFCR, 16U, DMA1_Stream2, irq()->dma->dma1->stream2,
	dma1_stream2_tc_callback, dma1_stream2_ht_callback, dma1_stream2_te_callback, dma1_stream2_dme_callback, dma1_stream2_fe_callback);
}
void DMA1_Stream3_IRQHandler(void) {
	dispatch_dma_stream(&DMA1->LISR, &DMA1->LIFCR, 22U, DMA1_Stream3, irq()->dma->dma1->stream3,
	dma1_stream3_tc_callback, dma1_stream3_ht_callback, dma1_stream3_te_callback, dma1_stream3_dme_callback, dma1_stream3_fe_callback);
}
void DMA1_Stream4_IRQHandler(void) {
	dispatch_dma_stream(&DMA1->HISR, &DMA1->HIFCR, 0U, DMA1_Stream4, irq()->dma->dma1->stream4,
	dma1_stream4_tc_callback, dma1_stream4_ht_callback, dma1_stream4_te_callback, dma1_stream4_dme_callback, dma1_stream4_fe_callback);
}
void DMA1_Stream5_IRQHandler(void) {
	dispatch_dma_stream(&DMA1->HISR, &DMA1->HIFCR, 6U, DMA1_Stream5, irq()->dma->dma1->stream5,
	dma1_stream5_tc_callback, dma1_stream5_ht_callback, dma1_stream5_te_callback, dma1_stream5_dme_callback, dma1_stream5_fe_callback);
}
void DMA1_Stream6_IRQHandler(void) {
	dispatch_dma_stream(&DMA1->HISR, &DMA1->HIFCR, 16U, DMA1_Stream6, irq()->dma->dma1->stream6,
	dma1_stream6_tc_callback, dma1_stream6_ht_callback, dma1_stream6_te_callback, dma1_stream6_dme_callback, dma1_stream6_fe_callback);
}
void DMA1_Stream7_IRQHandler(void) {
	dispatch_dma_stream(&DMA1->HISR, &DMA1->HIFCR, 22U, DMA1_Stream7, irq()->dma->dma1->stream7,
	dma1_stream7_tc_callback, dma1_stream7_ht_callback, dma1_stream7_te_callback, dma1_stream7_dme_callback, dma1_stream7_fe_callback);
}
void DMA2_Stream0_IRQHandler(void) {
	dispatch_dma_stream(&DMA2->LISR, &DMA2->LIFCR, 0U, DMA2_Stream0, irq()->dma->dma2->stream0,
	dma2_stream0_tc_callback, dma2_stream0_ht_callback, dma2_stream0_te_callback, dma2_stream0_dme_callback, dma2_stream0_fe_callback);
}
void DMA2_Stream1_IRQHandler(void) {
	dispatch_dma_stream(&DMA2->LISR, &DMA2->LIFCR, 6U, DMA2_Stream1, irq()->dma->dma2->stream1,
	dma2_stream1_tc_callback, dma2_stream1_ht_callback, dma2_stream1_te_callback, dma2_stream1_dme_callback, dma2_stream1_fe_callback);
}
void DMA2_Stream2_IRQHandler(void) {
	dispatch_dma_stream(&DMA2->LISR, &DMA2->LIFCR, 16U, DMA2_Stream2, irq()->dma->dma2->stream2,
	dma2_stream2_tc_callback, dma2_stream2_ht_callback, dma2_stream2_te_callback, dma2_stream2_dme_callback, dma2_stream2_fe_callback);
}
void DMA2_Stream3_IRQHandler(void) {
	dispatch_dma_stream(&DMA2->LISR, &DMA2->LIFCR, 22U, DMA2_Stream3, irq()->dma->dma2->stream3,
	dma2_stream3_tc_callback, dma2_stream3_ht_callback, dma2_stream3_te_callback, dma2_stream3_dme_callback, dma2_stream3_fe_callback);
}
void DMA2_Stream4_IRQHandler(void) {
	dispatch_dma_stream(&DMA2->HISR, &DMA2->HIFCR, 0U, DMA2_Stream4, irq()->dma->dma2->stream4,
	dma2_stream4_tc_callback, dma2_stream4_ht_callback, dma2_stream4_te_callback, dma2_stream4_dme_callback, dma2_stream4_fe_callback);
}
void DMA2_Stream5_IRQHandler(void) {
	dispatch_dma_stream(&DMA2->HISR, &DMA2->HIFCR, 6U, DMA2_Stream5, irq()->dma->dma2->stream5,
	dma2_stream5_tc_callback, dma2_stream5_ht_callback, dma2_stream5_te_callback, dma2_stream5_dme_callback, dma2_stream5_fe_callback);
}
void DMA2_Stream6_IRQHandler(void) {
	dispatch_dma_stream(&DMA2->HISR, &DMA2->HIFCR, 16U, DMA2_Stream6, irq()->dma->dma2->stream6,
	dma2_stream6_tc_callback, dma2_stream6_ht_callback, dma2_stream6_te_callback, dma2_stream6_dme_callback, dma2_stream6_fe_callback);
}
void DMA2_Stream7_IRQHandler(void) {
	dispatch_dma_stream(&DMA2->HISR, &DMA2->HIFCR, 22U, DMA2_Stream7, irq()->dma->dma2->stream7,
	dma2_stream7_tc_callback, dma2_stream7_ht_callback, dma2_stream7_te_callback, dma2_stream7_dme_callback, dma2_stream7_fe_callback);
}
/* ADC1, ADC2, ADC3 */
static inline void dispatch_adc(ADC_TypeDef *ADCx, irq_adc_event_t *evt,
void (*eoc)(void), void (*jeoc)(void), void (*awd)(void), void (*ovr)(void))
{
	uint32_t sr = ADCx->SR, cr1 = ADCx->CR1;
	if ((sr & ADC_SR_EOC) && (cr1 & ADC_CR1_EOCIE)) {
		ADCx->SR = ~ADC_SR_EOC;
		if (evt->eoc) evt->eoc(); else eoc();
	}
	if ((sr & ADC_SR_JEOC) && (cr1 & ADC_CR1_JEOCIE)) {
		ADCx->SR = ~ADC_SR_JEOC;
		if (evt->jeoc) evt->jeoc(); else jeoc();
	}
	if ((sr & ADC_SR_AWD) && (cr1 & ADC_CR1_AWDIE)) {
		ADCx->SR = ~ADC_SR_AWD;
		if (evt->awd) evt->awd(); else awd();
	}
	if ((sr & ADC_SR_OVR) && (cr1 & ADC_CR1_OVRIE)) {
		ADCx->SR = ~ADC_SR_OVR;
		if (evt->overrun) evt->overrun(); else ovr();
	}
}
void ADC_IRQHandler(void)
{
	dispatch_adc(ADC1, irq()->adc->adc1, adc1_eoc_callback, adc1_jeoc_callback, adc1_awd_callback, adc1_overrun_callback);
	dispatch_adc(ADC2, irq()->adc->adc2, adc2_eoc_callback, adc2_jeoc_callback, adc2_awd_callback, adc2_overrun_callback);
	dispatch_adc(ADC3, irq()->adc->adc3, adc3_eoc_callback, adc3_jeoc_callback, adc3_awd_callback, adc3_overrun_callback);
}
/* CAN1 & CAN2 */
void CAN1_TX_IRQHandler(void) {
	if ((CAN1->TSR & (CAN_TSR_RQCP0 | CAN_TSR_RQCP1 | CAN_TSR_RQCP2)) && (CAN1->IER & CAN_IER_TMEIE)) {
		if (irq()->can->can1->tx) irq()->can->can1->tx(); else can1_tx_callback();
	}
}
void CAN1_RX0_IRQHandler(void) {
	if ((CAN1->RF0R & CAN_RF0R_FMP0) && (CAN1->IER & CAN_IER_FMPIE0)) {
		if (irq()->can->can1->rx0) irq()->can->can1->rx0(); else can1_rx0_callback();
	}
}
void CAN1_RX1_IRQHandler(void) {
	if ((CAN1->RF1R & CAN_RF1R_FMP1) && (CAN1->IER & CAN_IER_FMPIE1)) {
		if (irq()->can->can1->rx1) irq()->can->can1->rx1(); else can1_rx1_callback();
	}
}
void CAN1_SCE_IRQHandler(void) {
	if ((CAN1->MSR & CAN_MSR_ERRI) && (CAN1->IER & CAN_IER_ERRIE)) {
		CAN1->MSR = CAN_MSR_ERRI;
		if (irq()->can->can1->sce) irq()->can->can1->sce(); else can1_sce_callback();
	}
}
void CAN2_TX_IRQHandler(void) {
	if ((CAN2->TSR & (CAN_TSR_RQCP0 | CAN_TSR_RQCP1 | CAN_TSR_RQCP2)) && (CAN2->IER & CAN_IER_TMEIE)) {
		if (irq()->can->can2->tx) irq()->can->can2->tx(); else can2_tx_callback();
	}
}
void CAN2_RX0_IRQHandler(void) {
	if ((CAN2->RF0R & CAN_RF0R_FMP0) && (CAN2->IER & CAN_IER_FMPIE0)) {
		if (irq()->can->can2->rx0) irq()->can->can2->rx0(); else can2_rx0_callback();
	}
}
void CAN2_RX1_IRQHandler(void) {
	if ((CAN2->RF1R & CAN_RF1R_FMP1) && (CAN2->IER & CAN_IER_FMPIE1)) {
		if (irq()->can->can2->rx1) irq()->can->can2->rx1(); else can2_rx1_callback();
	}
}
void CAN2_SCE_IRQHandler(void) {
	if ((CAN2->MSR & CAN_MSR_ERRI) && (CAN2->IER & CAN_IER_ERRIE)) {
		CAN2->MSR = CAN_MSR_ERRI;
		if (irq()->can->can2->sce) irq()->can->can2->sce(); else can2_sce_callback();
	}
}
/* EXTI */
void EXTI0_IRQHandler(void) {
	if ((EXTI->PR & EXTI_PR_PR0) && (EXTI->IMR & EXTI_IMR_MR0)) {
		EXTI->PR = EXTI_PR_PR0;
		if (irq()->exti->line0) irq()->exti->line0(); else exti_line0_callback();
	}
}
void EXTI1_IRQHandler(void) {
	if ((EXTI->PR & EXTI_PR_PR1) && (EXTI->IMR & EXTI_IMR_MR1)) {
		EXTI->PR = EXTI_PR_PR1;
		if (irq()->exti->line1) irq()->exti->line1(); else exti_line1_callback();
	}
}
void EXTI2_IRQHandler(void) {
	if ((EXTI->PR & EXTI_PR_PR2) && (EXTI->IMR & EXTI_IMR_MR2)) {
		EXTI->PR = EXTI_PR_PR2;
		if (irq()->exti->line2) irq()->exti->line2(); else exti_line2_callback();
	}
}
void EXTI3_IRQHandler(void) {
	if ((EXTI->PR & EXTI_PR_PR3) && (EXTI->IMR & EXTI_IMR_MR3)) {
		EXTI->PR = EXTI_PR_PR3;
		if (irq()->exti->line3) irq()->exti->line3(); else exti_line3_callback();
	}
}
void EXTI4_IRQHandler(void) {
	if ((EXTI->PR & EXTI_PR_PR4) && (EXTI->IMR & EXTI_IMR_MR4)) {
		EXTI->PR = EXTI_PR_PR4;
		if (irq()->exti->line4) irq()->exti->line4(); else exti_line4_callback();
	}
}
void EXTI9_5_IRQHandler(void) {
	uint32_t mask = (EXTI_PR_PR5 | EXTI_PR_PR6 | EXTI_PR_PR7 | EXTI_PR_PR8 | EXTI_PR_PR9);
	uint32_t pr = EXTI->PR & EXTI->IMR & mask;
	if (pr != 0U) {
		EXTI->PR = pr;
		if (irq()->exti->line5_9) irq()->exti->line5_9(); else exti_line5_9_callback();
	}
}
void EXTI15_10_IRQHandler(void) {
	uint32_t mask = (EXTI_PR_PR10 | EXTI_PR_PR11 | EXTI_PR_PR12 | EXTI_PR_PR13 | EXTI_PR_PR14 | EXTI_PR_PR15);
	uint32_t pr = EXTI->PR & EXTI->IMR & mask;
	if (pr != 0U) {
		EXTI->PR = pr;
		if (irq()->exti->line10_15) irq()->exti->line10_15(); else exti_line10_15_callback();
	}
}
/* RTC */
void RTC_Alarm_IRQHandler(void)
{
	uint32_t isr    = RTC->ISR;
	uint32_t cr     = RTC->CR;
	uint8_t  exti17 = 0U;
	if ((isr & RTC_ISR_ALRAF) && (cr & RTC_CR_ALRAIE)) {
		RTC->ISR = ~(RTC_ISR_ALRAF | RTC_ISR_INIT) | (isr & RTC_ISR_INIT);
		exti17 = 1U;
		if (irq()->rtc->AlarmA) irq()->rtc->AlarmA(); else rtc_alarma_callback();
	}
	if ((isr & RTC_ISR_ALRBF) && (cr & RTC_CR_ALRBIE)) {
		RTC->ISR = ~(RTC_ISR_ALRBF | RTC_ISR_INIT) | (isr & RTC_ISR_INIT);
		exti17 = 1U;
		if (irq()->rtc->AlarmB) irq()->rtc->AlarmB(); else rtc_alarmb_callback();
	}
	if (exti17 != 0U) {
		EXTI->PR = EXTI_PR_PR17;
		(void)EXTI->PR;
	}
}
void RTC_WKUP_IRQHandler(void)
{
	uint32_t isr = RTC->ISR;
	uint32_t cr  = RTC->CR;
	if ((isr & RTC_ISR_WUTF) && (cr & RTC_CR_WUTIE)) {
		RTC->ISR = ~(RTC_ISR_WUTF | RTC_ISR_INIT) | (isr & RTC_ISR_INIT);
		EXTI->PR = EXTI_PR_PR22;
		(void)EXTI->PR;
		if (irq()->rtc->WakeUp) irq()->rtc->WakeUp(); else rtc_wakeup_callback();
	}
}
void TAMP_STAMP_IRQHandler(void)
{
	uint32_t isr    = RTC->ISR;
	uint32_t cr     = RTC->CR;
	uint32_t tafcr  = RTC->TAFCR;
	uint8_t  exti21 = 0U;
	if (((isr & RTC_ISR_TSF) || (isr & RTC_ISR_TSOVF)) && (cr & RTC_CR_TSIE)) {
		RTC->ISR = ~(RTC_ISR_TSF | RTC_ISR_TSOVF | RTC_ISR_INIT) | (isr & RTC_ISR_INIT);
		exti21 = 1U;
		if (irq()->rtc->TimeStamp) irq()->rtc->TimeStamp(); else rtc_timestamp_callback();
	}
	if ((isr & RTC_ISR_TAMP1F) && (tafcr & RTC_TAFCR_TAMPIE)) {
		RTC->ISR = ~(RTC_ISR_TAMP1F | RTC_ISR_INIT) | (isr & RTC_ISR_INIT);
		exti21 = 1U;
		if (irq()->rtc->Tamper) irq()->rtc->Tamper(); else rtc_tamper_callback();
	}
	if (exti21 != 0U) {
		EXTI->PR = EXTI_PR_PR21;
		(void)EXTI->PR;
	}
}

/*** EOF ***/

