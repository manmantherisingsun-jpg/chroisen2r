/* test API for the exact-source port. Off unless --testapi is given. */
#ifndef C2R_TESTAPI_H
#define C2R_TESTAPI_H

extern int testapi_enabled, testapi_speed;
int testapi_arg(int argc, char **argv, int *i); /* 1 consumed, 0 not ours, -1 error */
void testapi_start(int pipe);                   /* after startCletN */
int testapi_getline(int fd, char *line, int size);
int testapi_command(const char *line, int *code); /* 0 not ours, 1 handled, 2 quit with *code */
void testapi_ack(const char *word);
void testapi_tick_begin(void);
void testapi_tick_end(void);
void testapi_crash(int sig);
int testapi_finish(int code);

#endif
