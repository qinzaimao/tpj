/*
 * Copyright 2026 NXP
 * NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
 * accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
 * activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
 * comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
 * terms, then you may not retain, install, activate or otherwise use the software.
 */

#include "lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "widgets_init.h"
#include "custom.h"
#include "D:\new_SDK\tpj\luban-lite-master\application\rt-thread\helloworld\main.h"

#define NO_SHOW_OBJ(obj) lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN) // 隐藏箭头
#define SHOW_OBJ(obj) lv_obj_clear_flag(obj, LV_OBJ_FLAG_HIDDEN)  // 显示箭头

lv_timer_t *get_time_timer = NULL;
lv_timer_t *img_timer = NULL;
lv_timer_t *key_timer = NULL;
lv_timer_t *update_timer = NULL;

static uint16_t cnt = 0;

static void img_callback(lv_timer_t *timer)
{
    if (!img_in_data)
        return;

    // ===================== 【关键】先手动刷新滚动文本，避免卡顿 =====================
    if (guider_ui.screen_home_label_welcome != NULL)
    {
        lv_obj_update_layout(guider_ui.screen_home_label_welcome);
        // lv_refr_now(NULL);
    }

    const char *ext = ".jpg";
    static uint8_t image_cnt_temp = 1;
    char current_image_path[50];
    char temp_path[30];
    sprintf(temp_path, "%s%d.png", "data/pic", image_cnt_temp);
    if (access(temp_path, 0) == 0)
        ext = ".png";
    else
    {
        sprintf(temp_path, "%s%d.jpg", "data/pic", image_cnt_temp);
        if (access(temp_path, 0) == 0)
            ext = ".jpg";
    }
    sprintf(current_image_path, "L:%s%d%s", "data/pic", image_cnt_temp, ext);

    if (++image_cnt_temp >= update_pic_cnt)
        image_cnt_temp = 0;

    lv_image_cache_drop(lv_img_get_src(guider_ui.screen_home_img_1));

    // ===================== 再刷新图片 =====================
    lv_img_set_src(guider_ui.screen_home_img_1, current_image_path);
    lv_image_set_inner_align(guider_ui.screen_home_img_1, LV_IMAGE_ALIGN_STRETCH);
}

static void get_time_callback(lv_timer_t *timer)
{
    static const char *week_day[7] = {"星期日", "星期一", "星期二", "星期三", "星期四", "星期五", "星期六"};
    time_t now;
    struct tm *local_time;
    lv_obj_update_layout(guider_ui.screen_home_label_welcome);
    now = time(NULL);
    local_time = localtime(&now);
    lv_label_set_text_fmt(guider_ui.screen_home_label_time, "%04d-%02d-%02d\n%s\n%02d:%02d:%02d",
                          local_time->tm_year + 1900, local_time->tm_mon + 1, local_time->tm_mday,
                          week_day[local_time->tm_wday],
                          local_time->tm_hour, local_time->tm_min, local_time->tm_sec);
    //
    lv_label_set_text_fmt(guider_ui.screen_home_label_floor, "%d", cnt++);
    if (cnt > 99)
        cnt = 0;
    lv_obj_invalidate(guider_ui.screen_home_label_floor);
    lv_obj_invalidate(guider_ui.screen_home_label_time);
}

