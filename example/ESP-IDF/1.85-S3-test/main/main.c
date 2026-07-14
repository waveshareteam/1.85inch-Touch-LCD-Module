#include "ST77916.h"
#include "Touch_Driver.h"
#include "LVGL_Driver.h"

LV_IMG_DECLARE(img1);
LV_IMG_DECLARE(img2);

static lv_obj_t *img1_obj;
static lv_obj_t *img2_obj;
static uint8_t image_index;

static void image_gesture_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) != LV_EVENT_GESTURE) {
        return;
    }

    lv_indev_t *indev = lv_indev_get_act();
    if (indev == NULL) {
        return;
    }

    lv_dir_t direction = lv_indev_get_gesture_dir(indev);
    lv_indev_wait_release(indev);

    if (direction == LV_DIR_LEFT || direction == LV_DIR_RIGHT) {
        image_index = (image_index + 1) % 2;
        if (image_index == 0) {
            lv_obj_clear_flag(img1_obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_add_flag(img2_obj, LV_OBJ_FLAG_HIDDEN);
        } else {
            lv_obj_add_flag(img1_obj, LV_OBJ_FLAG_HIDDEN);
            lv_obj_clear_flag(img2_obj, LV_OBJ_FLAG_HIDDEN);
        }
        ESP_LOGI("SWIPE", "%s -> img%d",
                 direction == LV_DIR_LEFT ? "left" : "right", image_index + 1);
    }
}

static void image_swipe_page_create(void)
{
    lv_obj_t *album = lv_obj_create(lv_scr_act());
    lv_obj_set_size(album, LV_HOR_RES, LV_VER_RES);
    lv_obj_center(album);
    lv_obj_clear_flag(album, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_pad_all(album, 0, 0);
    lv_obj_set_style_border_width(album, 0, 0);

    img1_obj = lv_img_create(album);
    lv_img_set_src(img1_obj, &img1);
    lv_obj_center(img1_obj);
    lv_obj_clear_flag(img1_obj, LV_OBJ_FLAG_SCROLLABLE);

    img2_obj = lv_img_create(album);
    lv_img_set_src(img2_obj, &img2);
    lv_obj_center(img2_obj);
    lv_obj_clear_flag(img2_obj, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(img2_obj, LV_OBJ_FLAG_HIDDEN);

    image_index = 0;
    lv_obj_add_event_cb(lv_scr_act(), image_gesture_cb, LV_EVENT_GESTURE, NULL);
}

void app_main(void)
{
    LCD_Init();
    Touch_Init();
    LVGL_Init();

    image_swipe_page_create();

    while (1) {
        lv_timer_handler();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
