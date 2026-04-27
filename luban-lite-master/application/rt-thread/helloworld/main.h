#ifndef __MAIN_H__
#define __MAIN_H__

#include <rtthread.h>

#include <string.h>
#include <stdio.h>
#include <time.h>
#include <sys/time.h>
#include <drivers/pin.h>
#include <stdbool.h>

#include "mpp_fb.h"
#include "aic_player.h"
#include "aic_ui.h"
#include "gui_guider.h"

#include "key.h"
#include "my_uart.h"
#include "video.h"
#include "my_card.h"

extern volatile uint8_t page_num ;

extern volatile bool start_video_ok;
extern volatile bool card_inserted;
extern volatile bool card_device_ok;
extern volatile bool img_in_data;
extern volatile bool main_init_ok;
extern volatile uint8_t update_pic_cnt ;
extern volatile uint8_t update_state;


typedef enum
{
    PAGE_NONE = 0,
    PAGE_HOME,
    PAGE_SET,
} PAGE;

typedef enum
{
    UPDATE_NONE = 0,
    UPDATE_RENEW,
    UPDATE_CONNECT,
} UPDATE_STATE_T;

typedef struct{
    bool uart_recive_flag;
    uint8_t arrow;
    uint8_t arrow_blink;
    uint8_t overload_status;
    uint8_t run_status;
    uint8_t door_status;
    uint8_t voice_status;
    char floor[3];
}UART_VALUE_T;
extern UART_VALUE_T uart_value;

typedef struct{
    int8_t year;
    int8_t month;
    int8_t day;
    int8_t hour;
    int8_t minute;
    int8_t volume;
}SET_VALUE;
extern SET_VALUE MY_SET_VALUE;

#endif /* __MAIN_H__ */
