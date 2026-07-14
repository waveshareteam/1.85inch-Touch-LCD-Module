#include "ST77916.h"
#include "Touch_Driver.h"
#include "LVGL_Driver.h"
#include "lv_demos.h"

// 1. 主页面 - 红色背景
void main_page_red(void)
{
    // 获取当前屏幕
    lv_obj_t *scr = lv_scr_act();

    // 设置红色背景
    lv_obj_set_style_bg_color(scr, lv_color_make(255, 0, 0), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
}

// 2. 主页面 - 绿色背景
void main_page_green(void)
{
    // 获取当前屏幕
    lv_obj_t *scr = lv_scr_act();

    // 设置绿色背景
    lv_obj_set_style_bg_color(scr, lv_color_make(0, 255, 0), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
}

// 3. 主页面 - 蓝色背景
void main_page_blue(void)
{
    // 获取当前屏幕
    lv_obj_t *scr = lv_scr_act();

    // 设置蓝色背景
    lv_obj_set_style_bg_color(scr, lv_color_make(0, 0, 255), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
}

// 4. 主页面 - 黄色背景
void main_page_yellow(void)
{
    // 获取当前屏幕
    lv_obj_t *scr = lv_scr_act();

    // 设置黄色背景
    lv_obj_set_style_bg_color(scr, lv_color_make(255, 255, 0), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
}

void app_main(void)
{
    LCD_Init();
    Touch_Init();
    LVGL_Init();

    // 红
    main_page_red();
    lv_timer_handler();
    vTaskDelay(pdMS_TO_TICKS(1000));

    // 绿
    main_page_green();
    lv_timer_handler();
    vTaskDelay(pdMS_TO_TICKS(1000));

    // 蓝
    main_page_blue();
    lv_timer_handler();
    vTaskDelay(pdMS_TO_TICKS(1000));

    // 黄
    main_page_yellow();
    lv_timer_handler();
    vTaskDelay(pdMS_TO_TICKS(1000));

    // lv_obj_clean(lv_scr_act());
    // 加载demo控件
    lv_demo_widgets();
    // lv_demo_music();

    while (1)
    {
        lv_timer_handler();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
