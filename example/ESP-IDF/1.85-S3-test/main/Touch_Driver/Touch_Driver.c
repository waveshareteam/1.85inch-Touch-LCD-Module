#include "Touch_Driver.h"

bool touch_test_done = false;
esp_lcd_touch_handle_t touch_handle = NULL;
i2c_master_bus_handle_t i2c_bus_handle = NULL;


esp_err_t Touch_Init(void)
{

    i2c_master_bus_config_t i2c_mst_config = {};
    i2c_mst_config.clk_source = I2C_CLK_SRC_DEFAULT;
    i2c_mst_config.i2c_port = (i2c_port_num_t)EXAMPLE_TOUCH_I2C_NUM;
    i2c_mst_config.scl_io_num = EXAMPLE_TOUCH_I2C_SCL;
    i2c_mst_config.sda_io_num = EXAMPLE_TOUCH_I2C_SDA;
    i2c_mst_config.glitch_ignore_cnt = 7;
    i2c_mst_config.flags.enable_internal_pullup = 1;
    ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_mst_config, &i2c_bus_handle));

    esp_lcd_panel_io_handle_t touch_io_handle = NULL;
    esp_lcd_panel_io_i2c_config_t touch_io_config = {};
    touch_io_config.dev_addr = ESP_LCD_TOUCH_IO_I2C_CST816S_ADDRESS,
    touch_io_config.control_phase_bytes = 1;
    touch_io_config.dc_bit_offset = 0;
    touch_io_config.lcd_cmd_bits = 8;
    touch_io_config.flags.disable_control_phase = 1;
    touch_io_config.scl_speed_hz = 400 * 1000;

    /* Touch IO handle */
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(i2c_bus_handle, &touch_io_config, &touch_io_handle));
    esp_lcd_touch_config_t tp_cfg = {};
    tp_cfg.x_max = EXAMPLE_LCD_HEIGHT;          
    tp_cfg.y_max = EXAMPLE_LCD_WIDTH;          
    tp_cfg.rst_gpio_num = EXAMPLE_TOUCH_GPIO_RST;
    tp_cfg.int_gpio_num = EXAMPLE_TOUCH_GPIO_INT;
    tp_cfg.flags.swap_xy = 0;
    tp_cfg.flags.mirror_x = 0;
    tp_cfg.flags.mirror_y = 0;
    return esp_lcd_touch_new_i2c_cst816s(touch_io_handle, &tp_cfg, &touch_handle);
}