static void update_callback(lv_timer_t *timer)
{
    static uint8_t arrow_temp = 10;
    static uint8_t update_temp = 10;
    /********************************更新文本状态**********************/
    if (update_temp != update_state)
    {
        update_temp = update_state;
        if (update_state == UPDATE_NONE)
        {
            lv_label_set_text(guider_ui.screen_home_label_update, " ");
        }
        else if (update_state == UPDATE_RENEW)
        {
            lv_label_set_text(guider_ui.screen_home_label_update, "请重新插拔SD卡");
        }
        else if (update_state == UPDATE_CONNECT)
        {
            lv_label_set_text(guider_ui.screen_home_label_update, "更新完成");
        }
    }
    /********************************更新文本状态**********************/
    /********************************更新箭头状态**********************/
    if (uart_value.uart_recive_flag)
    {
        uart_value.uart_recive_flag = false;

        if (arrow_temp != uart_value.arrow)
        {
            arrow_temp = uart_value.arrow;
            switch (arrow_temp)
            {
            case 0x00:
                SHOW_OBJ(guider_ui.screen_home_img_arrow);
                lv_image_set_src(guider_ui.screen_home_img_arrow, LVGL_PATH(arrow/up.png));
                break;
            case 0x01:
                SHOW_OBJ(guider_ui.screen_home_img_arrow);
                lv_image_set_src(guider_ui.screen_home_img_arrow, LVGL_PATH(arrow/down.png));
                break;
            default:
                NO_SHOW_OBJ(guider_ui.screen_home_img_arrow);
                break;
            }
        }
        /********************************更新箭头状态**********************/
        /********************************更新箭头闪烁状态**********************/
        if (arrow_temp <= 1)
        {
            if (uart_value.arrow_blink)
            {
                static bool arrow_blink_state = false;
                arrow_blink_state = !arrow_blink_state;
                if (arrow_blink_state)
                    SHOW_OBJ(guider_ui.screen_home_img_arrow);
                else
                    NO_SHOW_OBJ(guider_ui.screen_home_img_arrow);
            }
            else
            {
                SHOW_OBJ(guider_ui.screen_home_img_arrow);
            }
        }
        /********************************更新箭头闪烁状态**********************/
    }
}
static void key_callback(lv_timer_t *timer)
{
    if (!main_init_ok)
        return;
    static uint8_t home_num = 0;
    rt_err_t ret = RT_EOK;
    rt_uint32_t rx_num;

    ret = rt_mq_recv(key_mq, &rx_num, sizeof(rx_num), 0);
    if (ret == RT_EOK)
    {
        rt_kprintf("收到按键: %d\n", rx_num);

        // 在这里处理 LVGL 按键控制
        switch (rx_num)
        {
        case 1:
            if (page_num == PAGE_HOME && !home_num)
            {
                lv_timer_pause(get_time_timer);
                lv_timer_pause(img_timer);
                setup_scr_screen_set(&guider_ui);
                lv_scr_load_anim(guider_ui.screen_set, LV_SCR_LOAD_ANIM_NONE, 0, 0, true);
                home_num = 1;
            }
            else if (page_num == PAGE_SET)
            {
                home_num = home_num >= 5 ? 1 : home_num + 1;
            }
            update_selected_item(home_num);
            break;
        case 2:
            set_value_label(home_num, true);
            break;
        case 3:
            if (page_num == PAGE_HOME && !home_num)
            {
                lv_timer_pause(get_time_timer);
                lv_timer_pause(img_timer);
                setup_scr_screen_set(&guider_ui);
                lv_scr_load_anim(guider_ui.screen_set, LV_SCR_LOAD_ANIM_NONE, 0, 0, true);
                home_num = 6;
                update_selected_item(home_num);
            }
            else if (page_num == PAGE_SET)
            {
                setup_scr_screen_home(&guider_ui);
                lv_scr_load_anim(guider_ui.screen_home, LV_SCR_LOAD_ANIM_NONE, 0, 0, true);

                if (home_num != 6)
                {
                    time_t now;
                    rt_err_t temp = RT_EOK;
                    struct tm *local_time;
                    now = time(RT_NULL);
                    local_time = localtime(&now);
                    temp = set_date(MY_SET_VALUE.year + 2000, MY_SET_VALUE.month, MY_SET_VALUE.day);
                    if (temp != RT_EOK)
                        rt_kprintf("set RTC date failed");
                    // delay 1 ms for rtc sync
                    rt_thread_mdelay(1);
                    // set time with local timezone
                    temp = set_time(MY_SET_VALUE.hour, MY_SET_VALUE.minute, 0);
                    if (temp != RT_EOK)
                        rt_kprintf("set RTC time failed");
                }
                home_num = 0;
            }
            break;
        case 4:
            set_value_label(home_num, false);
            break;
        }
    }
}

FAKE_IMAGE_DECLARE(bg_dark);
void setup_scr_screen_video(lv_ui *ui)
{
    FAKE_IMAGE_INIT(bg_dark, 800, 480, 0, 0x00000000);
    // Write codes screen_video
    ui->screen_video = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_video, 800, 480);
    lv_obj_set_pos(ui->screen_video, 0, 0);
    lv_obj_set_scrollbar_mode(ui->screen_video, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_style_bg_img_src(ui->screen_video, FAKE_IMAGE_NAME(bg_dark), LV_PART_MAIN | LV_STATE_DEFAULT);
    // Write style for screen_video, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_video, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

    // The custom code of screen_video.

    // Update current screen layout.
    //  lv_obj_update_layout(ui->screen_video);
}

