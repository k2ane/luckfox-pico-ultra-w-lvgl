#include "lvgl/lvgl.h"
#include "lv_drivers/display/drm.h"
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"

#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>

#include "lvgl/demos/lv_demos.h"
#include <xf86drmMode.h>
#include <asm-generic/fcntl.h>
#include <stdlib.h>

#define WIDTH 480
#define HEIGHT 480

int QUIT_FLAG;
float SCALE;
int WIFI_ENABLE;
int MUSIC_ENABLE;

int main()
{
    QUIT_FLAG = 0;
    SCALE = 1.0;
    WIFI_ENABLE = 0;
    MUSIC_ENABLE = 0;

    /* Get DRM Info */
    // luckfox_get_drm_info(); // Set SCALE
    int disp_width = WIDTH * SCALE;
    int disp_height = HEIGHT * SCALE;
    const int disp_buf_size = disp_width * disp_height / 2;

    /*LittlevGL init*/
    lv_init();

    /*Linux FrameBuffer or DRM device init*/
    fbdev_init();
    // drm_init();

    /*Two buffer for LittlevGL to draw the screen's content*/
    lv_color_t buf0[disp_buf_size];
    lv_color_t buf1[disp_buf_size];

    /*Initialize a descriptor for the buffer*/
    static lv_disp_draw_buf_t disp_buf;
    lv_disp_draw_buf_init(&disp_buf, buf0, buf1, disp_buf_size);

    /*Initialize and register a display driver*/
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.draw_buf = &disp_buf;
    disp_drv.flush_cb = fbdev_flush;
    // disp_drv.flush_cb   = drm_flush;
    disp_drv.hor_res = disp_width;
    disp_drv.ver_res = disp_height;
    lv_disp_drv_register(&disp_drv);

    /*Initialize and register a Input driver*/
    // luckfox_get_input_device_info(&TSDEV);
    // evdev_set_file(TSDEV);
    evdev_init();
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv); /*Basic initialization*/
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    /*This function will be called periodically (by the library) to get the mouse position and state*/
    indev_drv.read_cb = evdev_read;
    lv_indev_drv_register(&indev_drv);

#if LV_USE_DEMO_WIDGETS
    lv_demo_widgets();
#elif LV_USE_DEMO_BENCHMARK
    lv_demo_benchmark();
#elif LV_USE_DEMO_MUSIC
    lv_demo_music();
#endif

    /*Handle LitlevGL tasks (tickless mode) */
    while (!QUIT_FLAG)
    {
        lv_timer_handler();
        usleep(5000);
    }

    return 0;
}

// 提供给 LVGL 的心跳函数
uint32_t custom_tick_get(void)
{
    static uint64_t start_ms = 0;
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    uint64_t now_ms = (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
    if (start_ms == 0)
        start_ms = now_ms;
    return (uint32_t)(now_ms - start_ms);
}