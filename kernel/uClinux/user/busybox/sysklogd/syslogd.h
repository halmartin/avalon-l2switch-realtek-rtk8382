#ifndef _SYSLOGD_H
#define _SYSLOGD_H

#include "syslogd_config.h"
#include <../../turnkey/lib/libsal/sal_syslog.h>

/*#define DEBUG_TO_FILE*/
/*#define DEBUG_TO_STDERR*/

#define __LOG_FILE          LOG_FILE_RAM
#define __LOG_FILE_FLASH    LOG_FILE_FLASH_TMP

#ifdef DEBUG_TO_FILE
	void debug_printf(const char *format, ...) __attribute__ ((format (printf, 1, 2)));
#elif defined DEBUG_TO_STDERR
	#define debug_printf(FMT...) fprintf(stderr, FMT), fputc('\n', stderr)
#else
	#define debug_printf(FMT...)
#endif

typedef enum sys_time_dls_type_e
{
    SYS_TIME_DLS_TYPE_DISABLED = 0,
    SYS_TIME_DLS_TYPE_RECURRING,
    SYS_TIME_DLS_TYPE_NON_RECURRING,
    SYS_TIME_DLS_TYPE_USA,
    SYS_TIME_DLS_TYPE_EUROPEAN,
    SYS_TIME_DLS_TYPE_END,
} sys_time_dls_type_t;

typedef struct sys_time_dls_s
{
    /* daylight saving */
    unsigned int dlsType;
    char dlsAcronym[8];
    unsigned int dls_start_time;
    unsigned int dls_end_time;
    unsigned short dls_offset;          /* by minutes */

    /* Recurring */
    unsigned char dls_rec_week_start;    /* 1 - 5 */
    unsigned char dls_rec_day_start;     /* 0 - 6 */
    unsigned char dls_rec_month_start;   /* 1 - 12 */
    unsigned char dls_rec_hour_start;    /* 0 - 23 */
    unsigned char dls_rec_min_start;     /* 0 - 59 */

    unsigned char dls_rec_week_end;    /* 1 - 5 */
    unsigned char dls_rec_day_end;     /* 0 - 6 */
    unsigned char dls_rec_month_end;   /* 1 - 12 */
    unsigned char dls_rec_hour_end;    /* 0 - 23 */
    unsigned char dls_rec_min_end;     /* 0 - 59 */

    /* Non-Recurring */
    unsigned short dls_non_year_start;   /* 2000 - 2097 */
    unsigned char dls_non_month_start;   /* 1 - 12 */
    unsigned char dls_non_date_start;    /* 1 - 31 */
    unsigned char dls_non_hour_start;    /* 0 - 23 */
    unsigned char dls_non_min_start;     /* 0 - 59 */

    unsigned short dls_non_year_end;   /* 2000 - 2097 */
    unsigned char dls_non_month_end;   /* 1 - 12 */
    unsigned char dls_non_date_end;    /* 1 - 31 */
    unsigned char dls_non_hour_end;    /* 0 - 23 */
    unsigned char dls_non_min_end;     /* 0 - 59 */
}sys_time_dls_t;

typedef struct sys_time_s
{
    /* sntp */
    unsigned int sntpEnable;
    char sntpServer[255];
    unsigned int sntpPort;
    unsigned int timeformat;
    unsigned int sntp_time;
    unsigned int sntp_attemps;
    unsigned int sntp_failures;

    /* timezone */
    int   tzdiff;     /* by minutes */
    unsigned int  tzIdx;
    char    tzAcronym[8];

    sys_time_dls_t dls;
} sys_time_t;

void shutdown_local_targets(syslogd_config_t *config);
void init_local_targets(syslogd_config_t *config);
void log_local_message(syslogd_local_config_t *local, const char *msg);

void init_remote_targets(syslogd_config_t *config);
void shutdown_remote_targets(syslogd_config_t *config);
void log_remote_message(syslogd_remote_config_t *remote, const char *msg);

void init_email_targets(syslogd_config_t *config);
void shutdown_email_targets(syslogd_config_t *config);
void log_email_message(syslogd_email_config_t *email, const char *msg);

void syslog_local_message(const char *format, ...)
		__attribute__ ((format (printf, 1, 2)));
void syslog_message(int pri, char *msg);
int syslog_name_to_pri(const char *name);

#endif