// FAKE_IMAGE_DECLARE(bg_dark);
void setup_scr_screen_home(lv_ui *ui)
{
    // FAKE_IMAGE_INIT(bg_dark, 800, 480, 0, 0x00000000);
    // Write codes screen_home
    ui->screen_home = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_home, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_home, LV_SCROLLBAR_MODE_OFF);
    // lv_obj_set_style_bg_img_src(ui->screen_home, FAKE_IMAGE_NAME(bg_dark), LV_PART_MAIN | LV_STATE_DEFAULT);

    // Write style for screen_home, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_home, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_home, lv_color_hex(0xc3c3c3), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_home, LV_GRAD_DIR_NONE, LV_PART_MAIN | LV_STATE_DEFAULT);

    // Write codes screen_home_img_bg
    ui->screen_home_img_bg = lv_image_create(ui->screen_home);
    lv_obj_set_pos(ui->screen_home_img_bg, 0, 0);
    lv_obj_set_size(ui->screen_home_img_bg, 800, 480);
    lv_obj_add_flag(ui->screen_home_img_bg, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_src(ui->screen_home_img_bg, LVGL_PATH(bg/bg_hor.jpg));
    lv_image_set_pivot(ui->screen_home_img_bg, 50, 50);
    lv_image_set_rotation(ui->screen_home_img_bg, 0);

    // Write style for screen_home_img_bg, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_home_img_bg, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_home_img_bg, 255, LV_PART_MAIN | LV_STATE_DEFAULT);

    // Write codes screen_home_img_arrow
    ui->screen_home_img_arrow = lv_image_create(ui->screen_home);
    lv_obj_set_pos(ui->screen_home_img_arrow, 36, 24);
    lv_obj_set_size(ui->screen_home_img_arrow, 160, 165);
    lv_obj_add_flag(ui->screen_home_img_arrow, LV_OBJ_FLAG_CLICKABLE);
    // lv_image_set_src(ui->screen_home_img_arrow, LVGL_PATH(arrow/up.png));
    lv_image_set_pivot(ui->screen_home_img_arrow, 50, 50);
    lv_image_set_rotation(ui->screen_home_img_arrow, 0);

    // Write style for screen_home_img_arrow, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_home_img_arrow, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_home_img_arrow, 255, LV_PART_MAIN | LV_STATE_DEFAULT);

    // Write codes screen_home_label_time
    ui->screen_home_label_time = lv_label_create(ui->screen_home);
    lv_obj_set_pos(ui->screen_home_label_time, 30, 354);
    lv_obj_set_size(ui->screen_home_label_time, 173, 84);
    lv_label_set_text(ui->screen_home_label_time, "2023-02-09\n星期一\n12:11:12");
    lv_label_set_long_mode(ui->screen_home_label_time, LV_LABEL_LONG_WRAP);
    // lv_obj_add_flag(ui->screen_home_label_time, LV_OBJ_FLAG_SNAP_TO_PIXEL); // ✅ 防卡顿
    // Write style for screen_home_label_time, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_label_time, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_label_time, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_label_time, lv_color_hex(0xd2f969), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_label_time, &lv_font_Dengb_22, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_label_time, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_label_time, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_label_time, 6, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_label_time, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_label_time, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_label_time, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_label_time, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_label_time, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_label_time, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_label_time, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

    // Write codes screen_home_label_floor
    ui->screen_home_label_floor = lv_label_create(ui->screen_home);
    lv_obj_set_pos(ui->screen_home_label_floor, 5, 222);
    lv_obj_set_size(ui->screen_home_label_floor, 223, 132);
    lv_label_set_text(ui->screen_home_label_floor, "12");
    lv_label_set_long_mode(ui->screen_home_label_floor, LV_LABEL_LONG_WRAP);
    // Write style for screen_home_label_floor, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_label_floor, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_label_floor, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_label_floor, lv_color_hex(0xd2f969), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_label_floor, &lv_font_FZYTK_130, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_label_floor, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_label_floor, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_label_floor, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_label_floor, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_label_floor, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_label_floor, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_label_floor, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_label_floor, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_label_floor, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_label_floor, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

    // Write codes screen_home_label_welcome
    ui->screen_home_label_welcome = lv_label_create(ui->screen_home);
    lv_obj_set_pos(ui->screen_home_label_welcome, 0, 446);
    lv_obj_set_size(ui->screen_home_label_welcome, 480, 34);

    lv_label_set_text(ui->screen_home_label_welcome, "图片机电梯欢迎您，感谢使用本电梯，电梯正在运行，请勿触碰电梯门，感谢配合    ");
    // lv_label_set_long_mode(ui->screen_home_label_welcome, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_label_set_long_mode(ui->screen_home_label_welcome, LV_LABEL_LONG_SCROLL_CIRCULAR);

    lv_obj_add_flag(ui->screen_home_label_welcome, LV_OBJ_FLAG_FLOATING);
    lv_obj_add_flag(ui->screen_home_label_welcome, LV_OBJ_FLAG_IGNORE_LAYOUT);

    // Write style for screen_home_label_welcome, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_label_welcome, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_label_welcome, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_label_welcome, lv_color_hex(0xd2f969), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_label_welcome, &lv_font_Dengb_26, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_label_welcome, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_label_welcome, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_label_welcome, 7, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_label_welcome, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_label_welcome, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_label_welcome, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_label_welcome, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_label_welcome, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_label_welcome, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_label_welcome, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

    // Write codes screen_home_img_1
    ui->screen_home_img_1 = lv_image_create(ui->screen_home);
    lv_obj_set_pos(ui->screen_home_img_1, 239, 5);
    lv_obj_set_size(ui->screen_home_img_1, 556, 435);
    lv_obj_add_flag(ui->screen_home_img_1, LV_OBJ_FLAG_CLICKABLE);
    lv_image_set_pivot(ui->screen_home_img_1, 50, 50);
    lv_image_set_rotation(ui->screen_home_img_1, 0);

    // Write style for screen_home_img_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_image_recolor_opa(ui->screen_home_img_1, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_image_opa(ui->screen_home_img_1, 255, LV_PART_MAIN | LV_STATE_DEFAULT);

    // Write codes screen_home_label_update
    ui->screen_home_label_update = lv_label_create(ui->screen_home);
    lv_obj_set_pos(ui->screen_home_label_update, 403, 183);
    lv_obj_set_size(ui->screen_home_label_update, 230, 99);
    lv_label_set_text(ui->screen_home_label_update, " ");
    lv_label_set_long_mode(ui->screen_home_label_update, LV_LABEL_LONG_CLIP);

    // Write style for screen_home_label_update, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_home_label_update, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_home_label_update, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_home_label_update, lv_color_hex(0xf00000), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_home_label_update, &lv_font_Dengb_26, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_home_label_update, 255, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_home_label_update, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_home_label_update, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_home_label_update, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_home_label_update, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_home_label_update, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_home_label_update, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_home_label_update, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_home_label_update, 0, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_home_label_update, 0, LV_PART_MAIN | LV_STATE_DEFAULT);

    // The custom code of screen_home.
    if (get_time_timer == NULL)
        get_time_timer = lv_timer_create(get_time_callback, 1000, 0);
    else
        lv_timer_resume(get_time_timer);
    if (img_timer == NULL)
        img_timer = lv_timer_create(img_callback, 5000, 0);
    else
        lv_timer_resume(img_timer);

    if (key_timer == NULL)
        key_timer = lv_timer_create(key_callback, 100, 0);
    else
        lv_timer_resume(key_timer);
    if (update_timer == NULL)
        update_timer = lv_timer_create(update_callback, 500, 0);
    else
        lv_timer_resume(update_timer);

    // Update current screen layout.
    lv_obj_update_layout(ui->screen_home);

    static uint8_t set_temp = 0;
    if (!set_temp)
    {
        time_t now;
        rt_err_t temp = RT_EOK;
        struct tm *local_time;
        now = time(RT_NULL);
        local_time = localtime(&now);
        temp = set_date(MY_SET_VALUE.year + 2000, MY_SET_VALUE.month, MY_SET_VALUE.day);
        if (temp != RT_EOK)
            rt_kprintf("set RTC date failed");
        // delay 1 ms for rtc sync
        rt_thread_mdelay(1);
        // set time with local timezone
        temp = set_time(MY_SET_VALUE.hour, MY_SET_VALUE.minute, 0);
        if (temp != RT_EOK)
            rt_kprintf("set RTC time failed");
        set_temp = 1;
    }
    page_num = PAGE_HOME;
}
