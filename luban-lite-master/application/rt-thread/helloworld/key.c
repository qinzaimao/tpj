#include "key.h"

uint32_t pin_key_1,pin_key_2,pin_key_3,pin_key_4,pin_key_switch;
/* 定义消息队列控制块 */
rt_mq_t key_mq = RT_NULL;

void Key_Init()
{
    pin_key_1 = rt_pin_get("PB.6");
    rt_pin_mode(pin_key_1, PIN_MODE_INPUT_PULLUP);
    rt_pin_write(pin_key_1, PIN_HIGH);

    pin_key_2 = rt_pin_get("PB.7");
    rt_pin_mode(pin_key_2, PIN_MODE_INPUT_PULLUP);
    rt_pin_write(pin_key_2, PIN_HIGH);

    pin_key_3 = rt_pin_get("PB.8");
    rt_pin_mode(pin_key_3, PIN_MODE_INPUT_PULLUP);
    rt_pin_write(pin_key_3, PIN_HIGH);

    pin_key_4 = rt_pin_get("PB.9");
    rt_pin_mode(pin_key_4, PIN_MODE_INPUT_PULLUP);
    rt_pin_write(pin_key_4, PIN_HIGH);

    // pin_key_switch = rt_pin_get("PA.3");
    // rt_pin_mode(pin_key_switch, PIN_MODE_INPUT);
}

static void process_key(rt_uint32_t pin, int key_num)
{
    rt_err_t ret = RT_EOK;
    uint32_t key_mq_num = 0;
    rt_thread_mdelay(20);
    while (PIN_LOW == rt_pin_read(pin))
    {
        rt_thread_mdelay(20);
    };
    key_mq_num = key_num;
    // rt_kprintf("pin_key_%d down\n", key_num);
    ret = rt_mq_send(key_mq, &key_mq_num, sizeof(key_mq_num));
    if (RT_EOK != ret) {
        rt_kprintf("send failed! error: %lx\n", ret);
    }
}


void key_thread_entry(void *parameter)
{
    // while(!start_video_ok)
    // {
    //     rt_thread_mdelay(1000);
    // }
    Key_Init();
    key_mq = rt_mq_create("key_mq", sizeof(uint32_t), 10, RT_IPC_FLAG_FIFO); //消息队列
    if(key_mq == RT_NULL) printf("key_mq create failed\n");

    while (1)
    {
        if (PIN_LOW == rt_pin_read(pin_key_1)) {
            process_key(pin_key_1, 1);
        } else if (PIN_LOW == rt_pin_read(pin_key_2)) {
            process_key(pin_key_2, 2);
        } else if (PIN_LOW == rt_pin_read(pin_key_3)) {
            process_key(pin_key_3, 3);
        } else if (PIN_LOW == rt_pin_read(pin_key_4)) {
            process_key(pin_key_4, 4);
        }
        rt_thread_mdelay(50);
    }
}
