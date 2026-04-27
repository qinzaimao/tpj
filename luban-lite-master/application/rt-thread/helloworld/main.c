/*
 * Copyright (c) 2022-2024, ArtInChip Technology Co., Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Authors: weilin.peng@artinchip.com
 */

#ifdef RT_USING_ULOG
#include <ulog.h>
#endif

<<<<<<< HEAD

=======
>>>>>>> c7549437 (文件)
#include "main.h"

static rt_thread_t key_thread = RT_NULL;
static rt_thread_t uart_thread = RT_NULL;
static rt_thread_t video_thread = RT_NULL;
static rt_thread_t card_thread = RT_NULL;

volatile uint8_t page_num = PAGE_NONE;
UART_VALUE_T uart_value = {0};
SET_VALUE MY_SET_VALUE = {26, 4, 1, 12, 0, 5};

volatile bool start_video_ok= false;
volatile bool card_inserted = false;
volatile bool card_device_ok = false;
volatile bool img_in_data = false;
volatile bool main_init_ok = false;
volatile uint8_t update_state = UPDATE_NONE;
volatile uint8_t update_pic_cnt = 0;

int main(void)
{
    #ifdef ULOG_USING_FILTER
    ulog_global_filter_lvl_set(ULOG_OUTPUT_LVL);
    #endif
    // rt_thread_mdelay(1000);
    key_thread = rt_thread_create("key",              // 线程名字
                                  key_thread_entry,   // 线程入口函数
                                  RT_NULL,            // 线程入口参数
                                  1024,               // 线程堆栈大小
                                  20,                 // 线程优先级
                                  20);                // 线程时间片
    uart_thread = rt_thread_create("uart",            // 线程名字
                                   uart_thread_entry, // 线程入口函数
                                   RT_NULL,           // 线程入口参数
                                   1024 * 4,          // 线程堆栈大小
                                   18,                // 线程优先级
                                   20);               // 线程时间片

    video_thread = rt_thread_create("video",            // 线程名字
                                    video_thread_entry, // 线程入口函数
                                    RT_NULL,            // 线程入口参数
                                    1024 * 15,          // 线程堆栈大小
                                    19,                 // 线程优先级
                                    20);
    card_thread = rt_thread_create("card",            // 线程名字
                                    card_thread_entry, // 线程入口函数
                                    RT_NULL,            // 线程入口参数
                                    1024 * 10,          // 线程堆栈大小
                                    19,                 // 线程优先级
                                    20);
    if (card_thread)
        rt_thread_startup(card_thread);

    if (uart_thread)
        rt_thread_startup(uart_thread);

    if (key_thread)
        rt_thread_startup(key_thread);

    if (video_thread)
        rt_thread_startup(video_thread);
    main_init_ok = true;
    return 0;
}
