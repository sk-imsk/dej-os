/*
 * log.h
 * Logging functions
 *
 *
 */
#include <dej/kernel.h>




__attribute__((format(printf, 3, 4))) void fstrlog(const char *restrict mod, uint8_t level, const char *restrict msg, ...);
void early_strlog(const char *restrict mod, const char *restrict msg);
__attribute__((format(printf, 2, 3))) void early_fstrlog(const char *restrict mod, const char *restrict msg, ...);


#define early_pr_info(msg, ...) early_fstrlog(mod, msg, ##__VA_ARGS__)

#define LOG_INFO 1
#define LOG_WARN 2
#define LOG_ERR 3
#define LOG_CRIT 4

#define LOG_DBUG 255

#define log_info(msg, ...) fstrlog(mod, LOG_INFO, msg, ##__VA_ARGS__)
#define log_warn(msg, ...) fstrlog(mod, LOG_WARN, msg, ##__VA_ARGS__)
#define log_error(msg, ...) fstrlog(mod, LOG_ERR, msg, ##__VA_ARGS__)
#define log_crit(msg, ...) fstrlog(mod, LOG_CRIT, msg, ##__VA_ARGS__)

#ifdef DEBUG
#define log_debug(msg, ...) fstrlog(mod, LOG_DBUG, msg, ##__VA_ARGS__)
#else
#define log_debug(msg, ...)
#endif
