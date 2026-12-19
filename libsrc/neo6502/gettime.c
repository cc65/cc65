/*
** clock_gettime, clock_settime and clock_getres for the Neo6502
**
** There is no real-time clock, only the firmware's 100 Hz timer, which
** counts from power on. The time is that timer plus an offset set by
** clock_settime(), so it starts at 1970-01-01 00:00:00 until a program sets
** it.
*/



#include <errno.h>
#include <time.h>
#include <neo6502.h>



static time_t base;             /* Time at power on, in seconds */



static unsigned long ticks (void)
/* Read the 100 Hz timer */
{
    NEO_WAIT ();
    NEO_CALL (NEO_GROUP_SYSTEM, NEO_SYS_TIMER);
    NEO_WAIT ();
    return *(unsigned long*) &NEO.param[0];
}



int __fastcall__ clock_gettime (clockid_t clock_id, struct timespec* tp)
{
    unsigned long t;

    if (clock_id != CLOCK_REALTIME) {
        return _directerrno (EINVAL);
    }
    t = ticks ();
    tp->tv_sec = base + t / 100;
    tp->tv_nsec = (t % 100) * 10000000L;
    return 0;
}



int __fastcall__ clock_settime (clockid_t clock_id, const struct timespec* tp)
{
    if (clock_id != CLOCK_REALTIME) {
        return _directerrno (EINVAL);
    }
    base = tp->tv_sec - ticks () / 100;
    return 0;
}



int __fastcall__ clock_getres (clockid_t clock_id, struct timespec* res)
{
    if (clock_id != CLOCK_REALTIME) {
        return _directerrno (EINVAL);
    }
    res->tv_sec = 0;
    res->tv_nsec = 10000000L;   /* 1/100 s */
    return 0;
}
