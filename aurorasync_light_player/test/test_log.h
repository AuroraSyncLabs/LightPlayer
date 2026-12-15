/*
** Julien ROIRON, 2026
** test_log.h
** File description:
** Log capture helper, shared by the tests checking a log line
*/

#pragma once

/**
 * @brief Capture the next log lines instead of printing them.
 */
void test_log_start(void);

/**
 * @brief Print the log lines again.
 *
 * @return The lines captured since test_log_start(), truncated to a few hundred characters
 */
const char *test_log_stop(void);
