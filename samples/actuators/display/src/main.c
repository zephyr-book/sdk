/************************************************************************
 * @file main.c
 *
 * @brief ZBook Display sample: shows the ZBook logo, then cycles through shapes and text.
 * @author João Matheus Nascimento Dias (joao.dias@edge.ufal.br)
 * @version 0.1
 * @date 27/10/2026
 *
 * @copyright Centro de Inovação EDGE 2026. Todos os direitos reservados.
 *
 ***********************************************************************/

#include "actuators/zbook_display.h"

#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/__assert.h>

#define FRAME_TIME_MS 3000

#define SSD1306_CTRL_CMD 0x00
#define SSD1306_CMD_NOP  0xE3

static const struct i2c_dt_spec display_i2c = I2C_DT_SPEC_GET(DT_CHOSEN(zephyr_display));

static void assert_display_ready(void)
{
	const uint8_t nop[] = {SSD1306_CTRL_CMD, SSD1306_CMD_NOP};
	int ret;

	__ASSERT(device_is_ready(display_i2c.bus), "Display I2C bus not ready");

	ret = i2c_write_dt(&display_i2c, nop, sizeof(nop));
	__ASSERT(ret == 0, "Display did not ACK on I2C (%d)", ret);
	ARG_UNUSED(ret);
}

static void draw_circles_frame(void)
{
	zbook_display_clear();

	zbook_display_set_draw_mode(ZBOOK_DISPLAY_PIXEL_WHITE);
	for (uint8_t radius = 28; radius <= 30; radius++) {
		zbook_display_draw_circle(CONFIG_ZBOOK_INTERFACE_DISPLAY_VISIBLE_W / 2,
					  CONFIG_ZBOOK_INTERFACE_DISPLAY_VISIBLE_H / 2, radius);
	}

	zbook_display_set_draw_mode(ZBOOK_DISPLAY_PIXEL_INVERT);
	zbook_display_print((const uint8_t *)"Hello, World!", 27, 11, FONT_SIZE_10, 1);
	zbook_display_set_draw_mode(ZBOOK_DISPLAY_PIXEL_WHITE);

	zbook_display_flush();
}

static void draw_shapes_frame(void)
{
	zbook_display_clear();

	zbook_display_draw_rect(0, 0, CONFIG_ZBOOK_INTERFACE_DISPLAY_VISIBLE_H - 1,
				CONFIG_ZBOOK_INTERFACE_DISPLAY_VISIBLE_W - 1, false);
	zbook_display_draw_rect(8, 8, 20, 30, true);
	zbook_display_draw_line(48, 8, 118, 28);
	zbook_display_draw_line(48, 28, 118, 8);

	zbook_display_print((const uint8_t *)"ZBook Interface", 36, 8, FONT_SIZE_7, 1);
	zbook_display_print((const uint8_t *)"Display", 46, 8, FONT_SIZE_7, 2);

	zbook_display_flush();
}

int main(void)
{
	zbook_display_init();
	assert_display_ready();

	while (true) {
		draw_circles_frame();
		k_msleep(FRAME_TIME_MS);

		draw_shapes_frame();
		k_msleep(FRAME_TIME_MS);
	}

	return 0;
}
