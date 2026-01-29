#include <ncurses.h>
#include <stdio.h>

#define WIDTH 80
#define HEIGHT 25
#define DELAY_MIN 50
#define DELAY_MAX 1000
#define DELAY_STEP 50

int grid[HEIGHT][WIDTH] = {0};
int new_grid[HEIGHT][WIDTH] = {0};
int delay = 100;

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void randomize_grid() {
    initialize_grid();
    // Простая замена srand/rand без time.h
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Простейший псевдослучайный генератор
            grid[i][j] = ((i * 181 + j * 191) % 541) % 5 == 0 ? 1 : 0;
        }
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;

            int nx = (x + i + HEIGHT) % HEIGHT;
            int ny = (y + j + WIDTH) % WIDTH;

            count += grid[nx][ny];
        }
    }
    return count;
}

void update_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(i, j);

            if (grid[i][j]) {
                new_grid[i][j] = (neighbors == 2 || neighbors == 3) ? 1 : 0;
            } else {
                new_grid[i][j] = (neighbors == 3) ? 1 : 0;
            }
        }
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

void draw_grid() {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, grid[i][j] ? 'O' : ' ');
        }
    }

    mvprintw(HEIGHT, 0, "Controls: A - Faster, Z - Slower, SPACE - Exit | Speed: %dms", delay);
    refresh();
}

void game_loop() {
    int ch;
    int generation = 0;

    while (1) {
        generation++;
        draw_grid();

        nodelay(stdscr, TRUE);
        ch = getch();

        if (ch == ' ' || ch == 'q') break;
        else if (ch == 'a' || ch == 'A') delay = (delay - DELAY_STEP < DELAY_MIN) ? DELAY_MIN : delay - DELAY_STEP;
        else if (ch == 'z' || ch == 'Z') delay = (delay + DELAY_STEP > DELAY_MAX) ? DELAY_MAX : delay + DELAY_STEP;

        update_grid();

        int living = 0;
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                living += grid[i][j];
            }
        }
        mvprintw(HEIGHT + 1, 0, "Generation: %d | Living cells: %d", generation, living);
        refresh();

        // Замена usleep без unistd.h
        for (volatile long i = 0; i < delay * 1000000; i++);
    }
}

void load_grid_from_file(const char* filename) {
    initialize_grid();
    FILE* file = fopen(filename, "r");

    if (!file) {
        mvprintw(HEIGHT+3, 0, "Error opening file!");
        refresh();
        // Замена sleep без unistd.h
        for (volatile long i = 0; i < 100000000; i++);
        return;
    }

    char line[WIDTH+2];
    int row = 0;

    while (row < HEIGHT && fgets(line, sizeof(line), file)) {
        for (int col = 0; col < WIDTH; col++) {
            if (line[col] == 'O' || line[col] == '*' || line[col] == '1') {
                grid[row][col] = 1;
            }
        }
        row++;
    }
    fclose(file);
}

int main(int argc, char *argv[]) {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);

    if (argc > 1) {
        load_grid_from_file(argv[1]);
    } else {
        randomize_grid();
    }

    game_loop();

    endwin();
    return 0;
}
