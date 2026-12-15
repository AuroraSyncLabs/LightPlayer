/*
** Julien ROIRON, 2026
** light_player.c
** File description:
** Source file driving the single light sequence player of the device
*/

#include <errno.h>

#include <esp_log.h>
#include <esp_timer.h>

#include <lightplayer/light_player.h>

static const char *TAG = "LightPlayer";

#define LOG_INF(...) ESP_LOGI(TAG, __VA_ARGS__)

/** The player runs at 100 updates/s, fast enough for a fade the eye reads as smooth. */
#define LIGHT_PLAYER_UPDATE_INTERVAL_US (10 * 1000)

#define GET_MONOTONIC_MS (esp_timer_get_time() / 1000)

static esp_timer_handle_t light_player_timer;
static light_player_step_fn_t light_player_step;

/**
 * @brief Arm the timer for one step, logging a failure.
 *
 * @param timeout_us Delay before the step, in microseconds
 */
static void light_player_arm(uint64_t timeout_us)
{
    const esp_err_t err = esp_timer_start_once(light_player_timer, timeout_us);

    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "esp_timer_start_once() failed: %s", esp_err_to_name(err));
    }
}

/**
 * @brief Disarm the timer, logging a failure. A timer that is not armed is not an error.
 */
static void light_player_disarm(void)
{
    const esp_err_t err = esp_timer_stop(light_player_timer);

    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE)
    {
        ESP_LOGE(TAG, "esp_timer_stop() failed: %s", esp_err_to_name(err));
    }
}

/**
 * @brief Step the player and re-arm the timer until the sequence is over.
 *
 * @param arg Unused
 */
static void light_player_timer_cb(void *arg)
{
    int64_t now = GET_MONOTONIC_MS;

    (void)arg;
    if (light_player_step(now))
    {
        light_player_arm(LIGHT_PLAYER_UPDATE_INTERVAL_US);
    }
}

int light_player_module_init(light_player_step_fn_t step)
{
    const esp_timer_create_args_t args = {
        .callback = light_player_timer_cb,
        .name = "light_player",
    };
    esp_err_t err;

    if (step == NULL)
    {
        ESP_LOGE(TAG, "light_player_module_init() called with a NULL step");
        return -EINVAL;
    }
    light_player_step = step;
    if (light_player_timer != NULL)
    {
        ESP_LOGW(TAG, "light_player_module_init() called twice, step callback replaced");
        return 0;
    }
    err = esp_timer_create(&args, &light_player_timer);
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "esp_timer_create() failed: %s", esp_err_to_name(err));
        return err == ESP_ERR_NO_MEM ? -ENOMEM : -EIO;
    }
    LOG_INF("Light player module initialized");
    return 0;
}

void light_player_schedule(void)
{
    if (light_player_timer == NULL)
    {
        ESP_LOGE(TAG, "light_player_schedule() called before light_player_module_init()");
        return;
    }
    light_player_disarm();
    light_player_arm(0);
}

void light_player_cancel(void)
{
    if (light_player_timer == NULL)
    {
        ESP_LOGE(TAG, "light_player_cancel() called before light_player_module_init()");
        return;
    }
    light_player_disarm();
}
