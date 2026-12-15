#ifdef ENABLE_RGB_MATRIX_RAINDROPS
#    define RGB_MATRIX_EFFECT_RAINDROPS
RGB_MATRIX_EFFECT(RAINDROPS)
#    ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

static uint8_t rd_slot[RGB_MATRIX_LED_COUNT];

static void raindrops_set_color(uint8_t i, effect_params_t* params) {
    if (!HAS_ANY_FLAGS(g_led_config.flags[i], params->flags)) return;
    hsv_t  hsv    = rgb_matrix_config.hsv;
    int8_t deltaH = (int8_t)((hsv.h + 128) - hsv.h) / 4;
    hsv.h += (deltaH * rd_slot[i]);
    rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);
    rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
}

bool RAINDROPS(effect_params_t* params) {
    static uint8_t  rd_x     = 0;
    static uint8_t  rd_c     = 1;
    static uint16_t rd_left  = 0;
    static uint32_t rd_timer = 0;

    if (params->init) {
        if (params->iter == 0) {
            for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
                rd_slot[i] = random8_max(3);
            }
            rd_timer = timer_read32();
        }
    } else if (params->iter == 0) {
        uint16_t step_ms = 640U - (((uint16_t)rgb_matrix_config.speed * 600U) / 255U);
        if (timer_elapsed32(rd_timer) >= step_ms) {
            rd_timer = timer_read32();
            const uint8_t mask = (RGB_MATRIX_LED_COUNT <= 128) ? 127U : 255U;
            do {
                if (rd_left == 0) {
                    rd_left = (uint16_t)mask + 1U;
                    rd_c    = (uint8_t)((timer_read32() | 1U) & mask);
                }
                rd_x = (uint8_t)((rd_x * 37U + rd_c) & mask);
                rd_left--;
            } while (rd_x >= RGB_MATRIX_LED_COUNT);
            rd_slot[rd_x] = (rd_slot[rd_x] + 1U + random8_max(2)) % 3U;
        }
    }

    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    for (uint8_t i = led_min; i < led_max; i++) {
        raindrops_set_color(i, params);
    }
    return rgb_matrix_check_finished_leds(led_max);
}

#    endif
#endif
