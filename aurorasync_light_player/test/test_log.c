/*
** Julien ROIRON, 2026
** test_log.c
** File description:
** Log capture helper, shared by the tests checking a log line
*/

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <esp_log.h>

#include "test_log.h"

static char log_text[512];
static vprintf_like_t console;

static int capture_log(const char *format, va_list args)
{
    const size_t len = strlen(log_text);

    return vsnprintf(log_text + len, sizeof(log_text) - len, format, args);
}

void test_log_start(void)
{
    log_text[0] = '\0';
    console = esp_log_set_vprintf(capture_log);
}

const char *test_log_stop(void)
{
    esp_log_set_vprintf(console);
    return log_text;
}
