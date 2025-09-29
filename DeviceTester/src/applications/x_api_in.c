#include <rtthread.h>
#include "rtdevice.h"
#include "board.h"
#include "string.h"
#include <at.h>

static struct rt_semaphore extin_sem;     /* 用于接收消息的信号量 */
static rt_thread_t thread;                  /* CAN 接收处理线程 */

#define PIN_EXT1 GET_PIN(E,12) // HORN 43 PE12
#define PIN_EXT2 GET_PIN(E,13) // OPEN 44 PE13
#define PIN_EXT3 GET_PIN(E,14) // CLOSE 45 PE14
#define PIN_EXT4 GET_PIN(E,15) // LIGHT 46 PE15
#define PIN_EXT5 GET_PIN(D,12) // ACC3 59 PD12
#define PIN_EXT6 GET_PIN(D,13) // ACC4 60 PD13

static int pins[6] = {PIN_HIGH};

/* 接收数据回调函数 */
static rt_err_t gpio_inc(void *args)
{
    /* CAN 接收到数据后产生中断，调用此回调函数，然后发送接收信号量 */
    rt_sem_release(&extin_sem);

    return RT_EOK;
}

static void dump_pins() {
    pins[0] = rt_pin_read(PIN_EXT1);
    pins[1] = rt_pin_read(PIN_EXT2);
    pins[2] = rt_pin_read(PIN_EXT3);
    pins[3] = rt_pin_read(PIN_EXT4);
    pins[4] = rt_pin_read(PIN_EXT5);
    pins[5] = rt_pin_read(PIN_EXT6);

    at_server_printfln("+IN:%d,%d,%d,%d,%d,%d", pins[0], pins[1], pins[2], !pins[3], !pins[4], !pins[5]);
}

static void extin_thread(void *parameter)
{
    rt_thread_mdelay(10);
    /* 使能中断 */
    rt_pin_irq_enable(PIN_EXT1, PIN_IRQ_ENABLE);
    rt_pin_irq_enable(PIN_EXT2, PIN_IRQ_ENABLE);
    rt_pin_irq_enable(PIN_EXT3, PIN_IRQ_ENABLE);
    rt_pin_irq_enable(PIN_EXT4, PIN_IRQ_ENABLE);
    rt_pin_irq_enable(PIN_EXT5, PIN_IRQ_ENABLE);
    rt_pin_irq_enable(PIN_EXT6, PIN_IRQ_ENABLE);

    while (1)
    {
        /* 阻塞等待接收信号量 */
        rt_sem_take(&extin_sem, RT_WAITING_FOREVER);

        dump_pins();
        at_server_print_result(AT_RESULT_OK);
    }
}

int x_api_extin_init() {
    /* 输入模式 */
    rt_pin_mode(PIN_EXT1, PIN_MODE_INPUT_PULLUP);
    rt_pin_mode(PIN_EXT2, PIN_MODE_INPUT_PULLUP);
    rt_pin_mode(PIN_EXT3, PIN_MODE_INPUT_PULLUP);
    rt_pin_mode(PIN_EXT4, PIN_MODE_INPUT_PULLUP);
    rt_pin_mode(PIN_EXT5, PIN_MODE_INPUT_PULLUP);
    rt_pin_mode(PIN_EXT6, PIN_MODE_INPUT_PULLUP);

    /* 绑定中断, 上下降沿模式 */
    rt_pin_attach_irq(PIN_EXT1, PIN_IRQ_MODE_RISING_FALLING, gpio_inc, RT_NULL);
    rt_pin_attach_irq(PIN_EXT2, PIN_IRQ_MODE_RISING_FALLING, gpio_inc, RT_NULL);
    rt_pin_attach_irq(PIN_EXT3, PIN_IRQ_MODE_RISING_FALLING, gpio_inc, RT_NULL);
    rt_pin_attach_irq(PIN_EXT4, PIN_IRQ_MODE_RISING_FALLING, gpio_inc, RT_NULL);
    rt_pin_attach_irq(PIN_EXT5, PIN_IRQ_MODE_RISING_FALLING, gpio_inc, RT_NULL);
    rt_pin_attach_irq(PIN_EXT6, PIN_IRQ_MODE_RISING_FALLING, gpio_inc, RT_NULL);

    /* 初始化 CAN 接收信号量 */
    rt_sem_init(&extin_sem, "extin_sem", 0, RT_IPC_FLAG_PRIO);

    /* 创建数据接收线程 */
    if (rt_thread_find("extin") == RT_NULL) {
        thread = rt_thread_create("extin", extin_thread, RT_NULL, 1024, 25, 10);
        if (thread != RT_NULL) {
            rt_thread_startup(thread);
        } else {
            rt_kprintf("[BDG] create extin thread failed!\n");
        }
    }

    return RT_EOK;
}

INIT_COMPONENT_EXPORT(x_api_extin_init);

/*==================== AT CMDS =======================*/

static at_result_t at_extin_exec(void)
{
    dump_pins();

    return AT_RESULT_OK;
}

/* 导出到 at 命令列表 */
AT_CMD_EXPORT("AT+IN", "=<pin>", NULL, NULL, NULL, at_extin_exec);
