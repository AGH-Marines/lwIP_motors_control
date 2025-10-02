#include <stdio.h>
#include "pwm.h"
#include "stm32h7xx_hal.h"

extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim8;

static const uint32_t channels[] = {TIM_CHANNEL_1, TIM_CHANNEL_2, TIM_CHANNEL_3, TIM_CHANNEL_4, TIM_CHANNEL_1, TIM_CHANNEL_2};

void set_pwm_engines(uint8_t *data)
{
	float *data_f = (float *)(&data[2]);

	for (int i = 0; i < NUM_ENGINES ; ++i) {
		__HAL_TIM_SET_COMPARE((i >= 4) ? &htim8 : &htim1, channels[i], (int32_t)(data_f[i] * (float)DELTA) + (int32_t)STOP_ENGINE);
	}
}

void emergency_stop(uint8_t *data)
{
	for (int i = 0; i < NUM_ENGINES ; ++i) {
		__HAL_TIM_SET_COMPARE((i >= 4) ? &htim8 : &htim1, channels[i], STOP_ENGINE);
	}
}

void pwm_init(void)
{
	for (int i = 0; i < NUM_ENGINES ; ++i) {
		HAL_TIM_PWM_Start((i >= 4) ? &htim8 : &htim1, channels[i]);
	}

	for (int i = 0; i < NUM_ENGINES ; ++i) {
		__HAL_TIM_SET_COMPARE((i >= 4) ? &htim8 : &htim1, channels[i], STOP_ENGINE);
	}
}
