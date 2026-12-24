/*
 * Novatek NT51021 + BOE 1200x1920 DSI video-mode panel (Lenovo Tab3 10 Plus TB3-X70F/L).
 *
 * Reconstructed from the stock 3.18.19 kernel image of this tablet (function and data
 * recovered by disassembly, no vendor source available). Every value below is taken from
 * the stock binary's lcm_get_params / lcm_init / lcm_suspend / lcm_resume for the driver named
 * "nt51021_fhd_dsi_vdo_boe"; nothing is guessed. Stock sets only the fields below; all others are zero.
 */
#include <linux/string.h>
#include <linux/kernel.h>
#include <linux/gpio.h>
#include "lcm_drv.h"

#define FRAME_WIDTH	(1200)
#define FRAME_HEIGHT	(1920)

/* gpiolib numbers used by the stock driver (panel power / enable lines) */
#define LCM_GPIO_A	83
#define LCM_GPIO_B	146
#define LCM_GPIO_C	147

static LCM_UTIL_FUNCS lcm_util = {0};

#define MDELAY(n)	(lcm_util.mdelay(n))
#define dsi_set_cmdq(pdata, queue_size, force_update) \
	lcm_util.dsi_set_cmdq(pdata, queue_size, force_update)

static void lcm_gpio_out(unsigned int gpio, unsigned int value)
{
	/* stock: gpio_direction_output() then gpio_set_value() */
	gpio_direction_output(gpio, value);
	gpio_set_value(gpio, value);
}

/* DCS short write, 1 parameter: data_array = (val << 24) | (reg << 16) | 0x1500 */
static void lcm_write1(unsigned char reg, unsigned char val)
{
	unsigned int data_array[1];

	data_array[0] = ((unsigned int)val << 24) | ((unsigned int)reg << 16) | 0x1500;
	dsi_set_cmdq(data_array, 1, 1);
}

static void lcm_set_util_funcs(const LCM_UTIL_FUNCS *util)
{
	memcpy(&lcm_util, util, sizeof(LCM_UTIL_FUNCS));
}

static void lcm_get_params(LCM_PARAMS *params)
{
	memset(params, 0, sizeof(LCM_PARAMS));

	params->type = LCM_TYPE_DSI;
	params->width = FRAME_WIDTH;
	params->height = FRAME_HEIGHT;

	params->dsi.mode = BURST_VDO_MODE;
	params->dsi.LANE_NUM = LCM_FOUR_LANE;
	params->dsi.data_format.format = LCM_DSI_FORMAT_RGB888;
	params->dsi.PS = LCM_PACKED_PS_24BIT_RGB888;
	params->dsi.word_count = FRAME_WIDTH * 3;	/* 3600 */

	params->dsi.vertical_sync_active = 1;
	params->dsi.vertical_backporch = 14;
	params->dsi.vertical_frontporch = 11;
	params->dsi.vertical_active_line = FRAME_HEIGHT;

	params->dsi.horizontal_sync_active = 1;
	params->dsi.horizontal_backporch = 32;
	params->dsi.horizontal_frontporch = 60;
	params->dsi.horizontal_active_pixel = FRAME_WIDTH;

	params->dsi.PLL_CLOCK = 451;
	params->dsi.ssc_disable = 1;
	params->dsi.cont_clock = 1;

	/* stock also writes 1 at struct offset 700, which is edp_panel in this header layout */
	params->dsi.edp_panel = 1;
}

static void lcm_init(void)
{
	lcm_gpio_out(LCM_GPIO_A, 1);
	lcm_gpio_out(LCM_GPIO_B, 1);
	lcm_gpio_out(LCM_GPIO_C, 1);
	MDELAY(120);

	/* register, value (exact order from stock) */
	lcm_write1(0x8F, 0xA5);
	lcm_write1(0x83, 0xAA);
	lcm_write1(0x84, 0x11);
	lcm_write1(0xA9, 0x4B);
	lcm_write1(0x83, 0x00);
	lcm_write1(0x84, 0x00);
	lcm_write1(0x97, 0x00);
	lcm_write1(0x85, 0x04);
	lcm_write1(0x86, 0x08);
	lcm_write1(0x9C, 0x10);
	lcm_write1(0x11, 0x00);
	lcm_write1(0x8F, 0x00);
}

static void lcm_suspend(void)
{
	/* DCS long write, 2 bytes: 0x10 0x00 */
	unsigned int data_array[2];

	data_array[0] = 0x00023902;
	data_array[1] = 0x00000010;
	dsi_set_cmdq(data_array, 2, 1);
	MDELAY(20);

	lcm_gpio_out(LCM_GPIO_A, 0);
	lcm_gpio_out(LCM_GPIO_B, 0);
	lcm_gpio_out(LCM_GPIO_C, 0);
	MDELAY(120);
}

static void lcm_resume(void)
{
	lcm_init();
}

LCM_DRIVER nt51021_fhd_dsi_vdo_boe_lcm_drv = {
	.name		= "nt51021_fhd_dsi_vdo_boe",
	.set_util_funcs	= lcm_set_util_funcs,
	.get_params	= lcm_get_params,
	.init		= lcm_init,
	.suspend	= lcm_suspend,
	.resume		= lcm_resume,
};
