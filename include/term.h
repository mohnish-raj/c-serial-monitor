#ifndef _TERM_H
#define _TERM_H

#define TTY_CLR write(STDOUT_FILENO, "\x1B[H\x1B[2J\x1B[3J", 11)

extern struct termios *TTY_INITIAL_SETTINGS;
extern struct termios *TTY_SETTINGS;
extern struct winsize* win;

int ttySet();
int ttyReset();
int readChar(char*);
int getWindowSize(struct winsize*);

#endif
