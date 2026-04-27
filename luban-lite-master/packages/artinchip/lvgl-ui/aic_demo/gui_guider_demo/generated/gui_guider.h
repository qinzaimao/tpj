/*
* Copyright 2026 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"
#include "aic_ui.h"

typedef struct
{

	lv_obj_t *screen_video;

	lv_obj_t *screen_home;
	bool screen_home_del;
	lv_obj_t *screen_home_img_bg;
	lv_obj_t *screen_home_img_arrow;
	lv_obj_t *screen_home_label_time;
	lv_obj_t *screen_home_label_floor;
	lv_obj_t *screen_home_label_welcome;
	lv_obj_t *screen_home_label_update;
	lv_obj_t *screen_home_img_1;

	lv_obj_t *screen_set;
	bool screen_set_del;
	lv_obj_t *screen_set_label_year;
	lv_obj_t *screen_set_label_month;
	lv_obj_t *screen_set_label_day;
	lv_obj_t *screen_set_label_hour;
	lv_obj_t *screen_set_label_minute;
	lv_obj_t *screen_set_label_volume;
}lv_ui;

typedef void (*ui_setup_scr_t)(lv_ui * ui);

void ui_init_style(lv_style_t * style);

void ui_load_scr_animation(lv_ui *ui, lv_obj_t ** new_scr, bool new_scr_del, bool * old_scr_del, ui_setup_scr_t setup_scr,
                           lv_screen_load_anim_t anim_type, uint32_t time, uint32_t delay, bool is_clean, bool auto_del);

void ui_animation(void * var, uint32_t duration, int32_t delay, int32_t start_value, int32_t end_value, lv_anim_path_cb_t path_cb,
                  uint32_t repeat_cnt, uint32_t repeat_delay, uint32_t playback_time, uint32_t playback_delay,
                  lv_anim_exec_xcb_t exec_cb, lv_anim_start_cb_t start_cb, lv_anim_completed_cb_t ready_cb, lv_anim_deleted_cb_t deleted_cb);


void init_scr_del_flag(lv_ui *ui);

void setup_bottom_layer(void);

void setup_ui(lv_ui *ui);

void video_play(lv_ui *ui);

void init_keyboard(lv_ui *ui);

extern lv_ui guider_ui;

void update_selected_item(uint8_t num);
void set_value_label(uint8_t num, bool state);

void setup_scr_screen_home(lv_ui *ui);
void setup_scr_screen_set(lv_ui *ui);
void setup_scr_screen_video(lv_ui *ui);

LV_FONT_DECLARE(lv_font_Dengb_22)
LV_FONT_DECLARE(lv_font_Dengb_26)
LV_FONT_DECLARE(lv_font_FZYTK_130)


#ifdef __cplusplus
}
#endif
#endif
