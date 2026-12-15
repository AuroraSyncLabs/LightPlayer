/*
** Julien ROIRON, 2026
** test_light_player.c
** File description:
** Unit tests of the light player scheduler, on ESP targets only (esp_timer)
*/

#include <sdkconfig.h>

#if !CONFIG_IDF_TARGET_LINUX

#include <errno.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <esp_heap_caps.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <unity.h>

#include "test_light_player.h"

/** Interval between two steps, set by light_player.c. */
#define STEP_INTERVAL_MS 10

/** Extra wait for the steps to run: QEMU is slower than real time. */
#define MARGIN_MS 100

test_player_t test_player;

static light_player_step_fn_t forwarded_step;
static int steps_to_continue;
static char log_text[256];

static bool record_step(int64_t now_ms)
{
    if (test_player.calls < TEST_PLAYER_STAMPS)
        test_player.stamps_ms[test_player.calls] = now_ms;
    test_player.calls++;
    return forwarded_step(now_ms);
}

void test_player_setup(light_player_step_fn_t step)
{
    static bool initialized = false;

    if (!initialized)
    {
        TEST_ASSERT_EQUAL_INT(0, light_player_module_init(record_step));
        initialized = true;
    }
    light_player_cancel();
    test_player = (test_player_t){0};
    forwarded_step = step;
}

/** Ask for another step steps_to_continue times, then stop. */
static bool continue_n_times(int64_t now_ms)
{
    (void)now_ms;
    return test_player.calls <= steps_to_continue;
}

static int capture_log(const char *format, va_list args)
{
    size_t len = strlen(log_text);

    return vsnprintf(log_text + len, sizeof(log_text) - len, format, args);
}

/* Regression test for #4. Needs a fresh app: pytest runs it alone, after a reset. */
TEST_CASE("schedule and cancel log an error before init", "[light_player][ignore]")
{
    vprintf_like_t console = esp_log_set_vprintf(capture_log);

    light_player_schedule();
    light_player_cancel();
    esp_log_set_vprintf(console);
    TEST_ASSERT_NOT_NULL(
        strstr(log_text, "light_player_schedule() called before light_player_module_init()"));
    TEST_ASSERT_NOT_NULL(
        strstr(log_text, "light_player_cancel() called before light_player_module_init()"));
}

TEST_CASE("schedule runs the step within a few ticks", "[light_player]")
{
    test_player_setup(continue_n_times);
    steps_to_continue = 0;
    light_player_schedule();
    vTaskDelay(pdMS_TO_TICKS(MARGIN_MS));
    TEST_ASSERT_EQUAL_INT(1, test_player.calls);
}

TEST_CASE("step continuing N times runs N + 1 times, 10 ms apart", "[light_player]")
{
    const int n = 3;

    test_player_setup(continue_n_times);
    steps_to_continue = n;
    light_player_schedule();
    vTaskDelay(pdMS_TO_TICKS((n * STEP_INTERVAL_MS) + MARGIN_MS));
    TEST_ASSERT_EQUAL_INT(n + 1, test_player.calls);
    for (int i = 1; i <= n; i++)
    {
        TEST_ASSERT_GREATER_OR_EQUAL_INT(
            STEP_INTERVAL_MS, (int)(test_player.stamps_ms[i] - test_player.stamps_ms[i - 1]));
    }
}

TEST_CASE("init rejects a NULL step", "[light_player]")
{
    TEST_ASSERT_EQUAL_INT(-EINVAL, light_player_module_init(NULL));
}

/* Regression test for #32. */
TEST_CASE("second init keeps the timer and loses no memory", "[light_player]")
{
    size_t free_bytes;

    test_player_setup(continue_n_times);
    steps_to_continue = 0;
    free_bytes = heap_caps_get_free_size(MALLOC_CAP_DEFAULT);
    TEST_ASSERT_EQUAL_INT(0, light_player_module_init(record_step));
    TEST_ASSERT_EQUAL_size_t(free_bytes, heap_caps_get_free_size(MALLOC_CAP_DEFAULT));
    light_player_schedule();
    vTaskDelay(pdMS_TO_TICKS(MARGIN_MS));
    TEST_ASSERT_EQUAL_INT(1, test_player.calls);
}

TEST_CASE("cancel stops the pending steps", "[light_player]")
{
    int calls;

    test_player_setup(continue_n_times);
    steps_to_continue = INT_MAX;
    light_player_schedule();
    vTaskDelay(pdMS_TO_TICKS(MARGIN_MS));
    light_player_cancel();
    calls = test_player.calls;
    TEST_ASSERT_GREATER_THAN_INT(1, calls);
    vTaskDelay(pdMS_TO_TICKS(MARGIN_MS));
    TEST_ASSERT_EQUAL_INT(calls, test_player.calls);
}

#endif
