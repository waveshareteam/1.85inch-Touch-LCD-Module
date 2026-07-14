#ifndef LVGL_DRIVER_H  
#define LVGL_DRIVER_H

#include "esp_lvgl_port.h"
#include "ST77916.h"
#include "Touch_Driver.h"
#include "driver/i2c_master.h"
#include "driver/spi_master.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_check.h"

extern lv_display_t *lvgl_disp;
extern lv_indev_t *lvgl_touch_indev;

esp_err_t LVGL_Init(void);

#endif  