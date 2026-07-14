idf_component_register(
                         SRCS 
                              "./main.c" 
                              "./LCD_Driver/esp_lcd_st77916/esp_lcd_st77916.c" 
                              "./LCD_Driver/ST77916.c"
                              "./Touch_Driver/Touch_Driver.c"        
                              "./LVGL_Driver/LVGL_Driver.c"
                              "./images/img1.c"
                              "./images/img2.c"

                         INCLUDE_DIRS 
                              "./LCD_Driver/esp_lcd_st77916" 
                              "./LCD_Driver" 
                              "./Touch_Driver"
                              "./LVGL_Driver" 
                              "."
                       )
