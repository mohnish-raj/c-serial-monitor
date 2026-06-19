#include <unistd.h>
#include <termios.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>

#include "term.h"

struct termios *TTY_INITIAL_SETTINGS = NULL;
struct termios *TTY_SETTINGS = NULL;
struct winsize *win = NULL;

int ttySet() {
	if (sizeof (*TTY_INITIAL_SETTINGS) > 0) free(TTY_INITIAL_SETTINGS);

	size_t tcattr_size = sizeof(struct termios);	
	TTY_INITIAL_SETTINGS = (struct termios*) malloc(tcattr_size);

	if (TTY_INITIAL_SETTINGS == NULL) return 1;

	tcgetattr(STDIN_FILENO, TTY_INITIAL_SETTINGS);
	
	TTY_SETTINGS = (struct termios*) malloc(tcattr_size);
	if(TTY_SETTINGS == NULL) return 1;

	memcpy(TTY_SETTINGS, TTY_INITIAL_SETTINGS, tcattr_size);

	TTY_SETTINGS->c_iflag &= (tcflag_t) ~(IXON | ICRNL);
	// TTY_SETTINGS->c_iflag |= (tcflag_t) (IGNCR);
	TTY_SETTINGS->c_lflag |= (tcflag_t) (ISIG);
	TTY_SETTINGS->c_lflag &= (tcflag_t) ~(ICANON | ECHO);
	TTY_SETTINGS->c_cflag &= (tcflag_t) ~(PARENB);

	TTY_SETTINGS->c_cc[VMIN] = 1;
	TTY_SETTINGS->c_cc[VTIME] = 0;
	
	return tcsetattr(STDIN_FILENO, TCSAFLUSH, TTY_SETTINGS);
}

int ttyReset() {
	int status = tcsetattr(STDIN_FILENO, TCSAFLUSH, TTY_INITIAL_SETTINGS);

	free(TTY_INITIAL_SETTINGS);
	free(TTY_SETTINGS);

	return status;
}

int readChar(char* c) {
	if (read(STDIN_FILENO, c, 1) < 1) return 1;

	return 0;
}

int getWindowSize(struct winsize* ws) {
	return ioctl(STDOUT_FILENO, TIOCGWINSZ, ws);
}
