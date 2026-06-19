#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <time.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <stdint.h>

#include "main.h"
#include "term.h"
#include "serial.h"
#include "raylib.h"

int main(void)
{
    InitWindow(800, 450, "raylib example - basic window");

    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawText("Congrats! You created your first window!", 190, 200, 20, LIGHTGRAY);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
//
// int main() {
// 	ttySet();
// 	SERIAL_FD = open("/dev/ttyACM0", O_RDONLY);
// 	uint8_t data[2048*2];
//
// 	while(1) {
// 		read(SERIAL_FD, data, 2048*2);
// 		uint16_t d = (data[1] << 8) | data[0];
// 		char buf[32];
// 		snprintf(buf, sizeof(buf), "%u\n", d);
// 		write(STDOUT_FILENO, buf, sizeof(buf));
// 	}
//
// 	ttyReset();
// 	close(SERIAL_FD);
//
// 	return 0;
// }
