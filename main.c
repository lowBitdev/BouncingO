
#include <ncurses.h>
#include <unistd.h>   // usleep
#include <stdlib.h>   // srand, rand
#include <time.h>     // time

int main(void) {
    initscr();
    cbreak();
    noecho();
    curs_set(0);            // hide cursor
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE); // non-blocking getch()
    timeout(0);

    // seed random to vary initial direction
    srand((unsigned)time(NULL));

    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    // Ball state (float for smooth movement)
    float x = cols / 2.0f;
    float y = rows / 2.0f;
    // velocity in columns/rows per second (we will scale by dt)
    float vx = (rand() % 2 ? 1.0f : -1.0f) * (10.0f + (rand() % 10)); // cols/sec
    float vy = (rand() % 2 ? 1.0f : -1.0f) * (5.0f + (rand() % 7));   // rows/sec

    const int FRAME_US = 30000; // 30 ms -> ~33 FPS
    const float dt = FRAME_US / 1000000.0f;

    int ch;
    while (1) {
        // check for user input
        ch = getch();
        if (ch == 'q' || ch == 'Q') break;

        // update terminal size (handles resize)
        getmaxyx(stdscr, rows, cols);

        // update position
        x += vx * dt;
        y += vy * dt;

        // collision with left/right: x in [0, cols-1]
        if (x < 0.0f) {
            x = 0.0f;
            vx = -vx;
        } else if (x > (float)(cols - 1)) {
            x = (float)(cols - 1);
            vx = -vx;
        }

        // collision with top/bottom: y in [0, rows-1]
        if (y < 0.0f) {
            y = 0.0f;
            vy = -vy;
        } else if (y > (float)(rows - 1)) {
            y = (float)(rows - 1);
            vy = -vy;
        }

        // Draw frame: clear previous, draw ball, refresh
        erase();

        // optionally draw a border
        // box(stdscr, 0, 0);

        // choose a character for the ball
        mvaddch((int)(y + 0.5f), (int)(x + 0.5f), 'O');

        // show instructions
        mvprintw(0, 1, "Press 'q' to quit. Terminal: %dx%d", cols, rows);

        refresh();

        usleep(FRAME_US);
    }

    // cleanup
    endwin();
    return 0;
}