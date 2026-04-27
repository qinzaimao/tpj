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

void update_selected_item(uint8_t num)
{
    // 全部先变黑
    lv_obj_set_style_text_color(guider_ui.screen_set_label_year,   lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_text_color(guider_ui.screen_set_label_month,  lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_text_color(guider_ui.screen_set_label_day,    lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_text_color(guider_ui.screen_set_label_hour,   lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_text_color(guider_ui.screen_set_label_minute, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_text_color(guider_ui.screen_set_label_volume, lv_color_hex(0x000000), LV_PART_MAIN);

    // 当前选中变红
    switch(num)
    {
        case 1:
            lv_obj_set_style_text_color(guider_ui.screen_set_label_year, lv_color_hex(0xf00000), LV_PART_MAIN);
            break;
        case 2:
            lv_obj_set_style_text_color(guider_ui.screen_set_label_month, lv_color_hex(0xf00000), LV_PART_MAIN);
            break;
        case 3:
            lv_obj_set_style_text_color(guider_ui.screen_set_label_day, lv_color_hex(0xf00000), LV_PART_MAIN);
            break;
        case 4:
            lv_obj_set_style_text_color(guider_ui.screen_set_label_hour, lv_color_hex(0xf00000), LV_PART_MAIN);
            break;
        case 5:
            lv_obj_set_style_text_color(guider_ui.screen_set_label_minute, lv_color_hex(0xf00000), LV_PART_MAIN);
            break;
        case 6:
            lv_obj_set_style_text_color(guider_ui.screen_set_label_volume, lv_color_hex(0xf00000), LV_PART_MAIN);
            break;
    }
}
// 工具函数：获取当月天数（极简）
static uint8_t get_month_days(uint8_t m) {
    return m == 2 ? 28 : (m == 4 || m == 6 || m == 9 || m == 11) ? 30 : 31;
}

void set_value_label(uint8_t num, bool state)
{
    uint8_t max_day = get_month_days(MY_SET_VALUE.month);

    switch(num)
    {
        case 1: // 年
            MY_SET_VALUE.year = state ? ++MY_SET_VALUE.year : --MY_SET_VALUE.year;
            MY_SET_VALUE.year = (MY_SET_VALUE.year > 99) ? 99 : (MY_SET_VALUE.year < 0 ? 0 : MY_SET_VALUE.year);
            lv_label_set_text_fmt(guider_ui.screen_set_label_year, "%d", MY_SET_VALUE.year);
            break;

        case 2: // 月
            MY_SET_VALUE.month = state ? ++MY_SET_VALUE.month : --MY_SET_VALUE.month;
            MY_SET_VALUE.month = (MY_SET_VALUE.month > 12) ? 12 : (MY_SET_VALUE.month < 1 ? 1 : MY_SET_VALUE.month);
            MY_SET_VALUE.day = (MY_SET_VALUE.day > get_month_days(MY_SET_VALUE.month)) ? get_month_days(MY_SET_VALUE.month) : MY_SET_VALUE.day;
            lv_label_set_text_fmt(guider_ui.screen_set_label_month, "%d", MY_SET_VALUE.month);
            lv_label_set_text_fmt(guider_ui.screen_set_label_day, "%d", MY_SET_VALUE.day);
            break;

        case 3: // 日
            MY_SET_VALUE.day = state ? ++MY_SET_VALUE.day : --MY_SET_VALUE.day;
            MY_SET_VALUE.day = (MY_SET_VALUE.day > max_day) ? max_day : (MY_SET_VALUE.day < 1 ? 1 : MY_SET_VALUE.day);
            lv_label_set_text_fmt(guider_ui.screen_set_label_day, "%d", MY_SET_VALUE.day);
            break;

        case 4: // 时
            MY_SET_VALUE.hour = state ? ++MY_SET_VALUE.hour : --MY_SET_VALUE.hour;
            MY_SET_VALUE.hour = (MY_SET_VALUE.hour > 23) ? 23 : (MY_SET_VALUE.hour < 0 ? 0 : MY_SET_VALUE.hour);
            lv_label_set_text_fmt(guider_ui.screen_set_label_hour, "%d", MY_SET_VALUE.hour);
            break;

        case 5: // 分
            MY_SET_VALUE.minute = state ? ++MY_SET_VALUE.minute : --MY_SET_VALUE.minute;
            MY_SET_VALUE.minute = (MY_SET_VALUE.minute > 59) ? 59 : (MY_SET_VALUE.minute < 0 ? 0 : MY_SET_VALUE.minute);
            lv_label_set_text_fmt(guider_ui.screen_set_label_minute, "%d", MY_SET_VALUE.minute);
            break;

        case 6: // 音量
            MY_SET_VALUE.volume = state ? ++MY_SET_VALUE.volume : --MY_SET_VALUE.volume;
            MY_SET_VALUE.volume = (MY_SET_VALUE.volume > 15) ? 15 : (MY_SET_VALUE.volume < 0 ? 0 : MY_SET_VALUE.volume);
            lv_label_set_text_fmt(guider_ui.screen_set_label_volume, "%d", MY_SET_VALUE.volume);
            break;
    }
}

void setup_scr_screen_set(lv_ui *ui)
{
    //Write codes screen_set
    ui->screen_set = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen_set, 800, 480);
    lv_obj_set_scrollbar_mode(ui->screen_set, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_set, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_set, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_src(ui->screen_set, LVGL_PATH(bg/set_hor.jpg), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_opa(ui->screen_set, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_image_recolor_opa(ui->screen_set, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_set_label_year
    ui->screen_set_label_year = lv_label_create(ui->screen_set);
    lv_obj_set_pos(ui->screen_set_label_year, 252, 93);
    lv_obj_set_size(ui->screen_set_label_year, 42, 23);
    lv_label_set_text(ui->screen_set_label_year, "22");
    lv_label_set_long_mode(ui->screen_set_label_year, LV_LABEL_LONG_WRAP);

    //Write style for screen_set_label_year, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_set_label_year, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_set_label_year, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_set_label_year, lv_color_hex(0xf00000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_set_label_year, &lv_font_Dengb_22, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_set_label_year, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_set_label_year, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_set_label_year, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_set_label_year, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_set_label_year, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_set_label_year, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_set_label_year, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_set_label_year, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_set_label_year, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_set_label_year, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_set_label_month
    ui->screen_set_label_month = lv_label_create(ui->screen_set);
    lv_obj_set_pos(ui->screen_set_label_month, 343, 93);
    lv_obj_set_size(ui->screen_set_label_month, 42, 23);
    lv_label_set_text(ui->screen_set_label_month, "22");
    lv_label_set_long_mode(ui->screen_set_label_month, LV_LABEL_LONG_WRAP);

    //Write style for screen_set_label_month, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_set_label_month, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_set_label_month, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_set_label_month, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_set_label_month, &lv_font_Dengb_22, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_set_label_month, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_set_label_month, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_set_label_month, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_set_label_month, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_set_label_month, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_set_label_month, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_set_label_month, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_set_label_month, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_set_label_month, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_set_label_month, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_set_label_day
    ui->screen_set_label_day = lv_label_create(ui->screen_set);
    lv_obj_set_pos(ui->screen_set_label_day, 437, 93);
    lv_obj_set_size(ui->screen_set_label_day, 42, 23);
    lv_label_set_text(ui->screen_set_label_day, "22");
    lv_label_set_long_mode(ui->screen_set_label_day, LV_LABEL_LONG_WRAP);

    //Write style for screen_set_label_day, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_set_label_day, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_set_label_day, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_set_label_day, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_set_label_day, &lv_font_Dengb_22, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_set_label_day, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_set_label_day, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_set_label_day, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_set_label_day, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_set_label_day, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_set_label_day, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_set_label_day, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_set_label_day, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_set_label_day, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_set_label_day, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_set_label_hour
    ui->screen_set_label_hour = lv_label_create(ui->screen_set);
    lv_obj_set_pos(ui->screen_set_label_hour, 252, 152);
    lv_obj_set_size(ui->screen_set_label_hour, 42, 23);
    lv_label_set_text(ui->screen_set_label_hour, "22");
    lv_label_set_long_mode(ui->screen_set_label_hour, LV_LABEL_LONG_WRAP);

    //Write style for screen_set_label_hour, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_set_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_set_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_set_label_hour, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_set_label_hour, &lv_font_Dengb_22, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_set_label_hour, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_set_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_set_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_set_label_hour, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_set_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_set_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_set_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_set_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_set_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_set_label_hour, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_set_label_minute
    ui->screen_set_label_minute = lv_label_create(ui->screen_set);
    lv_obj_set_pos(ui->screen_set_label_minute, 343, 152);
    lv_obj_set_size(ui->screen_set_label_minute, 42, 23);
    lv_label_set_text(ui->screen_set_label_minute, "22");
    lv_label_set_long_mode(ui->screen_set_label_minute, LV_LABEL_LONG_WRAP);

    //Write style for screen_set_label_minute, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_set_label_minute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_set_label_minute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_set_label_minute, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_set_label_minute, &lv_font_Dengb_22, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_set_label_minute, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_set_label_minute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_set_label_minute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_set_label_minute, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_set_label_minute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_set_label_minute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_set_label_minute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_set_label_minute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_set_label_minute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_set_label_minute, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_set_label_volume
    ui->screen_set_label_volume = lv_label_create(ui->screen_set);
    lv_obj_set_pos(ui->screen_set_label_volume, 695, 88);
    lv_obj_set_size(ui->screen_set_label_volume, 42, 23);
    lv_label_set_text(ui->screen_set_label_volume, "22");
    lv_label_set_long_mode(ui->screen_set_label_volume, LV_LABEL_LONG_WRAP);

    //Write style for screen_set_label_volume, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_set_label_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_set_label_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_set_label_volume, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_set_label_volume, &lv_font_Dengb_22, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_set_label_volume, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_set_label_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_set_label_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_set_label_volume, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_set_label_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_set_label_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_set_label_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_set_label_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_set_label_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_set_label_volume, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //The custom code of screen_set.
    lv_label_set_text_fmt(guider_ui.screen_set_label_year,   "%d", MY_SET_VALUE.year);
    lv_label_set_text_fmt(guider_ui.screen_set_label_month,  "%d", MY_SET_VALUE.month);
    lv_label_set_text_fmt(guider_ui.screen_set_label_day,    "%d", MY_SET_VALUE.day);
    lv_label_set_text_fmt(guider_ui.screen_set_label_hour,   "%d", MY_SET_VALUE.hour);
    lv_label_set_text_fmt(guider_ui.screen_set_label_minute, "%d", MY_SET_VALUE.minute);
    lv_label_set_text_fmt(guider_ui.screen_set_label_volume, "%d", MY_SET_VALUE.volume);

    //Update current screen layout.
    lv_obj_update_layout(ui->screen_set);
    page_num = PAGE_SET;
}
